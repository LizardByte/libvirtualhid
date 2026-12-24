/**
 * @file src/platform/windows/shared/lvh_windows_protocol.h
 * @brief Stable control protocol shared by the Windows client backend and UMDF driver.
 * @note This internal protocol header is C++-only.
 */
#pragma once

#include <array>
#include <stdint.h>

/// Control message layout version. Additive gamepad kinds and flags use the existing layout.
inline constexpr uint32_t LVH_WINDOWS_CONTROL_PROTOCOL_VERSION = 5u;
inline constexpr char LVH_WINDOWS_CONTROL_DEVICE_PATH[] = R"(\\.\LibVirtualHid)";
inline constexpr char LVH_WINDOWS_GLOBAL_CONTROL_DEVICE_PATH[] = R"(\\.\Global\LibVirtualHid)";

inline constexpr uint32_t LVH_WINDOWS_MAX_REPORT_DESCRIPTOR_SIZE = 2048u;
inline constexpr uint32_t LVH_WINDOWS_MAX_INPUT_REPORT_SIZE = 256u;
inline constexpr uint32_t LVH_WINDOWS_MAX_OUTPUT_REPORT_SIZE = 256u;
inline constexpr uint32_t LVH_WINDOWS_MAX_DEVICE_PATH_SIZE = 260u;
inline constexpr uint32_t LVH_WINDOWS_MAX_DEVICE_NAME_SIZE = 128u;
inline constexpr uint32_t LVH_WINDOWS_MAX_MANUFACTURER_SIZE = 128u;
inline constexpr uint32_t LVH_WINDOWS_MAX_STABLE_ID_SIZE = 128u;
inline constexpr uint32_t LVH_WINDOWS_SESSION_TOKEN_SIZE = 32u;

inline constexpr uint32_t LVH_WINDOWS_FILE_DEVICE_LIBVIRTUALHID = 0x8000u;
inline constexpr uint32_t LVH_WINDOWS_METHOD_BUFFERED = 0u;
inline constexpr uint32_t LVH_WINDOWS_FILE_READ_ACCESS = 1u;
inline constexpr uint32_t LVH_WINDOWS_FILE_WRITE_ACCESS = 2u;

constexpr uint32_t lvh_windows_ctl_code(
  uint32_t device_type,
  uint32_t function_code,
  uint32_t method,
  uint32_t access
) noexcept {
  return (device_type << 16u) | (access << 14u) | (function_code << 2u) | method;
}

inline constexpr uint32_t LVH_WINDOWS_IOCTL_CREATE_DEVICE = lvh_windows_ctl_code(
  LVH_WINDOWS_FILE_DEVICE_LIBVIRTUALHID,
  0x800u,
  LVH_WINDOWS_METHOD_BUFFERED,
  LVH_WINDOWS_FILE_READ_ACCESS | LVH_WINDOWS_FILE_WRITE_ACCESS
);
inline constexpr uint32_t LVH_WINDOWS_IOCTL_DESTROY_DEVICE = lvh_windows_ctl_code(
  LVH_WINDOWS_FILE_DEVICE_LIBVIRTUALHID,
  0x801u,
  LVH_WINDOWS_METHOD_BUFFERED,
  LVH_WINDOWS_FILE_READ_ACCESS | LVH_WINDOWS_FILE_WRITE_ACCESS
);
inline constexpr uint32_t LVH_WINDOWS_IOCTL_SUBMIT_INPUT_REPORT = lvh_windows_ctl_code(
  LVH_WINDOWS_FILE_DEVICE_LIBVIRTUALHID,
  0x802u,
  LVH_WINDOWS_METHOD_BUFFERED,
  LVH_WINDOWS_FILE_READ_ACCESS | LVH_WINDOWS_FILE_WRITE_ACCESS
);
inline constexpr uint32_t LVH_WINDOWS_IOCTL_READ_OUTPUT_REPORT = lvh_windows_ctl_code(
  LVH_WINDOWS_FILE_DEVICE_LIBVIRTUALHID,
  0x803u,
  LVH_WINDOWS_METHOD_BUFFERED,
  LVH_WINDOWS_FILE_READ_ACCESS
);
inline constexpr uint32_t LVH_WINDOWS_IOCTL_RESET_DEVICES = lvh_windows_ctl_code(
  LVH_WINDOWS_FILE_DEVICE_LIBVIRTUALHID,
  0x804u,
  LVH_WINDOWS_METHOD_BUFFERED,
  LVH_WINDOWS_FILE_READ_ACCESS | LVH_WINDOWS_FILE_WRITE_ACCESS
);

inline constexpr uint32_t LVH_WINDOWS_GAMEPAD_FLAG_SUPPORTS_RUMBLE = 0x00000001u;
inline constexpr uint32_t LVH_WINDOWS_GAMEPAD_FLAG_SUPPORTS_MOTION = 0x00000002u;
inline constexpr uint32_t LVH_WINDOWS_GAMEPAD_FLAG_SUPPORTS_TOUCHPAD = 0x00000004u;
inline constexpr uint32_t LVH_WINDOWS_GAMEPAD_FLAG_SUPPORTS_RGB_LED = 0x00000008u;
inline constexpr uint32_t LVH_WINDOWS_GAMEPAD_FLAG_SUPPORTS_BATTERY = 0x00000010u;
inline constexpr uint32_t LVH_WINDOWS_GAMEPAD_FLAG_SUPPORTS_ADAPTIVE_TRIGGERS = 0x00000020u;
inline constexpr uint32_t LVH_WINDOWS_GAMEPAD_FLAG_SUPPORTS_HAPTICS = 0x00000040u;

enum class LvhWindowsProtocolStatus : uint32_t {
  success = 0,
  invalid_argument = 1,
  unsupported_profile = 2,
  device_not_found = 3,
  backend_failure = 4,
};

enum class LvhWindowsBusType : uint32_t {
  unknown = 0,
  usb = 1,
  bluetooth = 2,
};

enum class LvhWindowsDeviceType : uint32_t {
  gamepad = 1,
  mouse = 2,
  keyboard = 3,
};

enum class LvhWindowsGamepadProfileKind : uint32_t {
  generic = 0,
  xbox_360 = 1,
  xbox_one = 2,
  xbox_series = 3,
  dualsense = 4,
  switch_pro = 5,
  dualshock4 = 6,
  steam_triton = 7,
};

namespace lvh_windows_protocol_detail {
  constexpr uint32_t to_uint32(auto value) noexcept {
    return static_cast<uint32_t>(value);
  }

  using enum LvhWindowsProtocolStatus;
  inline constexpr uint32_t status_success = to_uint32(success);
  inline constexpr uint32_t status_invalid_argument = to_uint32(invalid_argument);
  inline constexpr uint32_t status_unsupported_profile = to_uint32(unsupported_profile);
  inline constexpr uint32_t status_device_not_found = to_uint32(device_not_found);
  inline constexpr uint32_t status_backend_failure = to_uint32(backend_failure);

  using enum LvhWindowsBusType;
  inline constexpr uint32_t bus_unknown = to_uint32(unknown);
  inline constexpr uint32_t bus_usb = to_uint32(usb);
  inline constexpr uint32_t bus_bluetooth = to_uint32(bluetooth);

  using enum LvhWindowsDeviceType;
  inline constexpr uint32_t device_gamepad = to_uint32(gamepad);
  inline constexpr uint32_t device_mouse = to_uint32(mouse);
  inline constexpr uint32_t device_keyboard = to_uint32(keyboard);

  using enum LvhWindowsGamepadProfileKind;
  inline constexpr uint32_t gamepad_generic = to_uint32(generic);
  inline constexpr uint32_t gamepad_xbox_360 = to_uint32(xbox_360);
  inline constexpr uint32_t gamepad_xbox_one = to_uint32(xbox_one);
  inline constexpr uint32_t gamepad_xbox_series = to_uint32(xbox_series);
  inline constexpr uint32_t gamepad_dualsense = to_uint32(dualsense);
  inline constexpr uint32_t gamepad_switch_pro = to_uint32(switch_pro);
  inline constexpr uint32_t gamepad_dualshock4 = to_uint32(dualshock4);
  inline constexpr uint32_t gamepad_steam_triton = to_uint32(steam_triton);
}  // namespace lvh_windows_protocol_detail

inline constexpr uint32_t LVH_WINDOWS_STATUS_SUCCESS = lvh_windows_protocol_detail::status_success;
inline constexpr uint32_t LVH_WINDOWS_STATUS_INVALID_ARGUMENT =
  lvh_windows_protocol_detail::status_invalid_argument;
inline constexpr uint32_t LVH_WINDOWS_STATUS_UNSUPPORTED_PROFILE =
  lvh_windows_protocol_detail::status_unsupported_profile;
inline constexpr uint32_t LVH_WINDOWS_STATUS_DEVICE_NOT_FOUND = lvh_windows_protocol_detail::status_device_not_found;
inline constexpr uint32_t LVH_WINDOWS_STATUS_BACKEND_FAILURE = lvh_windows_protocol_detail::status_backend_failure;

inline constexpr uint32_t LVH_WINDOWS_BUS_UNKNOWN = lvh_windows_protocol_detail::bus_unknown;
inline constexpr uint32_t LVH_WINDOWS_BUS_USB = lvh_windows_protocol_detail::bus_usb;
inline constexpr uint32_t LVH_WINDOWS_BUS_BLUETOOTH = lvh_windows_protocol_detail::bus_bluetooth;

inline constexpr uint32_t LVH_WINDOWS_DEVICE_GAMEPAD = lvh_windows_protocol_detail::device_gamepad;
inline constexpr uint32_t LVH_WINDOWS_DEVICE_MOUSE = lvh_windows_protocol_detail::device_mouse;
inline constexpr uint32_t LVH_WINDOWS_DEVICE_KEYBOARD = lvh_windows_protocol_detail::device_keyboard;

inline constexpr uint32_t LVH_WINDOWS_MOUSE_INPUT_REPORT_SIZE = 7u;
inline constexpr uint32_t LVH_WINDOWS_KEYBOARD_INPUT_REPORT_SIZE = 18u;
inline constexpr uint32_t LVH_WINDOWS_KEYBOARD_OUTPUT_REPORT_SIZE = 1u;

inline constexpr uint32_t LVH_WINDOWS_GAMEPAD_GENERIC = lvh_windows_protocol_detail::gamepad_generic;
inline constexpr uint32_t LVH_WINDOWS_GAMEPAD_XBOX_360 = lvh_windows_protocol_detail::gamepad_xbox_360;
inline constexpr uint32_t LVH_WINDOWS_GAMEPAD_XBOX_ONE = lvh_windows_protocol_detail::gamepad_xbox_one;
inline constexpr uint32_t LVH_WINDOWS_GAMEPAD_XBOX_SERIES = lvh_windows_protocol_detail::gamepad_xbox_series;
inline constexpr uint32_t LVH_WINDOWS_GAMEPAD_DUALSENSE = lvh_windows_protocol_detail::gamepad_dualsense;
inline constexpr uint32_t LVH_WINDOWS_GAMEPAD_SWITCH_PRO = lvh_windows_protocol_detail::gamepad_switch_pro;
inline constexpr uint32_t LVH_WINDOWS_GAMEPAD_DUALSHOCK4 =
  lvh_windows_protocol_detail::gamepad_dualshock4;
inline constexpr uint32_t LVH_WINDOWS_GAMEPAD_STEAM_TRITON =
  lvh_windows_protocol_detail::gamepad_steam_triton;

#pragma pack(push, 1)

struct LvhWindowsDeviceHardwareIds {
  uint16_t vendor_id;
  uint16_t product_id;
  uint16_t device_version;
  uint8_t report_id;
  std::array<uint8_t, 7> reserved0;
};

struct LvhWindowsDeviceReportSizes {
  uint32_t input_report_size;
  uint32_t output_report_size;
  uint32_t report_descriptor_size;
  uint32_t name_size;
  uint32_t manufacturer_size;
  uint32_t stable_id_size;
};

struct LvhWindowsSessionToken {
  std::array<uint8_t, LVH_WINDOWS_SESSION_TOKEN_SIZE> bytes;
};

struct LvhWindowsCreateDeviceRequest {
  uint32_t version;
  uint32_t size;
  uint64_t client_device_id;
  uint32_t device_type;
  uint32_t bus_type;
  uint32_t gamepad_kind;
  uint32_t flags;
  LvhWindowsDeviceHardwareIds hardware_ids;
  LvhWindowsDeviceReportSizes report_sizes;
  std::array<uint8_t, LVH_WINDOWS_MAX_REPORT_DESCRIPTOR_SIZE> report_descriptor;
  std::array<char, LVH_WINDOWS_MAX_DEVICE_NAME_SIZE> name;
  std::array<char, LVH_WINDOWS_MAX_MANUFACTURER_SIZE> manufacturer;
  std::array<char, LVH_WINDOWS_MAX_STABLE_ID_SIZE> stable_id;
};

struct LvhWindowsCreateDeviceResponse {
  uint32_t version;
  uint32_t size;
  uint32_t status;
  uint32_t reserved0;
  uint64_t driver_device_id;
  /**
   * Broker-duplicated per-device transport handle.
   *
   * This is zero for VHF devices hosted by the control driver. Xbox 360
   * software devices use it for their private, token-authenticated UMDF
   * channel. The value is valid only in the requesting client process.
   */
  uint64_t transport_handle;
  LvhWindowsSessionToken session_token;
  std::array<char, LVH_WINDOWS_MAX_DEVICE_PATH_SIZE> device_path;
};

struct LvhWindowsDestroyDeviceRequest {
  uint32_t version;
  uint32_t size;
  uint64_t driver_device_id;
  LvhWindowsSessionToken session_token;
};

struct LvhWindowsResetDevicesRequest {
  uint32_t version;
  uint32_t size;
};

struct LvhWindowsSubmitInputReportRequest {
  uint32_t version;
  uint32_t size;
  uint64_t driver_device_id;
  LvhWindowsSessionToken session_token;
  uint32_t report_size;
  uint32_t reserved0;
  std::array<uint8_t, LVH_WINDOWS_MAX_INPUT_REPORT_SIZE> report;
};

struct LvhWindowsOutputReportEvent {
  uint32_t version;
  uint32_t size;
  uint64_t driver_device_id;
  uint32_t report_size;
  uint32_t reserved0;
  std::array<uint8_t, LVH_WINDOWS_MAX_OUTPUT_REPORT_SIZE> report;
};

#pragma pack(pop)
