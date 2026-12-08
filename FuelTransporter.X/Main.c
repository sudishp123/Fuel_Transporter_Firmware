/*
 * File:   Main.c
 * Author: Yves Losier
 *
 * Created on September 23, 2014, 11:52 PM
 *
 * REVISION HISTORY:
 *~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~
 * Author		Date      	Comments on this revision
 *~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~
 * Y. Losier            23/09/14        First release of source file
 * S. Poojary           18/11/24        Fuel transporter drive control:
 *                                      FlySky iBUS input, two-motor PWM
 *                                      output and joystick telemetry
 *
 * ADDITIONAL NOTES:
 *
 */


/* Device header file */
#if defined(__XC16__)
    #include <xc.h>
#elif defined(__C30__)
    #if defined(__dsPIC33E__)
    	#include <p33Exxxx.h>
    #elif defined(__dsPIC33F__)
    	#include <p33Fxxxx.h>
    #endif
#endif

#include <stdint.h>        /* Includes uint16_t definition                    */
#include <stdbool.h>       /* Includes true/false definition                  */
#include <stdio.h>

#include "ConfigDevice.h"  // Device Specific Configuration (Generic I/O, etc)
#include "Timer1.h"        // Timer1 Hardware Module Configuration
#include "CCP1.h"          // CCP1 Timer: sets the receiver polling period
#include "CCP2.h"          // CCP2 PWM: right drive motor
#include "CCP3.h"          // CCP3 PWM: left drive motor
#include "UART1.h"         // UART1: debug output (printf)
#include "UART2.h"         // UART2: FlySky iBUS receiver input
#include "IBUS.h"          // iBUS frame decoding
#include "MotorMath.h"     // Joystick to polar conversion
#include "MotorControl.h"  // Differential-drive mixing

/******************************************************************************/
/* Main Program                                                               */
/******************************************************************************/

int16_t main(void)
{
    /* Configure the oscillator for the device */
    ConfigureOscillator();

    /* Initialize (non-hardware specific) IO ports */
    InitDevice();

    LED0_OFF();

    InitTimer1();
    StartTimer1();

    InitCCP1Timer();
    StartCCP1Timer();

    InitUART1Pins();
    InitUART1Module();

    InitUART2Pins();
    InitUART2Module();

    InitMotorControl();

    InitCCP2Pin();
    InitCCP2AsPWM();
    StartCCP2();

    InitCCP3Pin();
    InitCCP3AsPWM();
    StartCCP3();

    while (1)
    {
        if (GetTimer1FlagValue() == 1)
        {
            ClearTimer1FlagValue();
        }

        /* Every CCP1 period: pull the latest transmitter values and log the stick */
        if (GetCCP1TimerFlagValue() == 1)
        {
            UpdateTransmitterValues();
            printf("Magnitude: %f  Angle: %f  \r\n", magnitude(), angle());
            ClearCCP1TimerFlagValue();
        }

        MotorControl();
    }
}
