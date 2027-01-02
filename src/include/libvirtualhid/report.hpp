/**
 * @file src/include/libvirtualhid/report.hpp
 * @brief Gamepad state normalization, report packing, and output parsing declarations.
 */
#pragma once

// standard includes
#include <cstdint>
#include <optional>
#include <vector>

// local includes
#include <libvirtualhid/types.hpp>

namespace lvh::reports {

  /**
   * @brief Clamp a stick axis value to the normalized range.
   *
   * @param value Axis value.
   * @return Clamped axis value in the inclusive range `[-1.0, 1.0]`.
   */
  float clamp_axis(float value);

  /**
   * @brief Clamp a trigger value to the normalized range.
   *
   * @param value Trigger value.
   * @return Clamped trigger value in the inclusive range `[0.0, 1.0]`.
   */
  float clamp_trigger(float value);

  /**
   * @brief Convert a normalized axis value to a signed HID axis value.
   *
   * @param value Axis value in the inclusive range `[-1.0, 1.0]`.
   * @return Signed 16-bit HID axis value.
   */
  std::int16_t normalize_axis(float value);

  /**
   * @brief Convert a normalized trigger value to an unsigned HID trigger value.
   *
   * @param value Trigger value in the inclusive range `[0.0, 1.0]`.
   * @return Unsigned 8-bit HID trigger value.
   */
  std::uint8_t normalize_trigger(float value);

  /**
   * @brief Normalize all scalar fields in a gamepad state.
   *
   * @param state Gamepad state to normalize.
   * @return Normalized gamepad state.
   */
  GamepadState normalize_state(const GamepadState &state);

  /**
   * @brief Convert directional pad buttons to a HID hat switch value.
   *
   * @param buttons Button set containing directional pad state.
   * @return HID hat switch value, or `8` for neutral.
   */
  std::uint8_t hat_from_buttons(const ButtonSet &buttons);

  /**
   * @brief Pack a gamepad state into the profile's input report format.
   *
   * @param profile Device profile used for report identity and size.
   * @param state Gamepad state to pack.
   * @return Packed input report bytes.
   */
  std::vector<std::uint8_t> pack_input_report(const DeviceProfile &profile, const GamepadState &state);

  /**
   * @brief Parse a backend output report into the profile-neutral output model.
   *
   * @param profile Device profile used for report identity and capabilities.
   * @param report Raw HID output report bytes.
   * @return Parsed gamepad output. Unrecognized reports are returned as raw reports.
   */
  GamepadOutput parse_output_report(const DeviceProfile &profile, const std::vector<std::uint8_t> &report);

  /**
   * @brief Parse a backend output report into zero or more profile-neutral output events.
   *
   * @param profile Device profile used for report identity and capabilities.
   * @param report Raw HID output report bytes.
   * @return Parsed gamepad outputs. Unrecognized reports are returned as one raw-report event.
   */
  std::vector<GamepadOutput> parse_output_reports(const DeviceProfile &profile, const std::vector<std::uint8_t> &report);

  /**
   * @brief Per-actuator rumble frequency components for a Switch Pro
   *        (UHID 0x10) rumble report.
   */
  struct SwitchRumbleComponents {
    std::uint16_t left_low;
    std::uint16_t left_high;
    std::uint16_t right_low;
    std::uint16_t right_high;
  };

  /**
   * @brief Decode a Switch Pro (UHID 0x10) rumble report into per-side
   *        low/high frequency components.
   *
   * @param report Raw rumble report bytes (report id 0x01 or 0x10).
   * @return Per-side components, or `std::nullopt` if the report is
   *         malformed or either actuator frame fails to decode.
   */
  std::optional<SwitchRumbleComponents> decode_switch_rumble_components(const std::vector<std::uint8_t> &report);

  /**
   * @brief Legacy 2-motor representation derived from per-side rumble
   *        frequency components.
   *
   * Each motor takes the stronger of that side's two frequency
   * components. This conversion is opt-in and does not modify the
   * existing `low_frequency_rumble` / `high_frequency_rumble` fields.
   */
  struct SwitchRumbleLegacyMotors {
    std::uint16_t left;
    std::uint16_t right;
  };

  /**
   * @brief Convert per-side rumble frequency components to the legacy
   *        2-motor representation (opt-in).
   *
   * @param components Per-side components.
   * @return Legacy motors; left = max(left_low, left_high),
   *         right = max(right_low, right_high).
   */
  SwitchRumbleLegacyMotors legacy_convert(const SwitchRumbleComponents &components);

}  // namespace lvh::reports
