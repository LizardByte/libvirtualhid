/**
 * @file src/shared/xbox_protocol.hpp
 * @brief Xbox One-family report layouts shared across backends.
 */
#pragma once

#include <cstddef>
#include <cstdint>
#include <libvirtualhid/types.hpp>

namespace lvh::detail::xbox {

  inline constexpr std::size_t normalized_input_size = 17;  ///< Common Xbox HID state before platform framing.

  /**
   * @brief Identify profiles that use the Xbox One-family HID report.
   * @param kind Requested gamepad profile.
   * @return Whether the profile uses the 17-byte input and four-motor output layout.
   */
  constexpr bool uses_gip_layout(GamepadProfileKind kind) {
    using enum GamepadProfileKind;
    return kind == xbox_one || kind == xbox_series || kind == xbox_elite_series_2;
  }

  /**
   * @brief Translate a wired Xbox profile to its Bluetooth product ID.
   * @param profile Requested device profile.
   * @return Bluetooth product ID or the original ID for other profiles.
   */
  constexpr std::uint16_t bluetooth_product_id(const DeviceProfile &profile) {
    using enum GamepadProfileKind;
    switch (profile.gamepad_kind) {
      case xbox_one:
        return 0x0B20;
      case xbox_series:
        return 0x0B13;
      case xbox_elite_series_2:
        return 0x0B22;
      default:
        return profile.product_id;
    }
  }

  /**
   * @brief Encode independent paddles in Elite hardware order P1, P2, P3, P4.
   *
   * SDL numbers paddles across the controller, while Xbox numbers down each side.
   *
   * @param buttons Logical gamepad buttons.
   * @return Four paddle bits, starting with the upper right paddle.
   */
  inline std::uint8_t elite_paddles(const ButtonSet &buttons) {
    using enum GamepadButton;
    return static_cast<std::uint8_t>(
      (buttons.test(paddle1) ? 0x01U : 0U) | (buttons.test(paddle3) ? 0x02U : 0U) |
      (buttons.test(paddle2) ? 0x04U : 0U) | (buttons.test(paddle4) ? 0x08U : 0U)
    );
  }

}  // namespace lvh::detail::xbox
