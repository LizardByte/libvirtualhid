/**
 * @file src/platform/macos/macos_media_key.hpp
 * @brief macOS media and volume key event creation.
 */
#pragma once

// standard includes
#include <cstdint>

// platform includes
#include <ApplicationServices/ApplicationServices.h>

namespace lvh::detail::macos_media_key {

  /**
   * @brief Pack the data1 field of an auxiliary-control event.
   *
   * @param key_type NX_KEYTYPE_* value.
   * @param pressed Whether the key is pressed or released.
   * @return Key type in the upper 16 bits and the key state (0xA down, 0xB up) in bits 8-15.
   */
  constexpr std::int64_t event_data(int key_type, bool pressed) {
    const std::int64_t key_state = pressed ? 0xA : 0xB;
    return (static_cast<std::int64_t>(key_type) << 16) | (key_state << 8);
  }

  /**
   * @brief Create an NX_SYSDEFINED auxiliary-control event for a media key.
   *
   * A physical media or volume key arrives as a system-defined event, not as a key
   * code event, and this builds the same event.
   *
   * @param key_type NX_KEYTYPE_* value.
   * @param pressed Whether the key is pressed or released.
   * @return Retained CoreGraphics event, or null when the event could not be created.
   */
  CGEventRef create_event(int key_type, bool pressed);

}  // namespace lvh::detail::macos_media_key
