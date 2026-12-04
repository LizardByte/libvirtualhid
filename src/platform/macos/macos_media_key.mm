/**
 * @file src/platform/macos/macos_media_key.mm
 * @brief macOS media and volume key event creation.
 */

// local includes
#include "platform/macos/macos_media_key.hpp"

// platform includes
#import <AppKit/AppKit.h>

namespace lvh::detail::macos_media_key {

  CGEventRef create_event(int key_type, bool pressed) {
    @autoreleasepool {
      constexpr short aux_control_buttons_subtype = 8;  // NX_SUBTYPE_AUX_CONTROL_BUTTONS
      const NSInteger key_state = pressed ? 0xA : 0xB;

      NSEvent *event = [NSEvent otherEventWithType:NSEventTypeSystemDefined
                                          location:NSZeroPoint
                                     modifierFlags:static_cast<NSEventModifierFlags>(key_state << 8)
                                         timestamp:0
                                      windowNumber:0
                                           context:nil
                                           subtype:aux_control_buttons_subtype
                                             data1:static_cast<NSInteger>(event_data(key_type, pressed))
                                             data2:-1];
      const CGEventRef cg_event = event ? event.CGEvent : nullptr;
      if (!cg_event) {
        return nullptr;
      }

      CFRetain(cg_event);
      return cg_event;
    }
  }

}  // namespace lvh::detail::macos_media_key
