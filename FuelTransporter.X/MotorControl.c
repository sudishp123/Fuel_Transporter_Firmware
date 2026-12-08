/*
 * File:   MotorControl.c
 * Author: Sudhish Poojary
 *
 * Created on November 8, 2024
 *
 * The joystick circle is split into four quadrants. In each quadrant one motor
 * (the "outer" motor) always runs at full joystick deflection in a fixed
 * direction, while the other (the "inner" motor) is scaled by |cos(2*phi)|,
 * where phi is the angle into the quadrant. The inner motor drops to its
 * minimum speed at the quadrant's midpoint and reverses there, which blends
 * from driving straight to spinning in place as the stick sweeps around.
 */

#include <math.h>
#include <stdbool.h>

#include "ConfigDevice.h"
#include "CCP2.h"
#include "CCP3.h"
#include "MotorMath.h"
#include "MotorControl.h"

/* Stick deflection below which both motors are stopped. */
#define DEADBAND 0.1

/* Duty cycle (%) = POWER_OFFSET + POWER_SCALE * factor, so a moving motor
 * always runs between 50 % and 100 %. */
#define POWER_OFFSET 50.0f
#define POWER_SCALE  50.0f

typedef struct
{
    double start;              /* Quadrant start angle (rad)                 */
    double split;              /* Angle where the inner motor reverses (rad) */
    bool   innerIsRight;       /* Which motor is scaled by |cos(2*phi)|      */
    bool   innerForwardFirst;  /* Inner motor direction before the split     */
    bool   outerForward;       /* Outer motor direction for the whole quadrant */
} Quadrant;

static const Quadrant QUADRANTS[4] =
{
    /*   0-90 deg  */ { 0.0,          M_PI / 4,     true,  false, true  },
    /*  90-180 deg */ { M_PI / 2,     3 * M_PI / 4, false, true,  true  },
    /* 180-270 deg */ { M_PI,         5 * M_PI / 4, true,  true,  false },
    /* 270-360 deg */ { 3 * M_PI / 2, 7 * M_PI / 4, false, false, false },
};

/* Right motor: CCP2 PWM, H-bridge direction on RC2/RC3. */
static void SetRightMotor(float power, bool forward)
{
    SetCCP2PWMDutyCycle(power);
    _LATC2 = forward;
    _LATC3 = !forward;
}

/* Left motor: CCP3 PWM, H-bridge direction on RC12/RC13. */
static void SetLeftMotor(float power, bool forward)
{
    SetCCP3PWMDutyCycle(power);
    _LATC12 = forward;
    _LATC13 = !forward;
}

void InitMotorControl(void)
{
    /* H-bridge direction pins: RC2/RC3 (right), RC12/RC13 (left) */
    _TRISC2  = 0;
    _TRISC3  = 0;
    _TRISC12 = 0;
    _TRISC13 = 0;
}

static void SetMotor(bool right, float power, bool forward)
{
    if (right)
    {
        SetRightMotor(power, forward);
    }
    else
    {
        SetLeftMotor(power, forward);
    }
}

void MotorControl(void)
{
    float mag = magnitude();
    float theta = angle();

    if (mag <= DEADBAND)
    {
        SetCCP2PWMDutyCycle(0);
        SetCCP3PWMDutyCycle(0);
        return;
    }

    int q = (theta <= M_PI / 2) ? 0 : (theta <= M_PI) ? 1 : (theta <= 3 * (M_PI / 2)) ? 2 : 3;
    const Quadrant *quad = &QUADRANTS[q];

    float innerFactor = mag * fabsf(cosf(2 * (theta - quad->start)));
    bool innerForward = (theta <= quad->split) ? quad->innerForwardFirst : !quad->innerForwardFirst;

    SetMotor(quad->innerIsRight, POWER_OFFSET + POWER_SCALE * innerFactor, innerForward);
    SetMotor(!quad->innerIsRight, POWER_OFFSET + POWER_SCALE * fabsf(mag), quad->outerForward);
}
