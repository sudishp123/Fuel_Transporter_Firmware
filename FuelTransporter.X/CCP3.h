/* 
 * File:   CCP3.h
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

#ifndef CCP3_H
#define	CCP3_H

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


void InitCCP3Timer(void);      // Initializes CCP3 Timer module
void StartCCP3Timer(void);     // Starts CCP3 Timer module
void StopCCP3Timer(void);      // Stops  CCP3 Timer module

unsigned long GetCCP3TimerCounterValue(void);  // Acquire CCP3 TimerCounter value
unsigned char GetCCP3TimerFlagValue(void);     // Acquire CCP3 TimerFlag value
void ClearCCP3TimerFlagValue(void);            // Clears  CCP3 TimerFlag variable

void __attribute__((interrupt, no_auto_psv)) _CCT3Interrupt(void);  // CCP3 Timer ISR

void InitCCP3Pin(void);

void StartCCP3(void);
void StopCCP3(void);

void InitCCP3AsPWM(void);
void SetCCP3PWMDutyCycle(int cycle);

void InitCCP3AsPulse(void);
void SetCCP3PulseLength(float length);




#ifdef	__cplusplus
}
#endif

#endif	/* CCP3_H */

