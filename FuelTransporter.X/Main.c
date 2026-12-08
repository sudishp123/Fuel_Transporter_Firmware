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
 * S. Poojary           18/11/24        Fuel transporter control: FlySky
 *                                      iBUS input, two-motor drive, servo
 *                                      arm, claw, vacuum gate and impeller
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
#include "MotorControl.h"  // Differential-drive mixing
#include "HR_PWM.h"        // High-resolution PWM: servo arm, claw and gate servos

/******************************************************************************/
/* Main Program                                                               */
/******************************************************************************/

int16_t main(void)
{
    unsigned int digitalRead; // Digital reading of the proximity sensor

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

    InitPWMModules();

    while (1)
    {
        /* Every CCP1 period: read the transmitter and update every subsystem */
        if (GetCCP1TimerFlagValue() == 1)
        {
            digitalRead = DIGITAL_SENS;
            UpdateTransmitterValues();

            //Servo Arm Servo Motor Duty Cycle
            SetPWM1LPulseLength(0.5+2*((float)GetChannelValue(10)-1000)/1000);
            SetPWM1HPulseLength(0.5+2*((float)GetChannelValue(10)-1000)/1000);

            //Switch D Program (Claw)
            if (GetChannelValue(8)== SWITCHD_LOW){
                SetPWM2LPulseLength(LCLAW_LOW);
                SetPWM2HPulseLength(RCLAW_LOW);
            }
            else if (GetChannelValue(8)==SWITCHD_HIGH){
                SetPWM2LPulseLength(LCLAW_HIGH);
                SetPWM2HPulseLength(RCLAW_HIGH);
            }

            //Switch C Program (Vacuum Gate)
            if (GetChannelValue(9)==SWITCHC_ONE){
                SetPWM3LPulseLength(GATE_LOW);
            }
            else if (GetChannelValue(9)==SWITCHC_TWO){
                if (digitalRead==0){
                    SetPWM3LPulseLength(GATE_HIGH);
                }
                else{
                    SetPWM3LPulseLength(GATE_LOW);
                }
            }
            else{
                SetPWM3LPulseLength(GATE_HIGH);
            }

            //Impeller Control Signal
            if (GetChannelValue(5)==SWITCHA_HIGH){
                DC_MOTOR_PIN = DIGITAL_HIGH;
            }
            else if (GetChannelValue(5)==SWITCHA_LOW)
            {
                 DC_MOTOR_PIN = DIGITAL_LOW;
            }
            //Chassis Motor Control Function
            MotorControl();
            printf("SwitchA: %6u  SwitchB: %6u  SwitchC: %6u  SwitchD: %6u VarA: %6u VarB: %6u\r\n",GetChannelValue(5),GetChannelValue(6),GetChannelValue(7),GetChannelValue(8),GetChannelValue(9),GetChannelValue(10));
            ClearCCP1TimerFlagValue();
        }
    }
}
