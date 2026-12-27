# ClearPath motor variant

A separate firmware build for Teknic ClearPath CPM-SDSK-2310S-RLN motors on azimuth and elevation, replacing the XYT motors. The Taiss encoders stay and still provide position. The original build is unchanged and remains the default.

**Status:** compiles; not yet tested on hardware.

## Build and upload

| Firmware | Build | Upload |
|---|---|---|
| Original (XYT motors) | `pio run -d firmware` | `pio run -d firmware -e mega2560 -t upload` |
| ClearPath | `pio run -d firmware -e clearpath` | `pio run -d firmware -e clearpath -t upload` |

Match the firmware to the connected motors.

## Control cable, one per motor

8-pin Molex Mini-Fit Jr. Verify the pinout and input functions in the [ClearPath MC/SD manual](https://www.teknic.com/files/downloads/clearpath_user_manual.pdf) before crimping.

| ClearPath pin | Signal | Azimuth | Elevation |
|---|---|---|---|
| 1 | HLFB+ | open | open |
| 2 | Input B+ (step) | D22 | D26 |
| 3 | Input A+ (direction) | D24 | D28 |
| 4 | Enable+ | +5V (J2-06) through a switch | +5V (J2-06) through a switch |
| 5 | HLFB- | open | open |
| 6 | Input B- | GND | GND |
| 7 | Input A- | GND | GND |
| 8 | Enable- | GND | GND |

- D22, D24, D26 and D28 have no screw terminals. Solder to the unused Mega pads on the PCB.
- Run pins 6, 7 and 8 as separate wires and join them only at controller ground.
- Leave J2-10 through J2-13 empty. They are 12 V motor outputs. J2-11 is AzM2, although the board image labels it ElvM2.
- The Enable switch is not a safety-rated emergency stop.

## Motor power

Use a separate 24-75 VDC supply, not the board's 12 V. The 4-pin connector is expected to be pin 3 = V+ and pin 2 = GND. That came from the ClearPath-SC manual, so verify it for the SDSK. Reversed polarity destroys the motor.

## Settings

The three `rotator_*_clearpath.h` files load the original configuration and override only these values:

| Setting | Original | ClearPath |
|---|---|---|
| Azimuth outputs | D6 / D7 | step D22, direction D24 |
| Elevation outputs | D8 / D9 | step D26, direction D28 |
| Full-speed step rate | n/a | 200 Hz |
| Slow start / slow down | off | on |
| Rotation timeout | 120 s | 300 s |

Antenna speed in deg/s = step rate / 800 x 360 / 40. At 200 Hz that is 2.25 deg/s. It assumes 800 steps per motor revolution and a motor driving the 40:1 gearbox directly.

## First power-up

1. In Teknic's ClearPath MSP software, select step and direction with 800 steps per revolution, and set a low torque limit.
2. Test one motor, uncoupled from the gearbox. Check both directions and that it stops.
3. If an axis runs backward, swap its direction pin as described in `rotator_pins_clearpath.h`.
4. Couple the gearbox without the antenna. Confirm the encoder reading moves the same way as the command.
5. Verify travel limits before fitting the antenna. Manual elevation limits are still disabled, and a failed encoder will not stop the motor until the 300 s timeout.
