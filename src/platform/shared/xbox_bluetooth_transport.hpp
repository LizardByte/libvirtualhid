/**
 * @file src/platform/shared/xbox_bluetooth_transport.hpp
 * @brief Xbox Bluetooth HID descriptor and input report shared by Linux and macOS.
 */
#pragma once

#include "shared/xbox_protocol.hpp"

#include <algorithm>
#include <array>
#include <cstddef>
#include <cstdint>
#include <iterator>
#include <libvirtualhid/types.hpp>
#include <span>
#include <vector>

namespace lvh::detail::xbox_bluetooth {
  inline constexpr std::uint8_t xbox_bluetooth_input_report_id = 0x01;
  inline constexpr std::uint8_t xbox_bluetooth_rumble_report_id = 0x03;
  inline constexpr std::uint8_t xbox_bluetooth_battery_report_id = 0x04;
  inline constexpr std::size_t battery_report_size = 2;

  /**
   * @brief Convert client charge to the four wireless Xbox battery levels.
   * @param battery Latest client battery reading.
   * @return Report ID 4 and the wireless source flag combined with the charge level.
   */
  inline std::vector<std::uint8_t> make_battery_report(const GamepadBattery &battery) {
    const auto percentage = battery.percentage;
    std::uint8_t level = 3;
    if (percentage <= 25U) {
      level = 0;
    } else if (percentage <= 55U) {
      level = 1;
    } else if (percentage <= 85U) {
      level = 2;
    }
    return {xbox_bluetooth_battery_report_id, static_cast<std::uint8_t>(0x04U | level)};
  }

  /**
   * @brief Get the Bluetooth input size including the report ID.
   * @param kind Xbox profile selecting the standard or Elite 5.13+ layout.
   * @return Number of bytes in report 1.
   */
  constexpr std::size_t input_report_size(GamepadProfileKind kind) {
    return kind == GamepadProfileKind::xbox_elite_series_2 ? 20U : 17U;
  }

  /**
   * @brief Build an Xbox Bluetooth gamepad descriptor with optional battery input.
   * @param kind Xbox profile selecting the secondary button fields.
   * @param include_battery Whether to declare battery report 4.
   * @return HID report descriptor.
   */
  inline std::vector<std::uint8_t> make_xbox_bluetooth_report_descriptor(GamepadProfileKind kind, bool include_battery) {
    // Match the Xbox Bluetooth input, rumble, and battery report layout.
    // Steam's HIDAPI driver reads these byte offsets for wireless Xbox pads.
    std::vector<std::uint8_t> descriptor {
      0x05,
      0x01,  // Usage Page (Generic Desktop)
      0x09,
      0x05,  // Usage (Game Pad)
      0xA1,
      0x01,  // Collection (Application)
      0x85,
      xbox_bluetooth_input_report_id,  // Report ID (1)
      0x09,
      0x01,  // Usage (Pointer)
      0xA1,
      0x00,  // Collection (Physical)
      0x09,
      0x30,  // Usage (X)
      0x09,
      0x31,  // Usage (Y)
      0x15,
      0x00,  // Logical Minimum (0)
      0x27,
      0xFF,
      0xFF,
      0x00,
      0x00,  // Logical Maximum (65534)
      0x95,
      0x02,  // Report Count (2)
      0x75,
      0x10,  // Report Size (16)
      0x81,
      0x02,  // Input (Data, Variable, Absolute)
      0xC0,  // End Collection
      0x09,
      0x01,  // Usage (Pointer)
      0xA1,
      0x00,  // Collection (Physical)
      0x09,
      0x33,  // Usage (Rx)
      0x09,
      0x34,  // Usage (Ry)
      0x15,
      0x00,  // Logical Minimum (0)
      0x27,
      0xFF,
      0xFF,
      0x00,
      0x00,  // Logical Maximum (65534)
      0x95,
      0x02,  // Report Count (2)
      0x75,
      0x10,  // Report Size (16)
      0x81,
      0x02,  // Input (Data, Variable, Absolute)
      0xC0,  // End Collection
      0x05,
      0x01,  // Usage Page (Generic Desktop)
      0x09,
      0x32,  // Usage (Z)
      0x15,
      0x00,  // Logical Minimum (0)
      0x26,
      0xFF,
      0x03,  // Logical Maximum (1023)
      0x95,
      0x01,  // Report Count (1)
      0x75,
      0x0A,  // Report Size (10)
      0x81,
      0x02,  // Input (Data, Variable, Absolute)
      0x15,
      0x00,  // Logical Minimum (0)
      0x25,
      0x00,  // Logical Maximum (0)
      0x75,
      0x06,  // Report Size (6)
      0x95,
      0x01,  // Report Count (1)
      0x81,
      0x03,  // Input (Constant, Variable, Absolute)
      0x05,
      0x01,  // Usage Page (Generic Desktop)
      0x09,
      0x35,  // Usage (Rz)
      0x15,
      0x00,  // Logical Minimum (0)
      0x26,
      0xFF,
      0x03,  // Logical Maximum (1023)
      0x95,
      0x01,  // Report Count (1)
      0x75,
      0x0A,  // Report Size (10)
      0x81,
      0x02,  // Input (Data, Variable, Absolute)
      0x15,
      0x00,  // Logical Minimum (0)
      0x25,
      0x00,  // Logical Maximum (0)
      0x75,
      0x06,  // Report Size (6)
      0x95,
      0x01,  // Report Count (1)
      0x81,
      0x03,  // Input (Constant, Variable, Absolute)
      0x05,
      0x01,  // Usage Page (Generic Desktop)
      0x09,
      0x39,  // Usage (Hat Switch)
      0x15,
      0x01,  // Logical Minimum (1)
      0x25,
      0x08,  // Logical Maximum (8)
      0x35,
      0x00,  // Physical Minimum (0)
      0x46,
      0x3B,
      0x01,  // Physical Maximum (315)
      0x66,
      0x14,
      0x00,  // Unit (Degrees)
      0x75,
      0x04,  // Report Size (4)
      0x95,
      0x01,  // Report Count (1)
      0x81,
      0x42,  // Input (Data, Variable, Absolute, Null State)
      0x75,
      0x04,  // Report Size (4)
      0x95,
      0x01,  // Report Count (1)
      0x15,
      0x00,  // Logical Minimum (0)
      0x25,
      0x00,  // Logical Maximum (0)
      0x35,
      0x00,  // Physical Minimum (0)
      0x45,
      0x00,  // Physical Maximum (0)
      0x65,
      0x00,  // Unit (None)
      0x81,
      0x03,  // Input (Constant, Variable, Absolute)
      0x05,
      0x09,  // Usage Page (Button)
      0x19,
      0x01,  // Usage Minimum (Button 1)
      0x29,
      0x0F,  // Usage Maximum (Button 15)
      0x15,
      0x00,  // Logical Minimum (0)
      0x25,
      0x01,  // Logical Maximum (1)
      0x75,
      0x01,  // Report Size (1)
      0x95,
      0x0F,  // Report Count (15)
      0x81,
      0x02,  // Input (Data, Variable, Absolute)
      0x15,
      0x00,  // Logical Minimum (0)
      0x25,
      0x00,  // Logical Maximum (0)
      0x75,
      0x01,  // Report Size (1)
      0x95,
      0x01,  // Report Count (1)
      0x81,
      0x03,  // Input (Constant, Variable, Absolute)
    };

    if (kind == GamepadProfileKind::xbox_elite_series_2) {
      // SDL's descriptor parser reads Order Movie (profile zero) followed
      // by Assign Selection. Its fixed-layout decoder reads bytes 17 and 19.
      // Mirror the paddles in byte 18 as buttons 21-24 for Linux hid-generic.
      descriptor.insert(descriptor.end(), {0x75, 0x08, 0x95, 0x01, 0x81, 0x03});  // Reserved byte 16
      descriptor.insert(descriptor.end(), {0x05, 0x0C, 0x09, 0x85, 0x25, 0x03, 0x81, 0x02});  // Profile
      descriptor.insert(descriptor.end(), {0x05, 0x09, 0x19, 0x15, 0x29, 0x18, 0x25, 0x01});
      descriptor.insert(descriptor.end(), {0x75, 0x01, 0x95, 0x04, 0x81, 0x02, 0x81, 0x03});
      descriptor.insert(descriptor.end(), {0x05, 0x0C, 0x09, 0x81, 0x25, 0x0F});  // Paddle mask
      descriptor.insert(descriptor.end(), {0x75, 0x04, 0x95, 0x01, 0x81, 0x02, 0x81, 0x03});
    } else {
      descriptor.insert(descriptor.end(), {0x05, 0x0C, 0x0A, 0xB2, 0x00});  // Consumer Record
      descriptor.insert(descriptor.end(), {0x15, 0x00, 0x25, 0x01, 0x95, 0x01, 0x75, 0x01, 0x81, 0x02});
      descriptor.insert(descriptor.end(), {0x15, 0x00, 0x25, 0x00, 0x75, 0x07, 0x95, 0x01, 0x81, 0x03});
    }

    constexpr std::uint8_t rumble_descriptor[] {
      0x05,
      0x0F,  // Usage Page (Physical Interface Device)
      0x09,
      0x21,  // Usage (Set Effect Report)
      0x85,
      xbox_bluetooth_rumble_report_id,  // Report ID (3)
      0xA1,
      0x02,  // Collection (Logical)
      0x09,
      0x97,  // Usage (DC Enable Actuators)
      0x15,
      0x00,  // Logical Minimum (0)
      0x25,
      0x01,  // Logical Maximum (1)
      0x75,
      0x04,  // Report Size (4)
      0x95,
      0x01,  // Report Count (1)
      0x91,
      0x02,  // Output (Data, Variable, Absolute)
      0x15,
      0x00,  // Logical Minimum (0)
      0x25,
      0x00,  // Logical Maximum (0)
      0x75,
      0x04,  // Report Size (4)
      0x95,
      0x01,  // Report Count (1)
      0x91,
      0x03,  // Output (Constant, Variable, Absolute)
      0x09,
      0x70,  // Usage (Magnitude)
      0x15,
      0x00,  // Logical Minimum (0)
      0x25,
      0x64,  // Logical Maximum (100)
      0x75,
      0x08,  // Report Size (8)
      0x95,
      0x04,  // Report Count (4)
      0x91,
      0x02,  // Output (Data, Variable, Absolute)
      0x09,
      0x50,  // Usage (Duration)
      0x66,
      0x01,
      0x10,  // Unit (Seconds)
      0x55,
      0x0E,  // Unit Exponent (-2)
      0x15,
      0x00,  // Logical Minimum (0)
      0x26,
      0xFF,
      0x00,  // Logical Maximum (255)
      0x75,
      0x08,  // Report Size (8)
      0x95,
      0x01,  // Report Count (1)
      0x91,
      0x02,  // Output (Data, Variable, Absolute)
      0x09,
      0xA7,  // Usage (Start Delay)
      0x15,
      0x00,  // Logical Minimum (0)
      0x26,
      0xFF,
      0x00,  // Logical Maximum (255)
      0x75,
      0x08,  // Report Size (8)
      0x95,
      0x01,  // Report Count (1)
      0x91,
      0x02,  // Output (Data, Variable, Absolute)
      0x65,
      0x00,  // Unit (None)
      0x55,
      0x00,  // Unit Exponent (0)
      0x09,
      0x7C,  // Usage (Loop Count)
      0x15,
      0x00,  // Logical Minimum (0)
      0x26,
      0xFF,
      0x00,  // Logical Maximum (255)
      0x75,
      0x08,  // Report Size (8)
      0x95,
      0x01,  // Report Count (1)
      0x91,
      0x02,  // Output (Data, Variable, Absolute)
      0xC0,  // End Collection
    };
    descriptor.insert(descriptor.end(), std::begin(rumble_descriptor), std::end(rumble_descriptor));

    if (include_battery) {
      // Keep the native wireless/source flag in a byte and the logical
      // range within the four Xbox Bluetooth battery levels.
      constexpr std::array<std::uint8_t, 16> battery_descriptor {
        0x05,
        0x06,  // Usage Page (Generic Device Controls)
        0x09,
        0x20,  // Usage (Battery Strength)
        0x85,
        xbox_bluetooth_battery_report_id,  // Report ID (4)
        0x15,
        0x04,  // Logical Minimum (wireless, empty)
        0x25,
        0x07,  // Logical Maximum (wireless, full)
        0x75,
        0x08,  // Report Size (8)
        0x95,
        0x01,  // Report Count (1)
        0x81,
        0x02,  // Input (Data, Variable, Absolute)
      };
      descriptor.insert(descriptor.end(), battery_descriptor.begin(), battery_descriptor.end());
    }

    descriptor.push_back(0xC0);  // End Collection
    return descriptor;
  }

  /**
   * @brief Convert the common Xbox HID report to Bluetooth report 1.
   * @param state Logical gamepad input.
   * @param packed_report Unnumbered HID report containing axes and hat.
   * @param kind Xbox profile selecting Share or independent rear paddles.
   * @return Bluetooth report, or an empty vector for truncated input.
   */
  inline std::vector<std::uint8_t> make_xbox_bluetooth_input_report(
    const GamepadState &state,
    std::span<const std::uint8_t> packed_report,
    GamepadProfileKind kind
  ) {
    if (packed_report.size() < xbox::normalized_input_size) {
      return {};
    }

    using enum GamepadButton;
    std::vector<std::uint8_t> report(input_report_size(kind), 0);
    report[0] = xbox_bluetooth_input_report_id;
    std::copy_n(packed_report.begin(), 8U, report.begin() + 1U);
    std::copy_n(packed_report.begin() + 8U, 4U, report.begin() + 9U);
    report[13] = packed_report[14];
    report[14] = static_cast<std::uint8_t>(
      (state.buttons.test(a) ? 0x01U : 0U) | (state.buttons.test(b) ? 0x02U : 0U) |
      (state.buttons.test(x) ? 0x08U : 0U) | (state.buttons.test(y) ? 0x10U : 0U) |
      (state.buttons.test(left_shoulder) ? 0x40U : 0U) | (state.buttons.test(right_shoulder) ? 0x80U : 0U)
    );
    report[15] = static_cast<std::uint8_t>(
      (state.buttons.test(back) ? 0x04U : 0U) | (state.buttons.test(start) ? 0x08U : 0U) |
      (state.buttons.test(guide) ? 0x10U : 0U) | (state.buttons.test(left_stick) ? 0x20U : 0U) |
      (state.buttons.test(right_stick) ? 0x40U : 0U)
    );
    if (kind == GamepadProfileKind::xbox_elite_series_2) {
      report[19] = xbox::elite_paddles(state.buttons);
      report[18] = report[19];
    } else if (kind == GamepadProfileKind::xbox_series && state.buttons.test(misc1)) {
      report[16] = 0x01;
    }
    return report;
  }

}  // namespace lvh::detail::xbox_bluetooth
