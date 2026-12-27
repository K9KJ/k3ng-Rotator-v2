/* ClearPath SDSK variant: step rate and ramp settings.

   Everything not overridden here, including encoder scale, comes from rotator_settings.h.
*/
#ifndef ROTATOR_SETTINGS_CLEARPATH_H
#define ROTATOR_SETTINGS_CLEARPATH_H

#include "rotator_settings.h"

// Full-speed step rate in Hz. Antenna deg/s = Hz / 800 counts per rev * 360 / 40:1 gearing,
// so 200 Hz = 2.25 deg/s. Deliberately slow for first tests.
#undef AZ_VARIABLE_FREQ_OUTPUT_HIGH
#undef EL_VARIABLE_FREQ_OUTPUT_HIGH
#define AZ_VARIABLE_FREQ_OUTPUT_HIGH 200
#define EL_VARIABLE_FREQ_OUTPUT_HIGH 200

// Ramp up at the start of a move and down near the target.
#undef AZ_SLOWSTART_DEFAULT
#undef AZ_SLOWDOWN_DEFAULT
#undef EL_SLOWSTART_DEFAULT
#undef EL_SLOWDOWN_DEFAULT
#define AZ_SLOWSTART_DEFAULT 1
#define AZ_SLOWDOWN_DEFAULT 1
#define EL_SLOWSTART_DEFAULT 1
#define EL_SLOWDOWN_DEFAULT 1

// A full 450 degree move takes about 200 s at 2.25 deg/s; the original limit is 120 s.
#undef OPERATION_TIMEOUT
#define OPERATION_TIMEOUT 300000

#endif
