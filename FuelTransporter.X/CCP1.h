/* 
 * File:   CCP1.h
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

#ifndef CCP1_H
#define	CCP1_H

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

    
#define CCP1_TCKPS_VALUE 0  // 1:1
#define CCP1_PR_VALUE   50000  // Interrupt every 0.0125s

void InitCCP1Timer(void);      // Initializes CCP1 Timer module
void StartCCP1Timer(void);     // Starts CCP1 Timer module
void StopCCP1Timer(void);      // Stops  CCP1 Timer module

unsigned long GetCCP1TimerCounterValue(void);  // Acquire CCP1 TimerCounter value
unsigned char GetCCP1TimerFlagValue(void);     // Acquire CCP1 TimerFlag value
void ClearCCP1TimerFlagValue(void);            // Clears  CCP1 TimerFlag variable

void __attribute__((interrupt, no_auto_psv)) _CCT1Interrupt(void);  // CCP1 Timer ISR

void InitCCP1Pin(void);

void StartCCP1(void);
void StopCCP1(void);

void InitCCP1AsPWM(void);
void SetCCP1PWMDutyCycle(int cycle);

void InitCCP1AsPulse(void);
void SetCCP1PulseLength(float length);




#ifdef	__cplusplus
}
#endif

#endif	/* CCP1_H */

