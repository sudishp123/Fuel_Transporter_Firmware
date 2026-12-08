/*
 * File:   CCP3.c
 * Author: Yves Losier
 *
 * Created on September 30, 2014, 11:59 PM
 *
 * REVISION HISTORY:
 *~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~
 * Author		Date      	Comments on this revision
 *~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~
 * Y. Losier            30/09/14        First release of source file
 * S. Poojary           18/11/24        Output remapped RC12 -> RC6;
 *                                      RC12/RC13 set as outputs for the
 *                                      left motor H-bridge direction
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

#include <stdint.h>          /* For uint32_t definition                       */
#include <stdbool.h>         /* For true/false definition                     */

#include "CCP3.h"



unsigned long CCP3TimerCounter = 0;
unsigned char CCP3TimerFlag    = 0;





//*******************************************************************************
//
//    Function:       InitCCP3Timer
//    Description:    Configures CCP3 Timer Module
//
//    Note: The initialization function does NOT start Timer
//
//*******************************************************************************
void InitCCP3Timer(void)
{
    StopCCP3Timer();

    CCP3CON1Lbits.CCSEL = 0; // Set CCP operating mode (Timer mode)
    CCP3CON1Lbits.MOD = 0; // Set mode (0 = 16-Bit/32-Bit Timer mode, output functions are disabled)
    
    //Configure CCP Timebase
    CCP3CON1Lbits.T32 = 0; // Set timebase width (Dual 16-bit Timer Mode)
    CCP3CON1Lbits.TMRSYNC = 0; // Set timebase synchronization (Synchronized)
    CCP3CON1Lbits.CLKSEL = 0b000; // Set the clock source (Fcy)

    CCP3TMRL = 0;       // Clear CPPL timer
    CCP3CON1Lbits.TMRPS = 0b01; // Set the clock pre-scaler (0 = 1:1, 1 = 1:4, 2 = 1:16, 3 = 1:64)
    CCP3PRL = 50000; // Interrupt every 0.05 seconds

    _CCT3IF = 0;   // Clear interrupt flag
    _CCT3IE = 1;   // Set interrupt enable bit
}
//*******************************************************************************



//*******************************************************************************
//
//    Function:       StartCCP3Timer
//    Description:    Starts CCP3 Timer Module
//
//*******************************************************************************
void StartCCP3Timer(void)
{
   CCP3CON1Lbits.CCPON = 1; // Turn on CCP3 Timer module
}
//*******************************************************************************



//*******************************************************************************
//
//    Function:       StopCCP3Timer
//    Description:    Stops CCP3 Timer Module
//
//*******************************************************************************
void StopCCP3Timer(void)
{
   CCP3CON1Lbits.CCPON = 0; // Turn off CCP3 Timer module
}
//*******************************************************************************



//*******************************************************************************
//
//    Function:       GetCCP3TimerCounterValue
//    Description:    Helper function used by other c files to acquire the
//                    current value of the timer4Counter variable
//
//*******************************************************************************
unsigned long GetCCP3TimerCounterValue(void)
{
    unsigned long volatile currentValue;

    if (_CCT3IE == 1)
    {
        _CCT3IE = 0;
        currentValue = CCP3TimerCounter;
        _CCT3IE = 1;
    }
    else
    {
        currentValue = CCP3TimerCounter;
    }

    return currentValue;
}
//*******************************************************************************



//*******************************************************************************
//
//    Function:       GetCCP3TimerFlagValue
//    Description:    Helper function used by other c files to acquire the
//                    current value of the timer4Flag variable
//
//*******************************************************************************
unsigned char GetCCP3TimerFlagValue(void)
{
    unsigned char volatile currentValue;

    if (_CCT3IE == 1)
    {
        _CCT3IE = 0;
        currentValue = CCP3TimerFlag;
        _CCT3IE = 1;
    }
    else
    {
        currentValue = CCP3TimerFlag;
    }

    return currentValue;
}
//*******************************************************************************



//*******************************************************************************
//
//    Function:       ClearCCP3TimerFlagValue
//    Description:    Helper function used by other c files to clear the
//                    timer4Flag variable
//
//*******************************************************************************
void ClearCCP3TimerFlagValue(void)
{
    if (_CCT3IE == 1)
    {
        _CCT3IE = 0;
        CCP3TimerFlag = 0;
        _CCT3IE = 1;
    }
    else
    {
        CCP3TimerFlag = 0;
    }
}
//*******************************************************************************



//*******************************************************************************
//
//    Function:       CCT2 ISR
//    Description:    Handles interrupts caused by CCP3 module.
//                    Used to increment the CCP3TimerCounter variable
//
//*******************************************************************************
void __attribute__((interrupt, no_auto_psv)) _CCT3Interrupt(void)
{
    CCP3TimerCounter++;     // Increment CCP3TimerCounter variable

    if (_SWCTRG == 0)
    {
        _SWCTRG = 1;  // Trigger ADC Sampling...
    }
   
    if ((CCP3TimerCounter & 0x00000001) == 0)
    {
        CCP3TimerFlag = 1;      // Set CCP3TimerFlag to indicate that 2 x CCP3Timer period elapsed
    }

    _CCT3IF = 0;   // clear interrupt flag
}
//*******************************************************************************



//*******************************************************************************
//
//    Function:       InitCCP3Pin
//    Description:    Configure CCP3 Pin1
//
//    Note: The initialization function does NOT configure the CCP module
//
//*******************************************************************************
void InitCCP3Pin(void)
{
    _TRISC6 = 0;  // output digital I/O (to be used for CCP3)
    _TRISC12= 0;
    _TRISC13= 0;

    //*************************************************************
    // Unlock Registers:
    //
    // Clear the bit 6 of OSCCONL to unlock Pin Re-map
    //
    //*************************************************************
    __builtin_write_OSCCONL(OSCCON & 0xbf);
    //*************************************************************

    _RP54R = 17; // CCP3 Output (mapped onto pin RC6/RP54)

    //************************************************************
    // Lock Registers:
    //
    // Set the bit 6 of OSCCONL to lock Pin Re-map
    //
    //************************************************************
    __builtin_write_OSCCONL(OSCCON | 0x40);
    //*************************************************************

}
//*************************************************************************



//*******************************************************************************
//
//    Function:       StartCCP3
//    Description:    Starts CCP3 Module
//
//*******************************************************************************
void StartCCP3(void)
{
    CCP3CON1Lbits.CCPON = 1; // Turn on MCCP module
}
//*******************************************************************************



//*******************************************************************************
//
//    Function:       StopCCP3
//    Description:    Stops CCP3 Module
//
//*******************************************************************************
void StopCCP3(void)
{
    CCP3CON1Lbits.CCPON = 0; // Turn on MCCP module
}
//*******************************************************************************



//*******************************************************************************
//
//    Function:       InitCCP3AsPWM
//    Description:    Configures CCP3L as a PWM Module
//
//    Note: The initialization function does NOT start PWM
//
//*******************************************************************************
void InitCCP3AsPWM(void)
{
    StopCCP3(); // Turn off CCP module

    CCP3CON1Lbits.CCSEL = 0; // Set MCCP operating mode (OC mode)
    CCP3CON1Lbits.MOD = 0b0101; // Set mode (Buffered Dual-Compare/PWM mode)

    //Configure MCCP Timebase
    CCP3CON1Lbits.T32 = 0; // Set timebase width (16-bit)
    CCP3CON1Lbits.TMRSYNC = 0; // Set timebase synchronization (Synchronized)
    CCP3CON1Lbits.CLKSEL = 0b000; // Set the clock source (Tcy)
    CCP3CON1Lbits.TMRPS = 0b00; // Set the clock pre-scaler (1:1)
    CCP3CON1Hbits.TRIGEN = 0; // Set Sync/Triggered mode (Synchronous)
    CCP3CON1Hbits.SYNC = 0b00000; // Select Sync/Trigger source (Self-sync)

    //Configure MCCP output for PWM signal
    CCP3CON2Hbits.OCAEN = 1; // Enable desired output signals (OC1A)
    CCP3CON3Hbits.POLACE = 0; //Configure output polarity (Active High)
    CCP3TMRL = 0x0000; //Initialize timer prior to enable module.
    CCP3PRL =  200; //Configure timebase period (20kHz: Fcy*0.00005=200)
    CCP3RA =     0; // Set the rising edge compare value
    CCP3RB =     0; // Set the falling edge compare value
        
    _CCT3IF = 0;   // Clear interrupt flag
    _CCT3IE = 0;   // Clear interrupt enable bit
}



//*******************************************************************************
//
//    Function:       SetCCP3PWMDutyCycle
//    Description:    Configures PWM value for CCP3 PWM Module
//
//    Input Value Range: 0-100
//
//*******************************************************************************
void SetCCP3PWMDutyCycle(int cycle)
{
    if (cycle>100)
    {
        cycle = 100;
    }
    else if (cycle <0)
    {
        cycle = 0;
    }

    CCP3RB = (CCP3PRL*cycle)/100;
}
//*******************************************************************************



//*******************************************************************************
//
//    Function:       InitCCP3AsPulse
//    Description:    Configures CCP3 as a Servo Pulse Module
//
//    Note: The initialization function does NOT start Servo Pulse Module
//
//*******************************************************************************
void InitCCP3AsPulse(void)
{
    CCP3CON1Lbits.CCPON = 0; // Turn off MCCP module
    CCP3CON1Lbits.CCSEL = 0; // Set MCCP operating mode (OC mode)
    CCP3CON1Lbits.MOD = 0b0101; // Set mode (Buffered Dual-Compare/PWM mode)

    //Configure MCCP Timebase
    CCP3CON1Lbits.T32 = 0; // Set timebase width (16-bit)
    CCP3CON1Lbits.TMRSYNC = 0; // Set timebase synchronization (Synchronized)
    CCP3CON1Lbits.CLKSEL = 0b000; // Set the clock source (Tcy)
    CCP3CON1Lbits.TMRPS = 0b01; // Set the clock pre-scaler (1 == 1:4)
    CCP3CON1Hbits.TRIGEN = 0; // Set Sync/Triggered mode (Synchronous)
    CCP3CON1Hbits.SYNC = 0b00000; // Select Sync/Trigger source (Self-sync)

    //Configure MCCP output for PWM signal
    CCP3CON2Hbits.OCAEN = 1; // Enable desired output signals (OC1A)
    CCP3CON3Hbits.POLACE = 0; //Configure output polarity (Active High)
    CCP3TMRL = 0x0000; //Initialize timer prior to enable module.
    CCP3PRL =  20000; //Configure timebase period (50Hz: (Fcy/prescalar)*0.020=20000)
    CCP3RA =     0; // Set the rising edge compare value
    CCP3RB =     0; // Set the falling edge compare value

    _CCT3IF = 0;   // Clear interrupt flag
    _CCT3IE = 0;   // Clear interrupt enable bit
}



//*******************************************************************************
//
//    Function:       SetCCP3PulseLength
//    Description:    Configures Pulse value for Servo Pulse Module 1
//
//    Input Value Range: 0.5-2.5
//
//*******************************************************************************
void SetCCP3PulseLength(float length)
{
    if (length>2.5)
    {
        length = 2.5;
    }
    else if (length<0.5)
    {
        length = 0.5;
    }
    
    CCP3RB = ((length/20)*CCP3PRL);
}
//*******************************************************************************


