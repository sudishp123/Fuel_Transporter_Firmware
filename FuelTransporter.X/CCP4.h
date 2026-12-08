/* 
 * File:   CCP4.h
 * Author: Yves Losier
 *
 * Created on September 30, 2014, 11:58 PM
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

#ifndef CCP4_H
#define	CCP4_H

#ifdef	__cplusplus
extern "C" {
#endif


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


void InitCCP4Timer(void);      // Initializes CCP4 Timer module
void StartCCP4Timer(void);     // Starts CCP4 Timer module
void StopCCP4Timer(void);      // Stops  CCP4 Timer module

unsigned long GetCCP4TimerCounterValue(void);  // Acquire CCP4 TimerCounter value
unsigned char GetCCP4TimerFlagValue(void);     // Acquire CCP4 TimerFlag value
void ClearCCP4TimerFlagValue(void);            // Clears  CCP4 TimerFlag variable

void __attribute__((interrupt, no_auto_psv)) _CCT4Interrupt(void);  // CCP4 Timer ISR

void InitCCP4Pin(void);

void StartCCP4(void);
void StopCCP4(void);

void InitCCP4AsPWM(void);
void SetCCP4PWMDutyCycle(int cycle);

void InitCCP4AsPulse(void);
void SetCCP4PulseLength(float length);




#ifdef	__cplusplus
}
#endif

#endif	/* CCP4_H */

