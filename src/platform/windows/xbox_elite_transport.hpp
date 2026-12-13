/**
 * @file src/platform/windows/xbox_elite_transport.hpp
 * @brief Windows Elite Series 2 HID framing for wired Xbox clients.
 */
#pragma once

#include "platform/shared/xbox_gip_transport.hpp"

#include <cstdint>
#include <initializer_list>
#include <span>
#include <vector>

namespace lvh::detail::windows {

  inline constexpr auto elite_input_size = xbox::gip_state_size(GamepadProfileKind::xbox_elite_series_2);
  inline constexpr std::size_t elite_output_size = 13;

  /**
   * @brief Answer the wired firmware query that enables independent Elite paddles.
   *
   * The response identifies the 5.19 firmware layout with a 47-byte state
   * payload. Match the request sequence and firmware slot.
   *
   * @param report GIP output packet.
   * @return A VHF input report, or an empty vector for other commands.
   */
  inline std::vector<std::uint8_t> elite_firmware_reply(std::span<const std::uint8_t> report) {
    if (report.size() < 9U || report[0] != 0x0C || report[1] != 0x20 || report[3] != 5U || report[4] != 1U) {
      return {};
    }
    std::vector<std::uint8_t> reply {0x0C, 0x20, report[2], 14, 1, report[5], 0, 0, 0, 0, 5, 0, 19, 0};
    reply.resize(elite_input_size);
    return reply;
  }

  /**
   * @brief Package a Guide transition as a separate GIP virtual-key command.
   * @param sequence Input sequence number.
   * @param pressed Current Guide button state.
   * @return Padded VHF report containing the left Windows virtual-key code.
   */
  inline std::vector<std::uint8_t> elite_guide_report(std::uint8_t sequence, bool pressed) {
    std::vector<std::uint8_t> report {0x07, 0x20, sequence, 2, static_cast<std::uint8_t>(pressed), 0x5B};
    report.resize(elite_input_size);
    return report;
  }

  /**
   * @brief Expose the controls in the wired Elite GIP packet to Windows HID clients.
   *
   * The last reserved byte of the state payload carries HID battery strength.
   * Guide and firmware responses use separate report IDs.
   *
   * @return Descriptor for 51-byte inputs and 13-byte outputs.
   */
  inline std::vector<std::uint8_t> xbox_elite_report_descriptor() {
    std::vector<std::uint8_t> descriptor;
    const auto append = [&descriptor](std::initializer_list<std::uint8_t> bytes) {
      descriptor.insert(descriptor.end(), bytes);
    };
    append({0x05, 0x01, 0x09, 0x05, 0xA1, 0x01, 0x85, xbox::gip_input_command});  // Game Pad
    append({0x75, 0x08, 0x95, 0x03, 0x81, 0x03});  // Options, sequence and length
    append({0x15, 0x00, 0x25, 0x01, 0x75, 0x01, 0x95, 0x02, 0x81, 0x03});  // Two reserved bits
    append({0x05, 0x09, 0x09, 0x08, 0x09, 0x07, 0x19, 0x01, 0x29, 0x04, 0x95, 0x06, 0x81, 0x02});  // Menu, View, A, B, X, Y
    append({0x05, 0x01, 0x09, 0x90, 0x09, 0x91, 0x09, 0x93, 0x09, 0x92, 0x95, 0x04, 0x81, 0x02});  // D-pad up, down, left, right
    append({0x05, 0x09, 0x09, 0x05, 0x09, 0x06, 0x09, 0x09, 0x09, 0x0A, 0x81, 0x02});  // Bumpers and stick clicks
    append({0x05, 0x01, 0x09, 0x32, 0x09, 0x35, 0x26, 0xFF, 0x03, 0x75, 0x10, 0x95, 0x02, 0x81, 0x02});  // Triggers
    append({0x09, 0x30, 0x09, 0x31, 0x09, 0x33, 0x09, 0x34});  // X, Y, Rx, Ry
    append({0x16, 0x00, 0x80, 0x26, 0xFF, 0x7F, 0x95, 0x04, 0x81, 0x02});  // Signed 16-bit sticks
    append({0x05, 0x09, 0x19, 0x0D, 0x29, 0x10, 0x15, 0x00, 0x25, 0x01});  // Paddle buttons 13-16
    append({0x75, 0x01, 0x81, 0x02, 0x81, 0x03});  // Four buttons, four padding bits
    append({0x75, 0x08, 0x95, 0x1F, 0x81, 0x03});  // Profile and reserved bytes
    append({0x05, 0x06, 0x09, 0x20, 0x26, 0xFF, 0x00, 0x95, 0x01, 0x81, 0x02});  // Battery strength

    append({0x85, 0x07, 0x95, 0x03, 0x81, 0x03});  // Virtual-key header
    append({0x05, 0x09, 0x09, 0x0B, 0x25, 0x01, 0x75, 0x01, 0x95, 0x01, 0x81, 0x02});  // Guide
    append({0x95, 0x07, 0x81, 0x03, 0x75, 0x08, 0x95, 0x2E, 0x81, 0x03});  // Padding and virtual-key code
    append({0x06, 0x00, 0xFF, 0x09, 0x02, 0x85, 0x0C, 0x26, 0xFF, 0x00});  // Vendor-defined firmware command
    append({0x95, 0x32, 0x81, 0x02, 0x09, 0x03, 0x95, 0x0C, 0x91, 0x02});  // Firmware reply and query
    append({0x85, 0x0E, 0x09, 0x04, 0x91, 0x02});  // Guide color
    append({0x85, 0x09, 0x09, 0x01, 0x91, 0x02, 0xC0});  // GIP rumble
    return descriptor;
  }

}  // namespace lvh::detail::windows
