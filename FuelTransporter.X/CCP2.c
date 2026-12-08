/*
 * File:   CCP2.c
 * Author: Yves Losier
 *
 * Created on September 30, 2014, 11:59 PM
 *
 * REVISION HISTORY:
 *~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~
 * Author		Date      	Comments on this revision
 *~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~
 * Y. Losier            30/09/14        First release of source file
 * S. Poojary           18/11/24        RC2/RC3 set as outputs for the
 *                                      right motor H-bridge direction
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

#include "CCP2.h"



unsigned long CCP2TimerCounter = 0;
unsigned char CCP2TimerFlag    = 0;





//*******************************************************************************
//
//    Function:       InitCCP2Timer
//    Description:    Configures CCP2 Timer Module
//
//    Note: The initialization function does NOT start Timer
//
//*******************************************************************************
void InitCCP2Timer(void)
{
    StopCCP2Timer();

    CCP2CON1Lbits.CCSEL = 0; // Set CCP operating mode (Timer mode)
    CCP2CON1Lbits.MOD = 0; // Set mode (0 = 16-Bit/32-Bit Timer mode, output functions are disabled)
    
    //Configure CCP Timebase
    CCP2CON1Lbits.T32 = 0; // Set timebase width (Dual 16-bit Timer Mode)
    CCP2CON1Lbits.TMRSYNC = 0; // Set timebase synchronization (Synchronized)
    CCP2CON1Lbits.CLKSEL = 0b000; // Set the clock source (Fcy)

    CCP2TMRL = 0;       // Clear CPPL timer
    CCP2CON1Lbits.TMRPS = 0b01; // Set the clock pre-scaler (0 = 1:1, 1 = 1:4, 2 = 1:16, 3 = 1:64)
    CCP2PRL = 50000; // Interrupt every 0.05 seconds

    _CCT2IF = 0;   // Clear interrupt flag
    _CCT2IE = 1;   // Set interrupt enable bit
}
//*******************************************************************************



//*******************************************************************************
//
//    Function:       StartCCP2Timer
//    Description:    Starts CCP2 Timer Module
//
//*******************************************************************************
void StartCCP2Timer(void)
{
   CCP2CON1Lbits.CCPON = 1; // Turn on CCP2 Timer module
}
//*******************************************************************************



//*******************************************************************************
//
//    Function:       StopCCP2Timer
//    Description:    Stops CCP2 Timer Module
//
//*******************************************************************************
void StopCCP2Timer(void)
{
   CCP2CON1Lbits.CCPON = 0; // Turn off CCP2 Timer module
}
//*******************************************************************************



//*******************************************************************************
//
//    Function:       GetCCP2TimerCounterValue
//    Description:    Helper function used by other c files to acquire the
//                    current value of the timer4Counter variable
//
//*******************************************************************************
unsigned long GetCCP2TimerCounterValue(void)
{
    unsigned long volatile currentValue;

    if (_CCT2IE == 1)
    {
        _CCT2IE = 0;
        currentValue = CCP2TimerCounter;
        _CCT2IE = 1;
    }
    else
    {
        currentValue = CCP2TimerCounter;
    }

    return currentValue;
}
//*******************************************************************************



//*******************************************************************************
//
//    Function:       GetCCP2TimerFlagValue
//    Description:    Helper function used by other c files to acquire the
//                    current value of the timer4Flag variable
//
//*******************************************************************************
unsigned char GetCCP2TimerFlagValue(void)
{
    unsigned char volatile currentValue;

    if (_CCT2IE == 1)
    {
        _CCT2IE = 0;
        currentValue = CCP2TimerFlag;
        _CCT2IE = 1;
    }
    else
    {
        currentValue = CCP2TimerFlag;
    }

    return currentValue;
}
//*******************************************************************************



//*******************************************************************************
//
//    Function:       ClearCCP2TimerFlagValue
//    Description:    Helper function used by other c files to clear the
//                    timer4Flag variable
//
//*******************************************************************************
void ClearCCP2TimerFlagValue(void)
{
    if (_CCT2IE == 1)
    {
        _CCT2IE = 0;
        CCP2TimerFlag = 0;
        _CCT2IE = 1;
    }
    else
    {
        CCP2TimerFlag = 0;
    }
}
//*******************************************************************************



//*******************************************************************************
//
//    Function:       CCT2 ISR
//    Description:    Handles interrupts caused by CCP2 module.
//                    Used to increment the CCP2TimerCounter variable
//
//*******************************************************************************
void __attribute__((interrupt, no_auto_psv)) _CCT2Interrupt(void)
{
    CCP2TimerCounter++;     // Increment CCP2TimerCounter variable

    if (_SWCTRG == 0)
    {
        _SWCTRG = 1;  // Trigger ADC Sampling...
    }
   
    if ((CCP2TimerCounter & 0x00000001) == 0)
    {
        CCP2TimerFlag = 1;      // Set CCP2TimerFlag to indicate that 2 x CCP2Timer period elapsed
    }

    _CCT2IF = 0;   // clear interrupt flag
}
//*******************************************************************************



//*******************************************************************************
//
//    Function:       InitCCP2Pin
//    Description:    Configure CCP2 Pin1
//
//    Note: The initialization function does NOT configure the CCP module
//
//*******************************************************************************
void InitCCP2Pin(void)
{
    _TRISC7  = 0;  // output digital I/O (to be used for CCP2)
    _TRISC2= 0;
    _TRISC3= 0;
    

    //*************************************************************
    // Unlock Registers:
    //
    // Clear the bit 6 of OSCCONL to unlock Pin Re-map
    //
    //*************************************************************
    __builtin_write_OSCCONL(OSCCON & 0xbf);
    //*************************************************************

    _RP55R = 16; // CCP2 Output (mapped onto pin RC7/RP55)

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
//    Function:       StartCCP2
//    Description:    Starts CCP2 Module
//
//*******************************************************************************
void StartCCP2(void)
{
    CCP2CON1Lbits.CCPON = 1; // Turn on MCCP module
}
//*******************************************************************************



//*******************************************************************************
//
//    Function:       StopCCP2
//    Description:    Stops CCP2 Module
//
//*******************************************************************************
void StopCCP2(void)
{
    CCP2CON1Lbits.CCPON = 0; // Turn on MCCP module
}
//*******************************************************************************



//*******************************************************************************
//
//    Function:       InitCCP2AsPWM
//    Description:    Configures CCP2L as a PWM Module
//
//    Note: The initialization function does NOT start PWM
//
//*******************************************************************************
void InitCCP2AsPWM(void)
{
    StopCCP2(); // Turn off CCP module

    CCP2CON1Lbits.CCSEL = 0; // Set MCCP operating mode (OC mode)
    CCP2CON1Lbits.MOD = 0b0101; // Set mode (Buffered Dual-Compare/PWM mode)

    //Configure MCCP Timebase
    CCP2CON1Lbits.T32 = 0; // Set timebase width (16-bit)
    CCP2CON1Lbits.TMRSYNC = 0; // Set timebase synchronization (Synchronized)
    CCP2CON1Lbits.CLKSEL = 0b000; // Set the clock source (Tcy)
    CCP2CON1Lbits.TMRPS = 0b00; // Set the clock pre-scaler (1:1)
    CCP2CON1Hbits.TRIGEN = 0; // Set Sync/Triggered mode (Synchronous)
    CCP2CON1Hbits.SYNC = 0b00000; // Select Sync/Trigger source (Self-sync)

    //Configure MCCP output for PWM signal
    CCP2CON2Hbits.OCAEN = 1; // Enable desired output signals (OC1A)
    CCP2CON3Hbits.POLACE = 0; //Configure output polarity (Active High)
    CCP2TMRL = 0x0000; //Initialize timer prior to enable module.
    CCP2PRL =  200; //Configure timebase period (20kHz: Fcy*0.00005=200)
    CCP2RA =     0; // Set the rising edge compare value
    CCP2RB =     0; // Set the falling edge compare value
        
    _CCT2IF = 0;   // Clear interrupt flag
    _CCT2IE = 0;   // Clear interrupt enable bit
}



//*******************************************************************************
//
//    Function:       SetCCP2PWMDutyCycle
//    Description:    Configures PWM value for CCP2 PWM Module
//
//    Input Value Range: 0-100
//
//*******************************************************************************
void SetCCP2PWMDutyCycle(int cycle)
{
    if (cycle>100)
    {
        cycle = 100;
    }
    else if (cycle <0)
    {
        cycle = 0;
    }

    CCP2RB = (CCP2PRL*cycle)/100;
}
//*******************************************************************************



//*******************************************************************************
//
//    Function:       InitCCP2AsPulse
//    Description:    Configures CCP2 as a Servo Pulse Module
//
//    Note: The initialization function does NOT start Servo Pulse Module
//
//*******************************************************************************
void InitCCP2AsPulse(void)
{
    CCP2CON1Lbits.CCPON = 0; // Turn off MCCP module
    CCP2CON1Lbits.CCSEL = 0; // Set MCCP operating mode (OC mode)
    CCP2CON1Lbits.MOD = 0b0101; // Set mode (Buffered Dual-Compare/PWM mode)

    //Configure MCCP Timebase
    CCP2CON1Lbits.T32 = 0; // Set timebase width (16-bit)
    CCP2CON1Lbits.TMRSYNC = 0; // Set timebase synchronization (Synchronized)
    CCP2CON1Lbits.CLKSEL = 0b000; // Set the clock source (Tcy)
    CCP2CON1Lbits.TMRPS = 0b01; // Set the clock pre-scaler (1 == 1:4)
    CCP2CON1Hbits.TRIGEN = 0; // Set Sync/Triggered mode (Synchronous)
    CCP2CON1Hbits.SYNC = 0b00000; // Select Sync/Trigger source (Self-sync)

    //Configure MCCP output for PWM signal
    CCP2CON2Hbits.OCAEN = 1; // Enable desired output signals (OC1A)
    CCP2CON3Hbits.POLACE = 0; //Configure output polarity (Active High)
    CCP2TMRL = 0x0000; //Initialize timer prior to enable module.
    CCP2PRL =  20000; //Configure timebase period (50Hz: (Fcy/prescalar)*0.020=20000)
    CCP2RA =     0; // Set the rising edge compare value
    CCP2RB =     0; // Set the falling edge compare value

    _CCT2IF = 0;   // Clear interrupt flag
    _CCT2IE = 0;   // Clear interrupt enable bit
}



//*******************************************************************************
//
//    Function:       SetCCP2PulseLength
//    Description:    Configures Pulse value for Servo Pulse Module 1
//
//    Input Value Range: 0.5-2.5
//
//*******************************************************************************
void SetCCP2PulseLength(float length)
{
    if (length>2.5)
    {
        length = 2.5;
    }
    else if (length<0.5)
    {
        length = 0.5;
    }
    
    CCP2RB = ((length/20)*CCP2PRL);
}
//*******************************************************************************


