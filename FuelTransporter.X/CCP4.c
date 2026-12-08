/*
 * File:   CCP4.c
 * Author: Yves Losier
 *
 * Created on September 30, 2014, 11:59 PM
 *
 * REVISION HISTORY:
 *~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~
 * Author		Date      	Comments on this revision
 *~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~
 * Y. Losier            30/09/14        First release of source file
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

#include "CCP4.h"



unsigned long CCP4TimerCounter = 0;
unsigned char CCP4TimerFlag    = 0;





//*******************************************************************************
//
//    Function:       InitCCP4Timer
//    Description:    Configures CCP4 Timer Module
//
//    Note: The initialization function does NOT start Timer
//
//*******************************************************************************
void InitCCP4Timer(void)
{
    StopCCP4Timer();

    CCP4CON1Lbits.CCSEL = 0; // Set CCP operating mode (Timer mode)
    CCP4CON1Lbits.MOD = 0; // Set mode (0 = 16-Bit/32-Bit Timer mode, output functions are disabled)
    
    //Configure CCP Timebase
    CCP4CON1Lbits.T32 = 0; // Set timebase width (Dual 16-bit Timer Mode)
    CCP4CON1Lbits.TMRSYNC = 0; // Set timebase synchronization (Synchronized)
    CCP4CON1Lbits.CLKSEL = 0b000; // Set the clock source (Fcy)

    CCP4TMRL = 0;       // Clear CPPL timer
    CCP4CON1Lbits.TMRPS = 0b01; // Set the clock pre-scaler (0 = 1:1, 1 = 1:4, 2 = 1:16, 3 = 1:64)
    CCP4PRL = 50000; // Interrupt every 0.05 seconds

    _CCT4IF = 0;   // Clear interrupt flag
    _CCT4IE = 1;   // Set interrupt enable bit
}
//*******************************************************************************



//*******************************************************************************
//
//    Function:       StartCCP4Timer
//    Description:    Starts CCP4 Timer Module
//
//*******************************************************************************
void StartCCP4Timer(void)
{
   CCP4CON1Lbits.CCPON = 1; // Turn on CCP4 Timer module
}
//*******************************************************************************



//*******************************************************************************
//
//    Function:       StopCCP4Timer
//    Description:    Stops CCP4 Timer Module
//
//*******************************************************************************
void StopCCP4Timer(void)
{
   CCP4CON1Lbits.CCPON = 0; // Turn off CCP4 Timer module
}
//*******************************************************************************



//*******************************************************************************
//
//    Function:       GetCCP4TimerCounterValue
//    Description:    Helper function used by other c files to acquire the
//                    current value of the timer4Counter variable
//
//*******************************************************************************
unsigned long GetCCP4TimerCounterValue(void)
{
    unsigned long volatile currentValue;

    if (_CCT4IE == 1)
    {
        _CCT4IE = 0;
        currentValue = CCP4TimerCounter;
        _CCT4IE = 1;
    }
    else
    {
        currentValue = CCP4TimerCounter;
    }

    return currentValue;
}
//*******************************************************************************



//*******************************************************************************
//
//    Function:       GetCCP4TimerFlagValue
//    Description:    Helper function used by other c files to acquire the
//                    current value of the timer4Flag variable
//
//*******************************************************************************
unsigned char GetCCP4TimerFlagValue(void)
{
    unsigned char volatile currentValue;

    if (_CCT4IE == 1)
    {
        _CCT4IE = 0;
        currentValue = CCP4TimerFlag;
        _CCT4IE = 1;
    }
    else
    {
        currentValue = CCP4TimerFlag;
    }

    return currentValue;
}
//*******************************************************************************



//*******************************************************************************
//
//    Function:       ClearCCP4TimerFlagValue
//    Description:    Helper function used by other c files to clear the
//                    timer4Flag variable
//
//*******************************************************************************
void ClearCCP4TimerFlagValue(void)
{
    if (_CCT4IE == 1)
    {
        _CCT4IE = 0;
        CCP4TimerFlag = 0;
        _CCT4IE = 1;
    }
    else
    {
        CCP4TimerFlag = 0;
    }
}
//*******************************************************************************



//*******************************************************************************
//
//    Function:       CCT4 ISR
//    Description:    Handles interrupts caused by CCP4 module.
//                    Used to increment the CCP4TimerCounter variable
//
//*******************************************************************************
void __attribute__((interrupt, no_auto_psv)) _CCT4Interrupt(void)
{
    CCP4TimerCounter++;     // Increment CCP4TimerCounter variable

    if (_SWCTRG == 0)
    {
        _SWCTRG = 1;  // Trigger ADC Sampling...
    }
   
    if ((CCP4TimerCounter & 0x00000001) == 0)
    {
        CCP4TimerFlag = 1;      // Set CCP4TimerFlag to indicate that 2 x CCP4Timer period elapsed
    }

    _CCT4IF = 0;   // clear interrupt flag
}
//*******************************************************************************



//*******************************************************************************
//
//    Function:       InitCCP4Pin
//    Description:    Configure CCP4 Pin1
//
//    Note: The initialization function does NOT configure the CCP module
//
//*******************************************************************************
void InitCCP4Pin(void)
{
    _TRISC13 = 0;  // output digital I/O (to be used for CCP4)

    //*************************************************************
    // Unlock Registers:
    //
    // Clear the bit 6 of OSCCONL to unlock Pin Re-map
    //
    //*************************************************************
    __builtin_write_OSCCONL(OSCCON & 0xbf);
    //*************************************************************

    _RP61R = 18; // CCP4 Output (mapped onto pin RC13/RP61)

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
//    Function:       StartCCP4
//    Description:    Starts CCP4 Module
//
//*******************************************************************************
void StartCCP4(void)
{
    CCP4CON1Lbits.CCPON = 1; // Turn on MCCP module
}
//*******************************************************************************



//*******************************************************************************
//
//    Function:       StopCCP4
//    Description:    Stops CCP4 Module
//
//*******************************************************************************
void StopCCP4(void)
{
    CCP4CON1Lbits.CCPON = 0; // Turn on MCCP module
}
//*******************************************************************************



//*******************************************************************************
//
//    Function:       InitCCP4AsPWM
//    Description:    Configures CCP4L as a PWM Module
//
//    Note: The initialization function does NOT start PWM
//
//*******************************************************************************
void InitCCP4AsPWM(void)
{
    StopCCP4(); // Turn off CCP module

    CCP4CON1Lbits.CCSEL = 0; // Set MCCP operating mode (OC mode)
    CCP4CON1Lbits.MOD = 0b0101; // Set mode (Buffered Dual-Compare/PWM mode)

    //Configure MCCP Timebase
    CCP4CON1Lbits.T32 = 0; // Set timebase width (16-bit)
    CCP4CON1Lbits.TMRSYNC = 0; // Set timebase synchronization (Synchronized)
    CCP4CON1Lbits.CLKSEL = 0b000; // Set the clock source (Tcy)
    CCP4CON1Lbits.TMRPS = 0b00; // Set the clock pre-scaler (1:1)
    CCP4CON1Hbits.TRIGEN = 0; // Set Sync/Triggered mode (Synchronous)
    CCP4CON1Hbits.SYNC = 0b00000; // Select Sync/Trigger source (Self-sync)

    //Configure MCCP output for PWM signal
    CCP4CON2Hbits.OCAEN = 1; // Enable desired output signals (OC1A)
    CCP4CON3Hbits.POLACE = 0; //Configure output polarity (Active High)
    CCP4TMRL = 0x0000; //Initialize timer prior to enable module.
    CCP4PRL =  200; //Configure timebase period (20kHz: Fcy*0.00005=200)
    CCP4RA =     0; // Set the rising edge compare value
    CCP4RB =     0; // Set the falling edge compare value
        
    _CCT4IF = 0;   // Clear interrupt flag
    _CCT4IE = 0;   // Clear interrupt enable bit
}



//*******************************************************************************
//
//    Function:       SetCCP4PWMDutyCycle
//    Description:    Configures PWM value for CCP4 PWM Module
//
//    Input Value Range: 0-100
//
//*******************************************************************************
void SetCCP4PWMDutyCycle(int cycle)
{
    if (cycle>100)
    {
        cycle = 100;
    }
    else if (cycle <0)
    {
        cycle = 0;
    }

    CCP4RB = (CCP4PRL*cycle)/100;
}
//*******************************************************************************



//*******************************************************************************
//
//    Function:       InitCCP4AsPulse
//    Description:    Configures CCP4 as a Servo Pulse Module
//
//    Note: The initialization function does NOT start Servo Pulse Module
//
//*******************************************************************************
void InitCCP4AsPulse(void)
{
    CCP4CON1Lbits.CCPON = 0; // Turn off MCCP module
    CCP4CON1Lbits.CCSEL = 0; // Set MCCP operating mode (OC mode)
    CCP4CON1Lbits.MOD = 0b0101; // Set mode (Buffered Dual-Compare/PWM mode)

    //Configure MCCP Timebase
    CCP4CON1Lbits.T32 = 0; // Set timebase width (16-bit)
    CCP4CON1Lbits.TMRSYNC = 0; // Set timebase synchronization (Synchronized)
    CCP4CON1Lbits.CLKSEL = 0b000; // Set the clock source (Tcy)
    CCP4CON1Lbits.TMRPS = 0b01; // Set the clock pre-scaler (1 == 1:4)
    CCP4CON1Hbits.TRIGEN = 0; // Set Sync/Triggered mode (Synchronous)
    CCP4CON1Hbits.SYNC = 0b00000; // Select Sync/Trigger source (Self-sync)

    //Configure MCCP output for PWM signal
    CCP4CON2Hbits.OCAEN = 1; // Enable desired output signals (OC1A)
    CCP4CON3Hbits.POLACE = 0; //Configure output polarity (Active High)
    CCP4TMRL = 0x0000; //Initialize timer prior to enable module.
    CCP4PRL =  20000; //Configure timebase period (50Hz: (Fcy/prescalar)*0.020=20000)
    CCP4RA =     0; // Set the rising edge compare value
    CCP4RB =     0; // Set the falling edge compare value

    _CCT4IF = 0;   // Clear interrupt flag
    _CCT4IE = 0;   // Clear interrupt enable bit
}



//*******************************************************************************
//
//    Function:       SetCCP4PulseLength
//    Description:    Configures Pulse value for Servo Pulse Module 1
//
//    Input Value Range: 0.5-2.5
//
//*******************************************************************************
void SetCCP4PulseLength(float length)
{
    if (length>2.5)
    {
        length = 2.5;
    }
    else if (length<0.5)
    {
        length = 0.5;
    }
    
    CCP4RB = ((length/20)*CCP4PRL);
}
//*******************************************************************************


