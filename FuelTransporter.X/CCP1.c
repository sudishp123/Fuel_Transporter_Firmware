/*
 * File:   CCP1.c
 * Author: Yves Losier
 *
 * Created on September 30, 2014, 11:59 PM
 *
 * REVISION HISTORY:
 *~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~
 * Author		Date      	Comments on this revision
 *~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~
 * Y. Losier            30/09/14        First release of source file
 * S. Poojary           18/11/24        CCP1 timer prescaler 1:4 -> 1:16;
 *                                      output remapped RC6 -> RB1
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

#include "CCP1.h"



unsigned long CCP1TimerCounter = 0;
unsigned char CCP1TimerFlag    = 0;





//*******************************************************************************
//
//    Function:       InitCCP1Timer
//    Description:    Configures CCP1 Timer Module
//
//    Note: The initialization function does NOT start Timer
//
//*******************************************************************************
void InitCCP1Timer(void)
{
    StopCCP1Timer();

    CCP1CON1Lbits.CCSEL = 0; // Set CCP operating mode (Timer mode)
    CCP1CON1Lbits.MOD = 0; // Set mode (0 = 16-Bit/32-Bit Timer mode, output functions are disabled)
    
    //Configure CCP Timebase
    CCP1CON1Lbits.T32 = 0; // Set timebase width (Dual 16-bit Timer Mode)
    CCP1CON1Lbits.TMRSYNC = 0; // Set timebase synchronization (Synchronized)
    CCP1CON1Lbits.CLKSEL = 0b000; // Set the clock source (Fcy)

    CCP1TMRL = 0;       // Clear CPPL timer
    CCP1CON1Lbits.TMRPS = 2; // Set the clock pre-scaler (0 = 1:1, 1 = 1:4, 2 = 1:16, 3 = 1:64)
    CCP1PRL = 25000; // Interrupt every 0.00625 seconds  (0.00625 sec/frame * 256 frames = 1.6 secs animation)

    _CCT1IF = 0;   // Clear interrupt flag
    _CCT1IE = 1;   // Set interrupt enable bit
}
//*******************************************************************************



//*******************************************************************************
//
//    Function:       StartCCP1Timer
//    Description:    Starts CCP1 Timer Module
//
//*******************************************************************************
void StartCCP1Timer(void)
{
   CCP1CON1Lbits.CCPON = 1; // Turn on CCP1 Timer module
}
//*******************************************************************************



//*******************************************************************************
//
//    Function:       StopCCP1Timer
//    Description:    Stops CCP1 Timer Module
//
//*******************************************************************************
void StopCCP1Timer(void)
{
   CCP1CON1Lbits.CCPON = 0; // Turn off CCP1 Timer module
}
//*******************************************************************************



//*******************************************************************************
//
//    Function:       GetCCP1TimerCounterValue
//    Description:    Helper function used by other c files to acquire the
//                    current value of the timer4Counter variable
//
//*******************************************************************************
unsigned long GetCCP1TimerCounterValue(void)
{
    unsigned long volatile currentValue;

    if (_CCT1IE == 1)
    {
        _CCT1IE = 0;
        currentValue = CCP1TimerCounter;
        _CCT1IE = 1;
    }
    else
    {
        currentValue = CCP1TimerCounter;
    }

    return currentValue;
}
//*******************************************************************************



//*******************************************************************************
//
//    Function:       GetCCP1TimerFlagValue
//    Description:    Helper function used by other c files to acquire the
//                    current value of the timer4Flag variable
//
//*******************************************************************************
unsigned char GetCCP1TimerFlagValue(void)
{
    unsigned char volatile currentValue;

    if (_CCT1IE == 1)
    {
        _CCT1IE = 0;
        currentValue = CCP1TimerFlag;
        _CCT1IE = 1;
    }
    else
    {
        currentValue = CCP1TimerFlag;
    }

    return currentValue;
}
//*******************************************************************************



//*******************************************************************************
//
//    Function:       ClearCCP1TimerFlagValue
//    Description:    Helper function used by other c files to clear the
//                    timer4Flag variable
//
//*******************************************************************************
void ClearCCP1TimerFlagValue(void)
{
    if (_CCT1IE == 1)
    {
        _CCT1IE = 0;
        CCP1TimerFlag = 0;
        _CCT1IE = 1;
    }
    else
    {
        CCP1TimerFlag = 0;
    }
}
//*******************************************************************************



//*******************************************************************************
//
//    Function:       CCT1 ISR
//    Description:    Handles interrupts caused by CCP1 module.
//                    Used to increment the CCP1TimerCounter variable
//
//*******************************************************************************
void __attribute__((interrupt, no_auto_psv)) _CCT1Interrupt(void)
{
    CCP1TimerCounter++;     // Increment CCP1TimerCounter variable

    if (_SWCTRG == 0)
    {
        _SWCTRG = 1;  // Trigger ADC Sampling...
    }
   
    if ((CCP1TimerCounter & 0x00000001) == 0)
    {
        CCP1TimerFlag = 1;      // Set CCP1TimerFlag to indicate that 2 x CCP1Timer period elapsed
    }

    _CCT1IF = 0;   // clear interrupt flag
}
//*******************************************************************************



//*******************************************************************************
//
//    Function:       InitCCP1Pin
//    Description:    Configure CCP1 Pin1
//
//    Note: The initialization function does NOT configure the CCP module
//
//*******************************************************************************
void InitCCP1Pin(void)
{
    _TRISB1  = 0;  // output digital I/O (to be used for CCP1)
    
    //*************************************************************
    // Unlock Registers:
    //
    // Clear the bit 6 of OSCCONL to unlock Pin Re-map
    //
    //*************************************************************
    __builtin_write_OSCCONL(OSCCON & 0xbf);
    //*************************************************************

    _RP33R = 15; // CCP1 Output (mapped onto pin RB1/RP33)
    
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
//    Function:       StartCCP1
//    Description:    Starts CCP1 Module
//
//*******************************************************************************
void StartCCP1(void)
{
    CCP1CON1Lbits.CCPON = 1; // Turn on MCCP module
}
//*******************************************************************************



//*******************************************************************************
//
//    Function:       StopCCP1
//    Description:    Stops CCP1 Module
//
//*******************************************************************************
void StopCCP1(void)
{
    CCP1CON1Lbits.CCPON = 0; // Turn on MCCP module
}
//*******************************************************************************



//*******************************************************************************
//
//    Function:       InitCCP1AsPWM
//    Description:    Configures CCP1L as a PWM Module
//
//    Note: The initialization function does NOT start PWM
//
//*******************************************************************************
void InitCCP1AsPWM(void)
{
    StopCCP1(); // Turn off CCP module

    CCP1CON1Lbits.CCSEL = 0; // Set MCCP operating mode (OC mode)
    CCP1CON1Lbits.MOD = 0b0101; // Set mode (Buffered Dual-Compare/PWM mode)

    //Configure MCCP Timebase
    CCP1CON1Lbits.T32 = 0; // Set timebase width (16-bit)
    CCP1CON1Lbits.TMRSYNC = 0; // Set timebase synchronization (Synchronized)
    CCP1CON1Lbits.CLKSEL = 0b000; // Set the clock source (Tcy)
    CCP1CON1Lbits.TMRPS = 0b00; // Set the clock pre-scaler (1:1)
    CCP1CON1Hbits.TRIGEN = 0; // Set Sync/Triggered mode (Synchronous)
    CCP1CON1Hbits.SYNC = 0b00000; // Select Sync/Trigger source (Self-sync)

    //Configure MCCP output for PWM signal
    CCP1CON2Hbits.OCAEN = 1; // Enable desired output signals (OC1A)
    CCP1CON3Hbits.POLACE = 0; //Configure output polarity (Active High)
    CCP1TMRL = 0x0000; //Initialize timer prior to enable module.
    CCP1PRL =  200; //Configure timebase period (20kHz: Fcy*0.00005=200)
    CCP1RA =     0; // Set the rising edge compare value
    CCP1RB =     0; // Set the falling edge compare value
        
    _CCT1IF = 0;   // Clear interrupt flag
    _CCT1IE = 0;   // Clear interrupt enable bit
}



//*******************************************************************************
//
//    Function:       SetCCP1PWMDutyCycle
//    Description:    Configures PWM value for CCP1 PWM Module
//
//    Input Value Range: 0-100
//
//*******************************************************************************
void SetCCP1PWMDutyCycle(int cycle)
{
    if (cycle>100)
    {
        cycle = 100;
    }
    else if (cycle <0)
    {
        cycle = 0;
    }

    CCP1RB = (CCP1PRL*cycle)/100;
}
//*******************************************************************************



//*******************************************************************************
//
//    Function:       InitCCP1AsPulse
//    Description:    Configures CCP1 as a Servo Pulse Module
//
//    Note: The initialization function does NOT start Servo Pulse Module
//
//*******************************************************************************
void InitCCP1AsPulse(void)
{
    CCP1CON1Lbits.CCPON = 0; // Turn off MCCP module
    CCP1CON1Lbits.CCSEL = 0; // Set MCCP operating mode (OC mode)
    CCP1CON1Lbits.MOD = 0b0101; // Set mode (Buffered Dual-Compare/PWM mode)

    //Configure MCCP Timebase
    CCP1CON1Lbits.T32 = 0; // Set timebase width (16-bit)
    CCP1CON1Lbits.TMRSYNC = 0; // Set timebase synchronization (Synchronized)
    CCP1CON1Lbits.CLKSEL = 0b000; // Set the clock source (Tcy)
    CCP1CON1Lbits.TMRPS = 0b01; // Set the clock pre-scaler (1 == 1:4)
    CCP1CON1Hbits.TRIGEN = 0; // Set Sync/Triggered mode (Synchronous)
    CCP1CON1Hbits.SYNC = 0b00000; // Select Sync/Trigger source (Self-sync)

    //Configure MCCP output for PWM signal
    CCP1CON2Hbits.OCAEN = 1; // Enable desired output signals (OC1A)
    CCP1CON3Hbits.POLACE = 0; //Configure output polarity (Active High)
    CCP1TMRL = 0x0000; //Initialize timer prior to enable module.
    CCP1PRL =  20000; //Configure timebase period (50Hz: (Fcy/prescalar)*0.020=20000)
    CCP1RA =     0; // Set the rising edge compare value
    CCP1RB =     0; // Set the falling edge compare value

    _CCT1IF = 0;   // Clear interrupt flag
    _CCT1IE = 0;   // Clear interrupt enable bit
}



//*******************************************************************************
//
//    Function:       SetCCP1PulseLength
//    Description:    Configures Pulse value for Servo Pulse Module 1
//
//    Input Value Range: 0.5-2.5
//
//*******************************************************************************
void SetCCP1PulseLength(float length)
{
    if (length>2.5)
    {
        length = 2.5;
    }
    else if (length<0.5)
    {
        length = 0.5;
    }
    
    CCP1RB = ((length/20)*CCP1PRL);
}
//*******************************************************************************


