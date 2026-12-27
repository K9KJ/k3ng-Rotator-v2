/* ClearPath SDSK variant: step/direction pins. Wiring is in docs/CLEARPATH.md.

   Everything not overridden here comes from rotator_pins.h. D6-D9, which drive the
   onboard DRV8871 motor outputs in the original build, are not used.

   To reverse an axis, move its direction pin number to the opposite define and set
   the first one to 0 (for example rotate_cw 0, rotate_ccw 24).
*/
#ifndef ROTATOR_PINS_CLEARPATH_H
#define ROTATOR_PINS_CLEARPATH_H

#include "rotator_pins.h"

#undef rotate_cw
#undef rotate_ccw
#undef az_stepper_motor_pulse
#define az_stepper_motor_pulse 22   // Input B+ (step)
#define rotate_cw 24                // Input A+ (direction): high = CW, low = CCW
#define rotate_ccw 0

#ifdef FEATURE_ELEVATION_CONTROL
  #undef rotate_up
  #undef rotate_down
  #undef el_stepper_motor_pulse
  #define el_stepper_motor_pulse 26 // Input B+ (step)
  #define rotate_up 28              // Input A+ (direction): high = up, low = down
  #define rotate_down 0
#endif

#endif
