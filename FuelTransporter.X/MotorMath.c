/*
 * File:   MotorMath.c
 * Author: Sudhish Poojary
 *
 * Created on November 4, 2024
 */

#include <math.h>

#include "IBUS.h"
#include "MotorMath.h"

/* iBUS channel values run 1000-2000 us with 1500 at centre. */
#define CHANNEL_CENTRE    1500.0f
#define CHANNEL_HALF_SPAN 500.0f

#define RIGHT_STICK_X_CHANNEL 1
#define RIGHT_STICK_Y_CHANNEL 2

/* Reads one stick axis from the receiver and scales it to [-1, 1]. */
static float ReadAxis(uint8_t channel)
{
    return ((float)GetChannelValue(channel) - CHANNEL_CENTRE) / CHANNEL_HALF_SPAN;
}

float magnitude(void)
{
    float x = ReadAxis(RIGHT_STICK_X_CHANNEL);
    float y = ReadAxis(RIGHT_STICK_Y_CHANNEL);
    float mag = sqrt(pow(x, 2) + pow(y, 2));

    /* Corners of the stick's square travel give values above 1. */
    if (mag > 1)
    {
        mag = 1;
    }
    return mag;
}

float angle(void)
{
    float x = ReadAxis(RIGHT_STICK_X_CHANNEL);
    float y = ReadAxis(RIGHT_STICK_Y_CHANNEL);
    float ang = atan2(y, x);

    if (ang < 0)
    {
        ang += 2 * M_PI;
    }
    return ang;
}
