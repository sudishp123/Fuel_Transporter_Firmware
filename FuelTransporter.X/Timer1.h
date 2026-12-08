/* 
 * File:   Timer1.h
 * Author: Yves Losier
 *
 * Created on September 23, 2014, 11:52 PM
 *
 * REVISION HISTORY:
 *~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~
 * Author		Date      	Comments on this revision
 *~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~
 * Y. Losier            23/09/14        First release of source file
 *
 * ADDITIONAL NOTES:
 *
 */

#ifndef TIMER1_H
#define	TIMER1_H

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

    
    
    
//#define TIMER1_TCKPS_VALUE 2     // 1:64
//#define TIMER1_PR_VALUE    62500 // Interrupt every 1s

//#define TIMER1_TCKPS_VALUE 2     // 1:64
//#define TIMER1_PR_VALUE    31250 // Interrupt every 0.5s

//#define TIMER1_TCKPS_VALUE 1     // 1:8
//#define TIMER1_PR_VALUE    50000 // Interrupt every 0.1s

//#define TIMER1_TCKPS_VALUE 0     // 1:1
//#define TIMER1_PR_VALUE    40000 // Interrupt every 0.01s

#define TIMER1_TCKPS_VALUE 0     // 1:1
#define TIMER1_PR_VALUE    4000  // Interrupt every 0.001s

    
void InitTimer1(void);      // Initializes Timer1 module
void StartTimer1(void);     // Starts Timer1 module
void StopTimer1(void);      // Stop   Timer1 module

unsigned long GetTimer1CounterValue(void);  // Acquire timer1Counter value
unsigned char GetTimer1FlagValue(void);     // Acquire timer1Flag value
void ClearTimer1FlagValue(void);            // Clears  timer1Flag variable

void __attribute__((interrupt, no_auto_psv)) _T1Interrupt(void);  // Timer1 ISR

#ifdef	__cplusplus
}
#endif

#endif	/* TIMER1_H */

