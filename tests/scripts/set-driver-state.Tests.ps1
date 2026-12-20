BeforeAll {
  $script:scriptPath = Join-Path $PSScriptRoot "..\..\scripts\windows\set-driver-state.ps1"
}

Describe "Windows driver state" {
  BeforeEach {
    $device = [pscustomobject] @{
      DeviceID = "ROOT\LIBVIRTUALHID\0000"
      HardwareID = @("ROOT\LIBVIRTUALHID")
      ConfigManagerErrorCode = 0
    }
    $broker = [pscustomobject] @{ Status = "Running" }
    $broker | Add-Member ScriptMethod WaitForStatus {
      param($Expected, $Timeout)
      if ($this.Status -ne $Expected -or $Timeout.TotalSeconds -le 0) {
        throw "Unexpected service wait"
      }
    }
    $calls = [Collections.Generic.List[string]]::new()
    Mock Get-PnpDevice {
      [pscustomobject] @{ DeviceID = "ROOT\LIBVIRTUALHID_XBOX360\0000"; HardwareID = "ROOT\LIBVIRTUALHID_XBOX360" }
      $device
    }
    Mock Get-Service { $broker }
    Mock Stop-Service {
      $calls.Add("stop $Name")
      $broker.Status = "Stopped"
    }
    Mock Start-Service {
      $calls.Add("start $Name")
      $broker.Status = "Running"
    }
    Mock Invoke-CimMethod -RemoveParameterType InputObject {
      $calls.Add("$MethodName $($InputObject.DeviceID)")
      $device.ConfigManagerErrorCode = if ($MethodName -eq "Disable") { 22 } else { 0 }
      [pscustomobject] @{ ReturnValue = 0; rebootNeeded = $false }
    }
  }

  It "stops the broker before disabling only the control device and reverses the order on enable" {
    & $script:scriptPath -State Disabled
    & $script:scriptPath -State Disabled
    & $script:scriptPath -State Enabled
    & $script:scriptPath -State Enabled

    $calls.ToArray() | Should -Be @(
      "stop libvirtualhid_broker", "Disable ROOT\LIBVIRTUALHID\0000",
      "Enable ROOT\LIBVIRTUALHID\0000", "start libvirtualhid_broker"
    )
    Should -Invoke Get-PnpDevice -ParameterFilter { $PresentOnly -and $Class -contains "System" }
  }

  It "leaves the device and service untouched during a preview" {
    & $script:scriptPath -State Disabled -WhatIf
    $calls.Count | Should -Be 0
  }

  It "restarts the broker around an enable after a reboot" {
    $device.ConfigManagerErrorCode = 22
    & $script:scriptPath -State Enabled
    $calls.ToArray() | Should -Be @(
      "stop libvirtualhid_broker", "Enable ROOT\LIBVIRTUALHID\0000", "start libvirtualhid_broker"
    )
  }

  It "starts a stopped broker without cycling an enabled device" {
    $broker.Status = "Stopped"
    & $script:scriptPath -State Enabled
    $calls.ToArray() | Should -Be @("start libvirtualhid_broker")
  }

  It "stops an automatically restarted broker even when the device is disabled" {
    $device.ConfigManagerErrorCode = 22
    & $script:scriptPath -State Disabled
    $calls.ToArray() | Should -Be @("stop libvirtualhid_broker")
  }

  It "rejects a mismatched hardware ID before stopping the broker" {
    $device.HardwareID = @("ROOT\LIBVIRTUALHID_OTHER")
    { & $script:scriptPath -State Disabled } | Should -Throw "*exactly one*"
    $calls.Count | Should -Be 0
  }

  It "rejects an unrelated device with the same hardware ID" {
    $device.DeviceID = "USB\LIBVIRTUALHID\0000"
    { & $script:scriptPath -State Disabled } | Should -Throw "*exactly one*"
    $calls.Count | Should -Be 0
  }

  It "rejects ambiguous roots before stopping the broker" {
    Mock Get-PnpDevice { $device; $device }
    { & $script:scriptPath -State Disabled } | Should -Throw "*exactly one*"
    $calls.Count | Should -Be 0
  }

  It "does not change a device with a different problem code" {
    $device.ConfigManagerErrorCode = 10
    { & $script:scriptPath -State Enabled } | Should -Throw "*problem code 10*"
    $calls.Count | Should -Be 0
  }

  It "does not interrupt a pending service transition" {
    $broker.Status = "StartPending"
    { & $script:scriptPath -State Disabled } | Should -Throw "*StartPending*"
    $calls.Count | Should -Be 0
  }

  It "does not disable the device if the service cannot stop" {
    Mock Stop-Service { throw "Stop failed" }
    { & $script:scriptPath -State Disabled } | Should -Throw "*Stop failed*"
    Should -Invoke Invoke-CimMethod -Times 0 -Exactly
  }

  It "restores the running broker when Windows refuses the request" {
    Mock Invoke-CimMethod -RemoveParameterType InputObject { [pscustomobject] @{ ReturnValue = 5 } }
    { & $script:scriptPath -State Disabled } | Should -Throw "*Disable failed with code 5*"
    $calls.ToArray() | Should -Be @("stop libvirtualhid_broker", "start libvirtualhid_broker")
  }

  It "preserves the original error if broker recovery fails" {
    Mock Invoke-CimMethod -RemoveParameterType InputObject { throw "PnP failure" }
    Mock Start-Service { throw "Start failed" }
    Mock Write-Warning {}
    { & $script:scriptPath -State Disabled } | Should -Throw "*PnP failure*"
    Should -Invoke Write-Warning -ParameterFilter { $Message -like "*Start failed*" }
  }

  It "leaves a previously stopped broker alone on failure" {
    $broker.Status = "Stopped"
    Mock Invoke-CimMethod -RemoveParameterType InputObject { throw "PnP failure" }
    { & $script:scriptPath -State Disabled } | Should -Throw "*PnP failure*"
    $calls.Count | Should -Be 0
  }

  It "does not claim success or start the broker if Windows requires a reboot" {
    $device.ConfigManagerErrorCode = 22
    $broker.Status = "Stopped"
    Mock Invoke-CimMethod -RemoveParameterType InputObject {
      [pscustomobject] @{ ReturnValue = 0; rebootNeeded = $true }
    }
    { & $script:scriptPath -State Enabled } | Should -Throw "*Restart Windows*"
    Should -Invoke Start-Service -Times 0 -Exactly
  }

  It "checks the new device state before starting the broker" {
    $device.ConfigManagerErrorCode = 22
    $broker.Status = "Stopped"
    Mock Invoke-CimMethod -RemoveParameterType InputObject {
      [pscustomobject] @{ ReturnValue = 0; rebootNeeded = $false }
    }
    { & $script:scriptPath -State Enabled } | Should -Throw "*verify*"
    Should -Invoke Start-Service -Times 0 -Exactly
  }
}
