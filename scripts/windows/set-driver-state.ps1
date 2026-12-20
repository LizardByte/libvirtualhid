<#
.SYNOPSIS
Disables or enables the installed libvirtualhid control device and its broker.
.DESCRIPTION
Run from an elevated Windows PowerShell session after closing applications
that use libvirtualhid. Stopping the broker disconnects all virtual devices.
The driver package and the broker's startup type are left unchanged.
.PARAMETER State
Use Disabled to stop the broker and disable the control device. Use Enabled
to restore the device and start the broker.
#>
[CmdletBinding(SupportsShouldProcess)]
param(
  [Parameter(Mandatory = $true)]
  [ValidateSet("Disabled", "Enabled")]
  [string] $State
)

$ErrorActionPreference = "Stop"

<#
.SYNOPSIS
Finds the single present libvirtualhid control device by instance and hardware ID.
.OUTPUTS
The Win32_PnPEntity instance used for the state change.
#>
function Get-LibVirtualHidControlDevice {
  # Exclude stale instances, software-enumerated gamepads and the XUSB companion.
  $devices = @(Get-PnpDevice -Class System -PresentOnly -ErrorAction Stop |
    Where-Object {
      $_.DeviceID -match '^ROOT\\LIBVIRTUALHID\\[0-9]+$' -and
      $_.HardwareID -contains "ROOT\LIBVIRTUALHID"
    })
  if ($devices.Count -ne 1) {
    throw "Expected exactly one installed libvirtualhid control device. Found $($devices.Count)."
  }
  return $devices[0]
}

$device = Get-LibVirtualHidControlDevice
$disabledCode = 22  # CM_PROB_DISABLED
if ($device.ConfigManagerErrorCode -notin @(0, $disabledCode)) {
  throw "The libvirtualhid control device has problem code $($device.ConfigManagerErrorCode)."
}

$serviceName = "libvirtualhid_broker"
$broker = Get-Service -Name $serviceName -ErrorAction Stop
if ($broker.Status -notin @("Running", "Stopped")) {
  throw "The broker is $($broker.Status). Wait for a stable service state and try again."
}

$enable = $State -eq "Enabled"
$expectedCode = if ($enable) { 0 } else { $disabledCode }
$changeDevice = $device.ConfigManagerErrorCode -ne $expectedCode
$wasRunning = $broker.Status -eq "Running"
if (-not $changeDevice -and $wasRunning -eq $enable) {
  return
}
if (-not $PSCmdlet.ShouldProcess($device.DeviceID, "Set libvirtualhid device and broker to $State")) {
  return
}

$timeout = [TimeSpan]::FromSeconds(15)
if ($wasRunning) {
  Stop-Service -Name $serviceName -Confirm:$false -ErrorAction Stop
  $broker.WaitForStatus("Stopped", $timeout)
}

if ($changeDevice) {
  $method = if ($enable) { "Enable" } else { "Disable" }
  try {
    $result = Invoke-CimMethod -InputObject $device -MethodName $method -Confirm:$false -ErrorAction Stop
    if ($result.ReturnValue -ne 0) {
      throw "$method failed with code $($result.ReturnValue)."
    }
  } catch {
    if ($wasRunning) {
      try {
        Start-Service -Name $serviceName -Confirm:$false -ErrorAction Stop
      } catch {
        Write-Warning "Unable to restore the broker: $($_.Exception.Message)"
      }
    }
    throw
  }

  if ($result.rebootNeeded) {
    throw "Restart Windows to finish changing the device state, then run this command again."
  }
  $current = Get-LibVirtualHidControlDevice
  if ($current.DeviceID -ne $device.DeviceID -or $current.ConfigManagerErrorCode -ne $expectedCode) {
    throw "Could not verify the requested device state. Check Device Manager before retrying."
  }
}

if ($enable) {
  Start-Service -Name $serviceName -Confirm:$false -ErrorAction Stop
  $broker.WaitForStatus("Running", $timeout)
}
