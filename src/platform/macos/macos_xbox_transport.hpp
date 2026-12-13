/**
 * @file src/platform/macos/macos_xbox_transport.hpp
 * @brief Steam- and GameController-compatible macOS HID transport for Xbox gamepad profiles.
 */
#pragma once

#include "platform/shared/xbox_bluetooth_transport.hpp"
#include "platform/shared/xbox_gip_transport.hpp"

#include <algorithm>
#include <array>
#include <cstddef>
#include <cstdint>
#include <libvirtualhid/profiles.hpp>
#include <libvirtualhid/report.hpp>
#include <span>
#include <vector>

namespace lvh::detail::macos {

  /**
   * @brief Size the combined state and Guide commands used by Steam on macOS.
   * @param kind Xbox model selecting the state layout.
   * @return Combined report length in bytes.
   */
  constexpr std::size_t xbox_gip_input_report_size(GamepadProfileKind kind) {
    return xbox::gip_state_size(kind) + 5U;
  }

  /**
   * @brief Append the Guide command to a wired Xbox state for Steam on macOS.
   * @param state Logical gamepad input.
   * @param packed Normalized Xbox HID input.
   * @param kind Xbox model selecting the wired layout.
   * @return Combined GIP commands or an empty report for invalid input.
   */
  inline std::vector<std::uint8_t> xbox_gip_transport_input_report(
    const GamepadState &state,
    std::span<const std::uint8_t> packed,
    GamepadProfileKind kind
  ) {
    auto report = xbox::make_gip_state_report(state, packed, kind);
    if (!report.empty()) {
      report.insert(report.end(), {0x07, 0x20, 0, 1, static_cast<std::uint8_t>(state.buttons.test(GamepadButton::guide))});
    }
    return report;
  }

  /**
   * @brief Build the macOS Xbox One-family HID descriptor.
   *
   * IOHIDUserDevice exposes its transport as Virtual even when Bluetooth is
   * requested, so Steam selects its wired GIP decoder for these IDs, while
   * Apple's GameController framework decodes only the Bluetooth input report.
   * The device therefore declares both: the Xbox Bluetooth gamepad collection
   * and a vendor collection that carries GIP input and wired rumble output.
   *
   * @param kind Xbox model selecting the Bluetooth and wired report layouts.
   * @return HID report descriptor bytes.
   */
  inline std::vector<std::uint8_t> xbox_gip_report_descriptor(GamepadProfileKind kind) {
    auto descriptor = xbox_bluetooth::make_xbox_bluetooth_report_descriptor(kind, kind == GamepadProfileKind::xbox_elite_series_2);
    const std::array<std::uint8_t, 27> gip_collection {
      0x06,
      0x00,
      0xFF,  // Usage Page (Vendor Defined)
      0x09,
      0x01,  // Usage (Vendor Defined 1)
      0xA1,
      0x01,  // Collection (Application)
      0x15,
      0x00,  // Logical Minimum (0)
      0x26,
      0xFF,
      0x00,  // Logical Maximum (255)
      0x75,
      0x08,  // Report Size (8)
      0x85,
      xbox::gip_input_command,  // Report ID (GIP input command)
      0x95,
      static_cast<std::uint8_t>(xbox_gip_input_report_size(kind) - 1U),
      0x81,
      0x02,  // Input (Data, Variable, Absolute)
      0x85,
      0x09,  // Wired GIP rumble output
      0x95,
      0x0C,
      0x91,
      0x02,  // Output (Data, Variable, Absolute)
      0xC0,  // End Collection
    };
    descriptor.insert(descriptor.end(), gip_collection.begin(), gip_collection.end());
    return descriptor;
  }

  /**
   * @brief Build the Xbox Bluetooth input report sent alongside GIP input.
   *
   * GameController decodes buttons in the compact firmware 5 order (A, B, X,
   * Y, bumpers, View, Menu, then stick clicks). Keep the original 25-byte
   * broker framing for One and Series.
   * Elite uses the native 20-byte Bluetooth report with independent paddles.
   *
   * @param state Gamepad state.
   * @param packed Input report packed for the requested Xbox profile.
   * @param kind Requested Xbox model.
   * @return Bluetooth input report, or empty when `packed` is too short.
   */
  inline std::vector<std::uint8_t> xbox_bluetooth_transport_input_report(
    const GamepadState &state,
    std::span<const std::uint8_t> packed,
    GamepadProfileKind kind
  ) {
    if (packed.size() < 15U) {
      return {};
    }

    using enum GamepadButton;
    const auto pressed = [&state](GamepadButton button, unsigned int bit) {
      return state.buttons.test(button) ? (1U << bit) : 0U;
    };
    const auto elite = kind == GamepadProfileKind::xbox_elite_series_2;
    std::vector<std::uint8_t> report(elite ? xbox_bluetooth::input_report_size(kind) : xbox_gip_input_report_size(kind));
    report[0] = xbox_bluetooth::xbox_bluetooth_input_report_id;
    std::copy_n(packed.begin(), 12, report.begin() + 1);  // Sticks and triggers.
    report[13] = packed[14];  // Hat switch.
    report[14] = static_cast<std::uint8_t>(pressed(a, 0) | pressed(b, 1) | pressed(x, 2) | pressed(y, 3) | pressed(left_shoulder, 4) | pressed(right_shoulder, 5) | pressed(back, 6) | pressed(start, 7));
    report[15] = static_cast<std::uint8_t>(pressed(left_stick, 0) | pressed(right_stick, 1) | pressed(guide, 2));
    if (elite) {
      report[19] = xbox::elite_paddles(state.buttons);
      report[18] = report[19];
    } else if (kind == GamepadProfileKind::xbox_series && state.buttons.test(misc1)) {
      report[16] = 0x01;
    }
    return report;
  }

  /**
   * @brief Select the macOS Xbox transport for built-in Microsoft identities.
   * @param profile Requested device profile.
   * @return Whether the model and IDs identify a supported Xbox controller.
   */
  inline bool uses_xbox_transport(const DeviceProfile &profile) {
    if (profile.vendor_id != 0x045E) {
      return false;
    }
    using enum GamepadProfileKind;
    switch (profile.gamepad_kind) {
      case xbox_360:
        return profile.product_id == 0x028E;
      case xbox_one:
        return profile.product_id == 0x02EA;
      case xbox_series:
        return profile.product_id == 0x0B12;
      case xbox_elite_series_2:
        return profile.product_id == 0x0B00;
      default:
        return false;
    }
  }

  /**
   * @brief Resolve the Xbox identity and report descriptor presented by the broker.
   * @param requested Public profile.
   * @return macOS transport profile, or the original profile for other devices.
   */
  inline DeviceProfile xbox_transport_profile(const DeviceProfile &requested) {
    if (!uses_xbox_transport(requested)) {
      return requested;
    }

    if (requested.gamepad_kind != GamepadProfileKind::xbox_360) {
      auto transport = requested;
      transport.bus_type = BusType::bluetooth;
      transport.product_id = xbox::bluetooth_product_id(requested);
      transport.version = 0x0513;
      transport.report_id = xbox::gip_input_command;
      transport.input_report_size = xbox_gip_input_report_size(requested.gamepad_kind);
      transport.output_report_size = 9;
      transport.report_descriptor = xbox_gip_report_descriptor(requested.gamepad_kind);
      return transport;
    }

    // macOS Steam maps 045e:028e version 0114 as fifteen numbered buttons,
    // six axes, and a USB device.
    auto transport = profiles::xbox_360();
    transport.name = requested.name;
    transport.report_descriptor = {
      0x05,
      0x01,  // Generic Desktop
      0x09,
      0x05,  // Game Pad
      0xA1,
      0x01,  // Application collection
      0x85,
      0x01,  // Report ID 1
      0x05,
      0x09,  // Button page
      0x19,
      0x01,  // Button 1
      0x29,
      0x10,  // Button 16 (optional miscellaneous input)
      0x15,
      0x00,
      0x25,
      0x01,
      0x75,
      0x01,
      0x95,
      0x10,
      0x81,
      0x02,  // Fifteen mapped buttons and optional Share
      0x05,
      0x01,  // Generic Desktop
      0x15,
      0x00,
      0x26,
      0xFF,
      0x00,
      0x75,
      0x08,
      0x95,
      0x06,
      0x09,
      0x30,  // X
      0x09,
      0x31,  // Y
      0x09,
      0x32,  // Z (left trigger)
      0x09,
      0x33,  // Rx
      0x09,
      0x34,  // Ry
      0x09,
      0x35,  // Rz (right trigger)
      0x81,
      0x02,
      0x06,
      0x00,
      0xFF,  // Vendor-defined rumble output
      0x09,
      0x01,
      0x15,
      0x00,
      0x26,
      0xFF,
      0x00,
      0x75,
      0x08,
      0x95,
      0x04,
      0x91,
      0x02,
      0xC0,
    };
    return transport;
  }

  inline std::vector<std::uint8_t> xbox_transport_input_report(const GamepadState &state) {
    auto report = reports::pack_input_report(profiles::xbox_360(), state);
    if (report.size() != 9U) {
      return {};
    }

    using enum GamepadButton;
    // SDL's macOS mapping for this identity assigns stick clicks to 6/7,
    // Start/Back/Guide to 8/9/10, and the D-pad to buttons 11 through 14.
    const auto button = [&state](GamepadButton value, unsigned int bit) {
      return state.buttons.test(value) ? (1U << bit) : 0U;
    };
    const auto bits = button(a, 0) | button(b, 1) | button(x, 2) | button(y, 3) |
                      button(left_shoulder, 4) | button(right_shoulder, 5) |
                      button(left_stick, 6) | button(right_stick, 7) |
                      button(start, 8) | button(back, 9) | button(guide, 10) |
                      button(dpad_up, 11) | button(dpad_down, 12) |
                      button(dpad_left, 13) | button(dpad_right, 14) |
                      button(misc1, 15);
    report[1] = static_cast<std::uint8_t>(bits & 0xFFU);
    report[2] = static_cast<std::uint8_t>((bits >> 8U) & 0xFFU);
    report[4] = static_cast<std::uint8_t>(0xFFU - report[4]);
    report[7] = static_cast<std::uint8_t>(0xFFU - report[7]);
    return report;
  }

}  // namespace lvh::detail::macos
