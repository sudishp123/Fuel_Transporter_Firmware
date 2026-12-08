/*
 * File:   ADC1.c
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

#include "ADC1.h"


unsigned int dataX[SAMP_BUFF_SIZE];
unsigned int dataY[SAMP_BUFF_SIZE];



//*******************************************************************************
//
//    Function:       InitADC1Pins
//    Description:    Configure ADC1 Pins
//
//    Note: The initialization function does NOT configure the ADC1 module
//
//*******************************************************************************
void InitADC1Pins(void)
{
    _TRISA2 = 1;  // input i/o
    _TRISA3 = 1;  // input i/o

    _ANSELA2 = 0;	 // RA2 as Analog Input (AN9)
    _ANSELA3 = 0;	 // RA3 as Analog Input (AN3))
}
//*************************************************************************



//*******************************************************************************
//
//    Function:       InitADC1Module
//    Description:    Configures ADC1 Module
//
//    Note: The initialization function does NOT configure the ADC1 I/O pins
//
//*******************************************************************************
void InitADC1Module(void)
{
    // Configure the common ADC clock.
    ADCON3Hbits.CLKSEL = 0; // peripheral clock (4MHz)
    
    // ADCON3Hbits.CLKDIV = 0; // no clock divider (1:1)
    //ADCON3Hbits.CLKDIV = 63; // 64 source clock period division
    ADCON3Hbits.CLKDIV = 0; // 1 source clock period division //YGL: Note change by JEK 
    
    // Configure the core's ADC clock.
    //ADCON2Lbits.SHRADCS = 0; // clock divider (1:2) for shared core
    ADCON2Lbits.SHRADCS = 32; // clock divider (1:64) for shared core //YGL: Note change by JEK
 

    ADCON2Hbits.SHRSAMC = 250;  // Shared ADC Core Sample Time
    
    // Configure the ADC reference sources.
    ADCON3Lbits.REFSEL = 0; // AVdd as voltage reference
    
    // Configure the integer of fractional output format.
    ADCON1Hbits.FORM = 0; // integer format
    
    //ADCON1Hbits.SHRRES = 0;  //  6-bit resolution
    //ADCON1Hbits.SHRRES = 1;  //  8-bit resolution
    //ADCON1Hbits.SHRRES = 2;  // 10-bit resolution
    ADCON1Hbits.SHRRES = 3;    // 12-bit resolution
    
    // Select single-ended input configuration and unsigned output format.
    ADMOD0Lbits.SIGN3 = 0;  // AN3/RA3
    ADMOD0Hbits.SIGN9 = 0;  // AN9/RA2
        
    // Set same trigger source for all inputs to sample signals simultaneously.
    _TRGSRC3 = 1;  // 1 = Common Software Trigger, 0 = No Trigger Enabled
    _TRGSRC9 = 1;  // 1 = Common Software Trigger, 0 = No Trigger Enabled
    
    // Enable and calibrate the module.
    EnableAndCalibrate(); // See Example 5-1
    
    // Configure and enable ADC interrupts.
    _IE3      = 1; // 1 = enable interrupt     for AN3 (RA3)
    _ADCAN3IF = 0; // 0 = clear interrupt flag for AN3 (RA3)
    _ADCAN3IE = 1; // 1 = enable interrupt     for AN3 (RA3)
    
    _IE9      = 1; // 1 = enable interrupt     for AN9 (RA2)
    _ADCAN9IF = 0; // 0 = clear interrupt flag for AN9 (RA2)
    _ADCAN9IE = 1; // 1 = enable interrupt     for AN9 (RA2)        
}
//*******************************************************************************




//*******************************************************************************
//
//    Function:       GetDataX
//    Description:    Helper function used by other c files to acquire the
//                    current value of the dataX variable
//
//*******************************************************************************
unsigned int GetDataX(void)
{
    unsigned int volatile currentValue;

    if (_ADCAN3IE == 1)
    {
        _ADCAN3IE = 0;
        currentValue = dataX[0];
        _ADCAN3IE = 1;
    }
    else
    {
        currentValue = dataX[0];
    }

    return currentValue;
}
//*******************************************************************************



//*******************************************************************************
//
//    Function:       GetDataY
//    Description:    Helper function used by other c files to acquire the
//                    current value of the dataY variable
//
//*******************************************************************************
unsigned int GetDataY(void)
{
    unsigned int volatile currentValue;

    if (_ADCAN9IE == 1)
    {
        _ADCAN9IE = 0;
        currentValue = dataY[0];
        _ADCAN9IE = 1;
    }
    else
    {
        currentValue = dataY[0];
    }

    return currentValue;
}
//*******************************************************************************

void EnableAndCalibrate()
{
    // Set initialization time to maximum
    ADCON5Hbits.WARMTIME = 15;
    // Turn on ADC module
    ADCON1Lbits.ADON = 1;

    // Turn on analog power for shared core
    ADCON5Lbits.SHRPWR = 1;
    // Wait when the shared core is ready for operation
    while(ADCON5Lbits.SHRRDY == 0);
    // Turn on digital power to enable triggers to the shared core
    ADCON3Hbits.SHREN = 1;
}



// ADC AN3 ISR (SHARED CORE)
void __attribute__((interrupt, no_auto_psv)) _ADCAN3Interrupt(void)
{
    static uint8_t sampleCounter = 0;

    dataX[sampleCounter] = ADCBUF3;

    sampleCounter++;
    
    if(sampleCounter==SAMP_BUFF_SIZE)
    {
      sampleCounter=0;
    }
        
    _ADCAN3IF  = 0; // clear interrupt flag
}


// ADC AN9 ISR (SHARED CORE)
void __attribute__((interrupt, no_auto_psv)) _ADCAN9Interrupt(void)
{
    static uint8_t sampleCounter = 0;

    dataY[sampleCounter] = ADCBUF9;

    sampleCounter++;
    
    if(sampleCounter==SAMP_BUFF_SIZE)
    {
      sampleCounter=0;
    }
        
    _ADCAN9IF  = 0; // clear interrupt flag
}


