/**
 * @file src/include/libvirtualhid/types.hpp
 * @brief Core public types for libvirtualhid.
 */
#pragma once

// standard includes
#include <array>
#include <cstddef>
#include <cstdint>
#include <functional>
#include <optional>
#include <string>
#include <vector>

/**
 * @brief Public libvirtualhid API namespace.
 */
namespace lvh {

  /**
   * @brief Stable identifier assigned to a virtual device instance.
   */
  using DeviceId = std::uint64_t;

  /**
   * @brief Error categories returned by libvirtualhid operations.
   */
  enum class ErrorCode {
    ok,  ///< Operation completed successfully.
    invalid_argument,  ///< Caller supplied invalid input.
    backend_unavailable,  ///< Requested backend is not available on this host.
    device_closed,  ///< Device operation was requested after the device closed.
    unsupported_profile,  ///< Backend cannot create the requested device profile.
    license_required,  ///< Operation requires an active machine license.
    license_invalid,  ///< Supplied or stored license is invalid.
    activation_limit_reached,  ///< License has no remaining machine activations.
    network_unavailable,  ///< License provider could not be reached.
    backend_failure,  ///< Backend-specific operation failed.
  };

  /**
   * @brief Result status with an error category and human-readable message.
   */
  class OperationStatus {
  public:
    /**
     * @brief Construct a successful status.
     */
    OperationStatus();

    /**
     * @brief Construct a status with an explicit error code and message.
     *
     * @param code Error category.
     * @param message Human-readable status message.
     */
    OperationStatus(ErrorCode code, std::string message);

    /**
     * @brief Create a successful status.
     *
     * @return Successful status object.
     */
    static OperationStatus success();

    /**
     * @brief Create a failing status.
     *
     * @param code Error category.
     * @param message Human-readable failure message.
     * @return Failing status object.
     */
    static OperationStatus failure(ErrorCode code, std::string message);

    /**
     * @brief Check whether the operation succeeded.
     *
     * @return `true` when the status is successful.
     */
    bool ok() const;

    /**
     * @brief Get the status error category.
     *
     * @return Error category.
     */
    ErrorCode code() const;

    /**
     * @brief Get the human-readable status message.
     *
     * @return Human-readable status message.
     */
    const std::string &message() const;

  private:
    ErrorCode code_;
    std::string message_;
  };

  /**
   * @brief Backend implementation selection.
   */
  enum class BackendKind {
    fake,  ///< In-memory backend for tests and API validation.
    platform_default,  ///< Native backend for the current platform.
  };

  /**
   * @brief Diagnostic message severity.
   */
  enum class LogLevel : std::uint8_t {
    debug,  ///< Detailed diagnostic information.
    info,  ///< Normal runtime lifecycle information.
    warning,  ///< Recoverable problem or fallback.
    error,  ///< Operation failure.
  };

  /**
   * @brief Consumer callback that receives libvirtualhid diagnostic messages.
   *
   * The callback is invoked synchronously from the thread performing the
   * operation. If the callback throws, it is disabled for subsequent messages.
   */
  using LogCallback = std::function<void(LogLevel level, const std::string &message)>;

  /**
   * @brief Runtime creation options.
   */
  struct RuntimeOptions {
    /**
     * @brief Backend implementation requested by the caller.
     */
    BackendKind backend = BackendKind::fake;

    /**
     * @brief Optional callback for diagnostic messages.
     */
    LogCallback log_callback;
  };

  /**
   * @brief Feature set exposed by the selected backend.
   */
  struct BackendCapabilities {
    /**
     * @brief Human-readable backend name.
     */
    std::string backend_name;

    /**
     * @brief Whether the backend can create virtual HID devices.
     */
    bool supports_virtual_hid = false;

    /**
     * @brief Whether the backend can create gamepad devices.
     */
    bool supports_gamepad = false;

    /**
     * @brief Whether the backend can create keyboard devices.
     */
    bool supports_keyboard = false;

    /**
     * @brief Whether the backend can create mouse devices.
     */
    bool supports_mouse = false;

    /**
     * @brief Whether the backend can create touchscreen devices.
     */
    bool supports_touchscreen = false;

    /**
     * @brief Whether the backend can create trackpad devices.
     */
    bool supports_trackpad = false;

    /**
     * @brief Whether the backend can create pen tablet devices.
     */
    bool supports_pen_tablet = false;

    /**
     * @brief Whether the backend can deliver output reports to callers.
     */
    bool supports_output_reports = false;

    /**
     * @brief Whether the backend can fall back to X11 XTest input.
     */
    bool supports_xtest_fallback = false;

    /**
     * @brief Whether the backend requires an installed driver package.
     */
    bool requires_installed_driver = false;
  };

  /**
   * @brief Platform device-node categories reported by virtual devices.
   */
  enum class DeviceNodeKind {
    input_event,  ///< Linux `/dev/input/event*` node or equivalent.
    joystick,  ///< Linux `/dev/input/js*` node or equivalent.
    hidraw,  ///< Linux `/dev/hidraw*` node or equivalent.
    sysfs,  ///< Linux sysfs path or equivalent diagnostic path.
    other,  ///< Other platform-specific device path.
  };

  /**
   * @brief Platform-visible node or path associated with a virtual device.
   */
  struct DeviceNode {
    /**
     * @brief Node category.
     */
    DeviceNodeKind kind = DeviceNodeKind::other;

    /**
     * @brief Platform path for this node.
     */
    std::string path;
  };

  /**
   * @brief Device categories supported by the public profile model.
   */
  enum class DeviceType {
    gamepad,  ///< Game controller device.
    keyboard,  ///< Keyboard device.
    mouse,  ///< Mouse or pointer device.
    touchscreen,  ///< Direct touch display device.
    trackpad,  ///< Indirect touchpad device.
    pen_tablet,  ///< Pen tablet device.
  };

  /**
   * @brief Transport bus identity advertised by a device profile.
   */
  enum class BusType {
    unknown,  ///< Bus is unknown or not meaningful for the backend.
    usb,  ///< USB-style device identity.
    bluetooth,  ///< Bluetooth-style device identity.
  };

  /**
   * @brief Built-in gamepad profile identifiers.
   */
  enum class GamepadProfileKind {
    generic,  ///< Generic HID gamepad profile.
    xbox_360,  ///< Xbox 360-compatible profile.
    xbox_one,  ///< Xbox One-compatible profile.
    xbox_series,  ///< Xbox Series-compatible profile.
    dualsense,  ///< PlayStation DualSense-compatible profile.
    switch_pro,  ///< Nintendo Switch Pro-compatible profile.
    dualshock4,  ///< PlayStation DualShock 4-compatible profile.
    steam_triton,  ///< Valve Steam Controller (2nd generation) profile.
  };

  /**
   * @brief Optional behavior advertised by a gamepad profile.
   */
  struct GamepadProfileCapabilities {
    /**
     * @brief Whether the profile supports rumble output.
     */
    bool supports_rumble = false;

    /**
     * @brief Whether the profile supports independent trigger rumble output.
     */
    bool supports_trigger_rumble = false;

    /**
     * @brief Whether the profile exposes motion sensors.
     */
    bool supports_motion = false;

    /**
     * @brief Whether the profile exposes touchpad input.
     */
    bool supports_touchpad = false;

    /**
     * @brief Whether the profile supports an RGB LED output.
     */
    bool supports_rgb_led = false;

    /**
     * @brief Whether the profile supports battery state.
     */
    bool supports_battery = false;

    /**
     * @brief Whether the profile supports adaptive trigger output.
     */
    bool supports_adaptive_triggers = false;

    /**
     * @brief Whether the profile supports player indicator LED output.
     */
    bool supports_player_leds = false;

    /**
     * @brief Whether the profile supports profile-neutral haptic effects.
     */
    bool supports_haptics = false;

    /**
     * @brief Number of independently addressable touchpads exposed by the profile.
     */
    std::uint8_t supported_touchpad_count = 0;

    /**
     * @brief Number of rear paddle buttons exposed by the profile.
     */
    std::uint8_t supported_rear_paddle_count = 0;
  };

  /**
   * @brief Descriptor and identity data used to create a virtual device.
   */
  struct DeviceProfile {
    /**
     * @brief Device category for this profile.
     */
    DeviceType device_type = DeviceType::gamepad;

    /**
     * @brief Built-in gamepad profile identifier.
     */
    GamepadProfileKind gamepad_kind = GamepadProfileKind::generic;

    /**
     * @brief Transport bus identity advertised by the profile.
     */
    BusType bus_type = BusType::usb;

    /**
     * @brief USB-style vendor identifier.
     */
    std::uint16_t vendor_id = 0;

    /**
     * @brief USB-style product identifier.
     */
    std::uint16_t product_id = 0;

    /**
     * @brief Device version number.
     */
    std::uint16_t version = 0;

    /**
     * @brief Primary input report identifier, or `0` for unnumbered HID reports.
     */
    std::uint8_t report_id = 1;

    /**
     * @brief Expected packed input report size in bytes.
     */
    std::size_t input_report_size = 0;

    /**
     * @brief Expected packed output report size in bytes, or `0` when none is defined.
     */
    std::size_t output_report_size = 0;

    /**
     * @brief Human-readable device name.
     */
    std::string name;

    /**
     * @brief Human-readable device manufacturer.
     */
    std::string manufacturer;

    /**
     * @brief Profile feature flags.
     */
    GamepadProfileCapabilities capabilities;

    /**
     * @brief HID report descriptor bytes.
     */
    std::vector<std::uint8_t> report_descriptor;
  };

  /**
   * @brief Controller family reported by a streaming client.
   */
  enum class ClientControllerType {
    unknown,  ///< Controller family is unknown.
    xbox,  ///< Xbox-style client controller.
    playstation,  ///< PlayStation-style client controller.
    nintendo,  ///< Nintendo-style client controller.
  };

  /**
   * @brief Consumer-provided metadata for a gamepad device.
   */
  struct GamepadMetadata {
    /**
     * @brief Stable index across all connected controllers, or `-1` if unset.
     */
    int global_index = -1;

    /**
     * @brief Stable index within the client session, or `-1` if unset.
     */
    int client_relative_index = -1;

    /**
     * @brief Controller family reported by the client.
     */
    ClientControllerType client_type = ClientControllerType::unknown;

    /**
     * @brief Whether the client reports motion sensor capability.
     */
    bool has_motion_sensors = false;

    /**
     * @brief Whether the client reports touchpad capability.
     */
    bool has_touchpad = false;

    /**
     * @brief Whether the client reports RGB LED capability.
     */
    bool has_rgb_led = false;

    /**
     * @brief Whether the client reports battery state capability.
     */
    bool has_battery = false;

    /**
     * @brief Consumer-defined stable identity string.
     */
    std::string stable_id;
  };

  /**
   * @brief Full gamepad creation request.
   */
  struct CreateGamepadOptions {
    /**
     * @brief Device profile to instantiate.
     */
    DeviceProfile profile;

    /**
     * @brief Consumer metadata associated with the device.
     */
    GamepadMetadata metadata;
  };

  /**
   * @brief Full keyboard creation request.
   */
  struct CreateKeyboardOptions {
    /**
     * @brief Device profile to instantiate.
     */
    DeviceProfile profile;

    /**
     * @brief Requested held-key repeat interval in milliseconds, or `0` to disable backend-generated repeat.
     *
     * The uinput backend ignores this value, including zero, and leaves key
     * repeat to the compositor or X server.
     */
    std::uint32_t auto_repeat_interval_ms = 50;

    /**
     * @brief Consumer-defined stable identity string.
     */
    std::string stable_id;
  };

  /**
   * @brief Viewport in the platform's native screen coordinate space.
   *
   * Mouse desktop and viewport geometry use screen points on macOS and desktop
   * pixels on Windows, Linux, and FreeBSD. Use the same units for offsets and
   * dimensions; source coordinates supplied to Mouse::move_absolute() remain
   * in the caller's source coordinate space and are scaled into this viewport.
   */
  struct PointerViewport {
    /**
     * @brief Horizontal viewport offset in native screen coordinates.
     */
    std::int32_t offset_x = 0;

    /**
     * @brief Vertical viewport offset in native screen coordinates.
     */
    std::int32_t offset_y = 0;

    /**
     * @brief Viewport width in native screen units, or `0` to use the platform default.
     */
    std::int32_t width = 0;

    /**
     * @brief Viewport height in native screen units, or `0` to use the platform default.
     */
    std::int32_t height = 0;

    /**
     * @brief Optional native display name for compositor-managed touch and pen devices.
     *
     * On KDE Wayland this is the connector name, such as `DP-1`. The backend
     * assigns only its own event device to that output and keeps contact
     * coordinates monitor-local. An empty name preserves compositor defaults.
     * Backends without display assignment support ignore this hint.
     */
    std::string output_name {};
  };

  /**
   * @brief Full mouse creation request.
   */
  struct CreateMouseOptions {
    /**
     * @brief Device profile to instantiate.
     */
    DeviceProfile profile;

    /**
     * @brief Consumer-defined stable identity string.
     */
    std::string stable_id;

    /**
     * @brief Native virtual-desktop bounds used to normalize the target viewport.
     *
     * Set this together with `viewport`; leave both dimensions at zero to use
     * the platform-default pointer area. Use screen points on macOS and desktop
     * pixels on Windows, Linux, and FreeBSD.
     */
    PointerViewport desktop;

    /**
     * @brief Native desktop viewport that receives absolute mouse input.
     *
     * Set this together with `desktop`; leave both dimensions at zero to use
     * the platform-default pointer area. On macOS the default follows the current
     * main display bounds on each submission; configured geometry remains fixed
     * for the mouse's lifetime.
     */
    PointerViewport viewport;
  };

  /**
   * @brief Full touchscreen creation request.
   */
  struct CreateTouchscreenOptions {
    /**
     * @brief Device profile to instantiate.
     */
    DeviceProfile profile;

    /**
     * @brief Consumer-defined stable identity string.
     */
    std::string stable_id;
  };

  /**
   * @brief Full trackpad creation request.
   */
  struct CreateTrackpadOptions {
    /**
     * @brief Device profile to instantiate.
     */
    DeviceProfile profile;

    /**
     * @brief Consumer-defined stable identity string.
     */
    std::string stable_id;
  };

  /**
   * @brief Full pen tablet creation request.
   */
  struct CreatePenTabletOptions {
    /**
     * @brief Device profile to instantiate.
     */
    DeviceProfile profile;

    /**
     * @brief Consumer-defined stable identity string.
     */
    std::string stable_id;
  };

  /**
   * @brief Logical gamepad buttons accepted by the common gamepad state model.
   */
  enum class GamepadButton : std::uint8_t {
    a = 0,  ///< South face button.
    b,  ///< East face button.
    x,  ///< West face button.
    y,  ///< North face button.
    back,  ///< Back, select, or share button.
    start,  ///< Start or options button.
    guide,  ///< System guide button.
    left_stick,  ///< Left stick press.
    right_stick,  ///< Right stick press.
    left_shoulder,  ///< Left shoulder button.
    right_shoulder,  ///< Right shoulder button.
    dpad_up,  ///< Directional pad up.
    dpad_down,  ///< Directional pad down.
    dpad_left,  ///< Directional pad left.
    dpad_right,  ///< Directional pad right.
    misc1,  ///< Profile-specific miscellaneous button.
    touchpad,  ///< Touchpad click button.
    paddle1,  ///< First rear paddle button.
    paddle2,  ///< Second rear paddle button.
    paddle3,  ///< Third rear paddle button.
    paddle4,  ///< Fourth rear paddle button.
    left_touchpad,  ///< Left touchpad click button.
    right_touchpad,  ///< Right touchpad click button.
    left_trigger_click,  ///< Left trigger digital click.
    right_trigger_click,  ///< Right trigger digital click.
    left_stick_touch,  ///< Left stick capacitive touch state.
    right_stick_touch,  ///< Right stick capacitive touch state.
    left_grip_touch,  ///< Left grip capacitive touch state.
    right_grip_touch,  ///< Right grip capacitive touch state.
  };

  /**
   * @brief Compact set of pressed gamepad buttons.
   */
  class ButtonSet {
  public:
    /**
     * @brief Set or clear a button.
     *
     * @param button Button to update.
     * @param pressed Whether the button is pressed.
     */
    void set(GamepadButton button, bool pressed = true);

    /**
     * @brief Clear a button.
     *
     * @param button Button to clear.
     */
    void reset(GamepadButton button);

    /**
     * @brief Clear all buttons.
     */
    void clear();

    /**
     * @brief Check whether a button is pressed.
     *
     * @param button Button to test.
     * @return `true` when the button is pressed.
     */
    bool test(GamepadButton button) const;

    /**
     * @brief Get the raw bitset value.
     *
     * @return Raw button bits.
     */
    std::uint32_t raw_bits() const;

  private:
    std::uint32_t bits_ = 0;
  };

  /**
   * @brief Normalized two-axis stick state.
   */
  struct Stick {
    /**
     * @brief Horizontal axis in the inclusive range `[-1.0, 1.0]`.
     */
    float x = 0.0F;

    /**
     * @brief Vertical axis in the inclusive range `[-1.0, 1.0]`.
     */
    float y = 0.0F;
  };

  /**
   * @brief Normalized three-axis sensor state.
   */
  struct Vector3 {
    /**
     * @brief X-axis value.
     */
    float x = 0.0F;

    /**
     * @brief Y-axis value.
     */
    float y = 0.0F;

    /**
     * @brief Z-axis value.
     */
    float z = 0.0F;
  };

  /**
   * @brief Common gamepad battery states.
   */
  enum class GamepadBatteryState : std::uint8_t {
    unknown,  ///< Battery state is unknown.
    discharging,  ///< Battery is discharging.
    charging,  ///< Battery is charging.
    full,  ///< Battery is fully charged.
    voltage_or_temperature_error,  ///< Battery reports voltage or temperature outside the supported range.
    temperature_error,  ///< Battery reports a temperature error.
    charging_error,  ///< Battery reports a charging error.
  };

  /**
   * @brief Gamepad battery charge metadata.
   */
  struct GamepadBattery {
    /**
     * @brief Current battery state.
     */
    GamepadBatteryState state = GamepadBatteryState::unknown;

    /**
     * @brief Battery percentage in the inclusive range `[0, 100]`.
     */
    std::uint8_t percentage = 100;
  };

  /**
   * @brief Touchpad contact carried by a gamepad report.
   */
  struct GamepadTouchContact {
    /**
     * @brief Consumer-stable contact identifier.
     */
    std::uint8_t id = 0;

    /**
     * @brief Whether this contact is active.
     */
    bool active = false;

    /**
     * @brief Normalized X coordinate in the inclusive range `[0.0, 1.0]`.
     */
    float x = 0.0F;

    /**
     * @brief Normalized Y coordinate in the inclusive range `[0.0, 1.0]`.
     */
    float y = 0.0F;

    /**
     * @brief Normalized contact pressure in the inclusive range `[0.0, 1.0]`.
     */
    float pressure = 0.0F;
  };

  /**
   * @brief Common gamepad input state accepted by libvirtualhid.
   */
  struct GamepadState {
    /**
     * @brief Pressed button set.
     */
    ButtonSet buttons;

    /**
     * @brief Left stick state.
     */
    Stick left_stick;

    /**
     * @brief Right stick state.
     */
    Stick right_stick;

    /**
     * @brief Left trigger value in the inclusive range `[0.0, 1.0]`.
     */
    float left_trigger = 0.0F;

    /**
     * @brief Right trigger value in the inclusive range `[0.0, 1.0]`.
     */
    float right_trigger = 0.0F;

    /**
     * @brief Accelerometer data in meters per second squared, when available.
     */
    std::optional<Vector3> acceleration;

    /**
     * @brief Gyroscope data in degrees per second, when available.
     */
    std::optional<Vector3> gyroscope;

    /**
     * @brief Battery metadata, when available.
     */
    std::optional<GamepadBattery> battery;

    /**
     * @brief Gamepad touchpad contacts.
     */
    std::array<GamepadTouchContact, 2> touchpad_contacts {};
  };

  /**
   * @brief Keyboard key code accepted by the keyboard event model.
   *
   * Values in the low byte (0x00-0xFF) are interpreted as Windows virtual-key
   * codes so streaming hosts can pass common client key codes without exposing
   * platform backends. Values at or above 0x0100 are semantic keycodes defined
   * in @ref keyboard_key_codes that have no Windows virtual-key equivalent.
   * Backends translate the value to their native key representation.
   */
  using KeyboardKeyCode = std::uint16_t;

  /**
   * @brief Semantic keyboard keycodes that have no Windows virtual-key equivalent.
   *
   * Windows virtual-key codes occupy the low byte (0x00-0xFF), so these reserved
   * values start at 0x0100. The Linux uinput and XTest backends map these
   * editing actions to native keys (for example `KEY_COPY` and `XF86Copy`).
   * Windows and macOS do not currently implement these semantic keycodes.
   */
  namespace keyboard_key_codes {
    inline constexpr KeyboardKeyCode undo = 0x0100;  ///< Undo editing action.
    inline constexpr KeyboardKeyCode cut = 0x0101;  ///< Cut editing action.
    inline constexpr KeyboardKeyCode copy = 0x0102;  ///< Copy editing action.
    inline constexpr KeyboardKeyCode paste = 0x0103;  ///< Paste editing action.
  }  // namespace keyboard_key_codes

  /**
   * @brief Keyboard key transition.
   */
  struct KeyboardEvent {
    /**
     * @brief Portable key code.
     */
    KeyboardKeyCode key_code = 0;

    /**
     * @brief Whether the key is pressed.
     */
    bool pressed = false;

    /**
     * @brief Optional platform scan code to submit instead of translating `key_code`.
     */
    std::uint16_t scan_code = 0;

    /**
     * @brief Whether `key_code` is normalized to the Windows US English keyboard layout.
     */
    bool uses_normalized_key_code = false;

    /**
     * @brief Whether the backend should prefer a native scan-code translation when `scan_code` is not provided.
     */
    bool prefer_native_scan_code = false;

    /**
     * @brief Whether this is an extended key, such as keypad Enter.
     *
     * A false value leaves backend key classification unchanged for clients
     * that do not report extended keys.
     */
    bool extended = false;
  };

  /**
   * @brief UTF-8 text input request.
   */
  struct KeyboardTextEvent {
    /**
     * @brief UTF-8 text to type.
     */
    std::string text;
  };

  /**
   * @brief Pointer state transition requested for contact-capable devices.
   */
  enum class PointerTransition : std::uint8_t {
    update,  ///< Pointer is in range, with contact state described by the event.
    release,  ///< Pointer contact ended normally.
    cancel,  ///< Pointer contact was canceled.
    leave,  ///< Pointer left range without an in-contact release.
  };

  /**
   * @brief Mouse buttons accepted by the mouse event model.
   */
  enum class MouseButton : std::uint8_t {
    left = 0,  ///< Primary mouse button.
    middle,  ///< Middle mouse button.
    right,  ///< Secondary mouse button.
    side,  ///< First auxiliary mouse button.
    extra,  ///< Second auxiliary mouse button.
  };

  /**
   * @brief Mouse event categories accepted by the mouse event model.
   */
  enum class MouseEventKind {
    relative_motion,  ///< Relative pointer movement.
    absolute_motion,  ///< Absolute pointer movement inside a target area.
    button,  ///< Mouse button transition.
    vertical_scroll,  ///< High-resolution vertical scroll event.
    horizontal_scroll,  ///< High-resolution horizontal scroll event.
  };

  /**
   * @brief Mouse input event.
   */
  struct MouseEvent {
    /**
     * @brief Event category.
     */
    MouseEventKind kind = MouseEventKind::relative_motion;

    /**
     * @brief Relative delta or absolute X coordinate in the supplied coordinate space.
     */
    std::int32_t x = 0;

    /**
     * @brief Relative delta or absolute Y coordinate in the supplied coordinate space.
     */
    std::int32_t y = 0;

    /**
     * @brief Absolute X coordinate with fractional precision, used when `has_fractional_absolute_coordinates` is true.
     */
    float absolute_x = 0.0F;

    /**
     * @brief Absolute Y coordinate with fractional precision, used when `has_fractional_absolute_coordinates` is true.
     */
    float absolute_y = 0.0F;

    /**
     * @brief Whether absolute motion should use `absolute_x` and `absolute_y` instead of integer `x` and `y`.
     */
    bool has_fractional_absolute_coordinates = false;

    /**
     * @brief Width of the absolute coordinate space.
     */
    std::int32_t width = 0;

    /**
     * @brief Height of the absolute coordinate space.
     */
    std::int32_t height = 0;

    /**
     * @brief Button used by `MouseEventKind::button`.
     */
    MouseButton button = MouseButton::left;

    /**
     * @brief Whether the button is pressed.
     */
    bool pressed = false;

    /**
     * @brief High-resolution scroll distance.
     */
    std::int32_t high_resolution_scroll = 0;
  };

  /**
   * @brief Touch contact event for touchscreen and trackpad devices.
   */
  struct TouchContact {
    /**
     * @brief Consumer-stable contact identifier.
     */
    std::int32_t id = 0;

    /**
     * @brief Normalized X coordinate in the inclusive range `[0.0, 1.0]`.
     */
    float x = 0.0F;

    /**
     * @brief Normalized Y coordinate in the inclusive range `[0.0, 1.0]`.
     */
    float y = 0.0F;

    /**
     * @brief Normalized pressure in the inclusive range `[0.0, 1.0]`.
     */
    float pressure = 0.0F;

    /**
     * @brief Contact orientation in degrees, typically in the inclusive range `[-90, 90]`.
     */
    std::int32_t orientation = 0;

    /**
     * @brief Whether the contact is touching the surface.
     */
    bool touching = true;

    /**
     * @brief Pixel viewport that receives the contact.
     */
    PointerViewport viewport;

    /**
     * @brief Contact major-axis size in viewport pixels, or `0.0` when unknown.
     */
    float contact_major_axis = 0.0F;

    /**
     * @brief Contact minor-axis size in viewport pixels, or `0.0` when unknown.
     */
    float contact_minor_axis = 0.0F;
  };

  /**
   * @brief Pen tablet tool categories.
   */
  enum class PenToolType : std::uint8_t {
    pen,  ///< Pen tool.
    eraser,  ///< Eraser tool.
    brush,  ///< Brush tool.
    pencil,  ///< Pencil tool.
    airbrush,  ///< Airbrush tool.
    touch,  ///< Direct touch tool.
    unchanged,  ///< Keep the previously selected tool.
  };

  /**
   * @brief Pen tablet buttons.
   */
  enum class PenButton : std::uint8_t {
    primary,  ///< Primary stylus button.
    secondary,  ///< Secondary stylus button.
    tertiary,  ///< Tertiary stylus button.
  };

  /**
   * @brief Pen tablet tool position and analog state.
   */
  struct PenToolState {
    /**
     * @brief Tool category.
     */
    PenToolType tool = PenToolType::pen;

    /**
     * @brief Normalized X coordinate in the inclusive range `[0.0, 1.0]`.
     */
    float x = 0.0F;

    /**
     * @brief Normalized Y coordinate in the inclusive range `[0.0, 1.0]`.
     */
    float y = 0.0F;

    /**
     * @brief Normalized pressure in the inclusive range `[0.0, 1.0]`, or negative to leave pressure unchanged.
     */
    float pressure = -1.0F;

    /**
     * @brief Normalized distance in the inclusive range `[0.0, 1.0]`, or negative to leave distance unchanged.
     */
    float distance = -1.0F;

    /**
     * @brief X-axis tilt in degrees.
     */
    float tilt_x = 0.0F;

    /**
     * @brief Y-axis tilt in degrees.
     */
    float tilt_y = 0.0F;

    /**
     * @brief Pointer transition represented by this tool state.
     */
    PointerTransition transition = PointerTransition::update;

    /**
     * @brief Pixel viewport that receives the pen tool.
     */
    PointerViewport viewport;
  };

  /**
   * @brief Output report categories delivered by a gamepad backend.
   */
  enum class GamepadOutputKind {
    rumble,  ///< Rumble motor output.
    rgb_led,  ///< RGB LED color output.
    adaptive_triggers,  ///< Adaptive trigger output.
    raw_report,  ///< Raw output report bytes.
    trigger_rumble,  ///< Independent trigger rumble output.
    player_leds,  ///< Player indicator LED output.
    haptics,  ///< Addressable haptic effect output.
  };

  /**
   * @brief Addressable gamepad haptic actuator selection.
   */
  enum class GamepadHapticTarget : std::uint8_t {
    none = 0,  ///< No actuator selected.
    left = 1,  ///< Left actuator or touchpad.
    right = 2,  ///< Right actuator or touchpad.
    both = 3,  ///< Both actuators or touchpads.
  };

  /**
   * @brief Profile-neutral haptic effect category.
   */
  enum class GamepadHapticEffectKind : std::uint8_t {
    off,  ///< Stop the selected haptic actuator.
    tick,  ///< Short tick effect.
    click,  ///< Click effect.
    tone,  ///< Constant-frequency tone.
    rumble,  ///< Haptic rumble effect.
    noise,  ///< Noise effect.
    script,  ///< Controller-defined scripted effect.
    logarithmic_sweep,  ///< Logarithmic frequency sweep.
    pulse,  ///< Repeated on/off pulse.
  };

  /**
   * @brief Addressable haptic effect parameters.
   */
  struct GamepadHapticEffect {
    GamepadHapticTarget target = GamepadHapticTarget::none;  ///< Target actuator selection.
    GamepadHapticEffectKind kind = GamepadHapticEffectKind::off;  ///< Effect category.
    std::int8_t gain_db = 0;  ///< Signed gain in decibels.
    std::uint16_t intensity = 0;  ///< Profile-defined intensity value.
    std::uint16_t frequency_hz = 0;  ///< Primary tone frequency in hertz.
    std::int32_t duration_us = 0;  ///< Effect duration in microseconds; negative means indefinite.
    std::uint32_t interval_us = 0;  ///< Off interval between pulses in microseconds.
    std::uint16_t repeat_count = 0;  ///< Pulse repeat count.
    std::uint16_t lfo_frequency_hz = 0;  ///< Low-frequency oscillator frequency in hertz.
    std::uint8_t lfo_depth_percent = 0;  ///< Low-frequency oscillator depth in percent.
    std::uint16_t start_frequency_hz = 0;  ///< Sweep start frequency in hertz.
    std::uint16_t end_frequency_hz = 0;  ///< Sweep end frequency in hertz.
    std::uint8_t script_id = 0;  ///< Controller-defined scripted effect identifier.
  };

  /**
   * @brief Normalized gamepad output event delivered to the consumer.
   */
  struct GamepadOutput {
    /**
     * @brief Output event category.
     */
    GamepadOutputKind kind = GamepadOutputKind::raw_report;

    /**
     * @brief Low-frequency rumble motor strength.
     */
    std::uint16_t low_frequency_rumble = 0;

    /**
     * @brief High-frequency rumble motor strength.
     */
    std::uint16_t high_frequency_rumble = 0;

    /**
     * @brief Left trigger rumble motor strength.
     */
    std::uint16_t left_trigger_rumble = 0;

    /**
     * @brief Right trigger rumble motor strength.
     */
    std::uint16_t right_trigger_rumble = 0;

    /**
     * @brief Red LED channel value.
     */
    std::uint8_t red = 0;

    /**
     * @brief Green LED channel value.
     */
    std::uint8_t green = 0;

    /**
     * @brief Blue LED channel value.
     */
    std::uint8_t blue = 0;

    /**
     * @brief Adaptive trigger event flags from a profile-specific output report.
     */
    std::uint8_t adaptive_trigger_flags = 0;

    /**
     * @brief Profile-specific left trigger effect type.
     */
    std::uint8_t left_trigger_effect_type = 0;

    /**
     * @brief Profile-specific right trigger effect type.
     */
    std::uint8_t right_trigger_effect_type = 0;

    /**
     * @brief Profile-specific left trigger effect payload.
     */
    std::array<std::uint8_t, 10> left_trigger_effect {};

    /**
     * @brief Profile-specific right trigger effect payload.
     */
    std::array<std::uint8_t, 10> right_trigger_effect {};

    /**
     * @brief Raw output report payload.
     */
    std::vector<std::uint8_t> raw_report;

    /**
     * @brief Solid player indicator LED states, ordered from player one through four.
     */
    std::array<bool, 4> player_leds {};

    /**
     * @brief Flashing player indicator LED states, ordered from player one through four.
     */
    std::array<bool, 4> flashing_player_leds {};

    /**
     * @brief Parsed addressable haptic effect, when supplied by the profile.
     */
    std::optional<GamepadHapticEffect> haptic_effect;
  };

  /**
   * @brief Callback invoked when a gamepad receives output from the backend.
   */
  using OutputCallback = std::function<void(const GamepadOutput &)>;

}  // namespace lvh
