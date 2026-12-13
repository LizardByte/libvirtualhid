/**
 * @file src/include/libvirtualhid/profiles.hpp
 * @brief Built-in virtual device profile declarations.
 */
#pragma once

// standard includes
#include <optional>
#include <vector>

// local includes
#include <libvirtualhid/types.hpp>

namespace lvh::profiles {

  /**
   * @brief Create the generic HID gamepad profile.
   *
   * @return Generic gamepad device profile.
   */
  DeviceProfile generic_gamepad();

  /**
   * @brief Create the Xbox 360-compatible gamepad profile.
   *
   * @return Xbox 360-compatible device profile.
   */
  DeviceProfile xbox_360();

  /**
   * @brief Create the Xbox One-compatible gamepad profile.
   *
   * @return Xbox One-compatible device profile.
   */
  DeviceProfile xbox_one();

  /**
   * @brief Create the Xbox Series-compatible gamepad profile.
   *
   * @return Xbox Series-compatible device profile.
   */
  DeviceProfile xbox_series();

  /**
   * @brief Create an Xbox Elite Wireless Controller Series 2 profile.
   *
   * The four independent rear buttons use SDL order. `paddle1` and `paddle2`
   * are the upper right and left paddles, and `paddle3` and `paddle4` are
   * the lower right and left paddles. The profile has no Share button.
   * On Windows the wired HID transport supports Guide color feedback and
   * independent paddles in SDL3. Use the Xbox 360 profile for XInput games.
   *
   * @return Elite Series 2 profile with main and trigger rumble and battery reporting.
   */
  DeviceProfile xbox_elite_series_2();

  /**
   * @brief Create the PlayStation DualShock 4-compatible gamepad profile.
   *
   * The default uses Bluetooth framing because Linux native-controller
   * consumers discover virtual DualShock 4 devices more reliably through that
   * transport. Backends may select a different effective transport when their
   * native virtual HID stack cannot expose Bluetooth identity; query
   * `Gamepad::profile()` after creation. Use `dualshock4_usb()` when USB
   * framing is explicitly required.
   *
   * @return Bluetooth DualShock 4-compatible device profile.
   */
  DeviceProfile dualshock4();

  /**
   * @brief Create the USB PlayStation DualShock 4-compatible gamepad profile.
   *
   * @return USB DualShock 4-compatible device profile.
   */
  DeviceProfile dualshock4_usb();

  /**
   * @brief Create the Bluetooth PlayStation DualShock 4-compatible gamepad profile.
   *
   * @return Bluetooth DualShock 4-compatible device profile.
   */
  DeviceProfile dualshock4_bluetooth();

  /**
   * @brief Create the PlayStation DualSense-compatible gamepad profile.
   *
   * The default uses Bluetooth framing because Linux native-controller
   * consumers discover virtual DualSense devices more reliably through that
   * transport. Backends may select a different effective transport when their
   * native virtual HID stack cannot expose Bluetooth identity; query
   * `Gamepad::profile()` after creation. Use `dualsense_usb()` when USB framing
   * is explicitly required.
   *
   * @return Bluetooth DualSense-compatible device profile.
   */
  DeviceProfile dualsense();

  /**
   * @brief Create the USB PlayStation DualSense-compatible gamepad profile.
   *
   * @return USB DualSense-compatible device profile.
   */
  DeviceProfile dualsense_usb();

  /**
   * @brief Create the Bluetooth PlayStation DualSense-compatible gamepad profile.
   *
   * @return Bluetooth DualSense-compatible device profile.
   */
  DeviceProfile dualsense_bluetooth();

  /**
   * @brief Create the Nintendo Switch Pro-compatible gamepad profile.
   *
   * @return Switch Pro-compatible device profile.
   */
  DeviceProfile switch_pro();

  /**
   * @brief Create the generic keyboard profile.
   *
   * @return Generic keyboard device profile.
   */
  DeviceProfile keyboard();

  /**
   * @brief Create the generic mouse profile.
   *
   * @return Generic mouse device profile.
   */
  DeviceProfile mouse();

  /**
   * @brief Create the generic touchscreen profile.
   *
   * @return Generic touchscreen device profile.
   */
  DeviceProfile touchscreen();

  /**
   * @brief Create the generic trackpad profile.
   *
   * @return Generic trackpad device profile.
   */
  DeviceProfile trackpad();

  /**
   * @brief Create the generic pen tablet profile.
   *
   * @return Generic pen tablet device profile.
   */
  DeviceProfile pen_tablet();

  /**
   * @brief Look up a built-in gamepad profile by kind.
   *
   * @param kind Built-in gamepad profile kind.
   * @return Matching profile, or `std::nullopt` when the kind is unknown.
   */
  std::optional<DeviceProfile> gamepad_profile(GamepadProfileKind kind);

  /**
   * @brief Get the default built-in gamepad profile set.
   *
   * Transport-specific variants, such as explicit Bluetooth PlayStation profiles,
   * are available through their named profile constructors.
   *
   * @return Default built-in gamepad profiles.
   */
  std::vector<DeviceProfile> built_in_gamepad_profiles();

}  // namespace lvh::profiles
