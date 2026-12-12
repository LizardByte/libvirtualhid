/**
 * @file src/platform/shared/xbox_gip_transport.hpp
 * @brief Wired Xbox Game Input Protocol reports shared by Windows and macOS.
 */
#pragma once

#include "shared/xbox_protocol.hpp"

#include <algorithm>
#include <cstddef>
#include <cstdint>
#include <span>
#include <vector>

namespace lvh::detail::xbox {

  inline constexpr std::uint8_t gip_input_command = 0x20;
  inline constexpr std::size_t gip_header_size = 4;

  /**
   * @brief Size a wired GIP state packet.
   * @param kind Xbox model selecting the payload layout.
   * @return Input size including the command header.
   */
  constexpr std::size_t gip_state_size(GamepadProfileKind kind) {
    const auto payload_size = kind == GamepadProfileKind::xbox_elite_series_2 ? 47U : 16U;
    return gip_header_size + payload_size;
  }

  /**
   * @brief Package the wired state command.
   * @param state Logical gamepad input.
   * @param packed Unnumbered Xbox HID report containing axes and triggers.
   * @param kind Xbox model selecting the state payload and extra buttons.
   * @return GIP state report or an empty vector if axes are missing.
   */
  inline std::vector<std::uint8_t> make_gip_state_report(
    const GamepadState &state,
    std::span<const std::uint8_t> packed,
    GamepadProfileKind kind
  ) {
    if (packed.size() < 12U) {
      return {};
    }

    using enum GamepadButton;
    const auto pressed = [&state](GamepadButton button, unsigned int bit) {
      return state.buttons.test(button) ? (1U << bit) : 0U;
    };
    std::vector<std::uint8_t> report(gip_state_size(kind));
    report[0] = gip_input_command;
    report[3] = static_cast<std::uint8_t>(report.size() - gip_header_size);
    report[4] = static_cast<std::uint8_t>(pressed(start, 2) | pressed(back, 3) | pressed(a, 4) | pressed(b, 5) | pressed(x, 6) | pressed(y, 7));
    report[5] = static_cast<std::uint8_t>(pressed(dpad_up, 0) | pressed(dpad_down, 1) | pressed(dpad_left, 2) | pressed(dpad_right, 3) | pressed(left_shoulder, 4) | pressed(right_shoulder, 5) | pressed(left_stick, 6) | pressed(right_stick, 7));
    std::copy_n(packed.begin() + 8, 4, report.begin() + 6);  // Triggers.
    std::copy_n(packed.begin(), 8, report.begin() + 10);  // Sticks.
    for (const auto index : {12U, 13U, 16U, 17U}) {
      report[index] = static_cast<std::uint8_t>(0xFFU - report[index]);
    }
    for (const auto index : {11U, 13U, 15U, 17U}) {
      report[index] = std::to_integer<std::uint8_t>(std::byte {report[index]} ^ std::byte {0x80});
    }
    if (kind == GamepadProfileKind::xbox_elite_series_2) {
      // The 5.17+ GIP payload carries the paddle mask at offset 14 and
      // the active profile at offset 20. Leave the latter zero (unmapped).
      report[gip_header_size + 14U] = elite_paddles(state.buttons);
    } else if (kind == GamepadProfileKind::xbox_series && state.buttons.test(misc1)) {
      report[18] = 0x01;
    }
    return report;
  }

}  // namespace lvh::detail::xbox
