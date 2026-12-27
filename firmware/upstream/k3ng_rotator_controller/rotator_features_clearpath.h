/* ClearPath SDSK variant: the station's normal features plus step/direction output.

   Everything not overridden here comes from rotator_features.h.
*/
#ifndef ROTATOR_FEATURES_CLEARPATH_H
#define ROTATOR_FEATURES_CLEARPATH_H

#include "rotator_features.h"

#define FEATURE_STEPPER_MOTOR

// 10 kHz step timer interrupt instead of 40 kHz, leaving more time for the encoders.
#undef OPTION_STEPPER_MOTOR_MAX_20_KHZ
#define OPTION_STEPPER_MOTOR_MAX_5_KHZ

#endif
