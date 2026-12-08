/*
 * File:   MotorMath.h
 * Author: Sudhish Poojary
 *
 * Created on November 4, 2024
 *
 * Converts the right joystick of the FlySky transmitter (iBUS channels 1 and 2)
 * into polar form, which MotorControl uses to mix the two drive motors.
 */

#ifndef MOTORMATH_H
#define MOTORMATH_H

#ifdef __cplusplus
extern "C" {
#endif

/* Joystick deflection, normalized to [0, 1]. */
float magnitude(void);

/* Joystick direction in radians, [0, 2*pi), measured counter-clockwise from +X. */
float angle(void);

#ifdef __cplusplus
}
#endif

#endif /* MOTORMATH_H */
