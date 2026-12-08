/*
 * File:   MotorControl.h
 * Author: Sudhish Poojary
 *
 * Created on November 8, 2024
 *
 * Differential-drive mixing for the fuel transporter: turns the right
 * joystick's direction and deflection into a PWM duty cycle and an H-bridge
 * direction for the right (CCP2) and left (CCP3) drive motors.
 */

#ifndef MOTORCONTROL_H
#define MOTORCONTROL_H

#ifdef __cplusplus
extern "C" {
#endif

/* Sets the H-bridge direction pins as outputs. Call once at start-up. */
void InitMotorControl(void);

/* Reads the joystick and updates both drive motors. Call continuously. */
void MotorControl(void);

#ifdef __cplusplus
}
#endif

#endif /* MOTORCONTROL_H */
