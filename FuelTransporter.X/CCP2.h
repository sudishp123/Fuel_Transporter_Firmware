/* 
 * File:   CCP2.h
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

#ifndef CCP2_H
#define	CCP2_H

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


void InitCCP2Timer(void);      // Initializes CCP2 Timer module
void StartCCP2Timer(void);     // Starts CCP2 Timer module
void StopCCP2Timer(void);      // Stops  CCP2 Timer module

unsigned long GetCCP2TimerCounterValue(void);  // Acquire CCP2 TimerCounter value
unsigned char GetCCP2TimerFlagValue(void);     // Acquire CCP2 TimerFlag value
void ClearCCP2TimerFlagValue(void);            // Clears  CCP2 TimerFlag variable

void __attribute__((interrupt, no_auto_psv)) _CCT2Interrupt(void);  // CCP2 Timer ISR

void InitCCP2Pin(void);

void StartCCP2(void);
void StopCCP2(void);

void InitCCP2AsPWM(void);
void SetCCP2PWMDutyCycle(int cycle);

void InitCCP2AsPulse(void);
void SetCCP2PulseLength(float length);




#ifdef	__cplusplus
}
#endif

#endif	/* CCP2_H */

