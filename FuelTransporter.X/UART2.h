/* 
 * File:   UART2.h
 * Author: Yves Losier
 *
 * Created on September 30, 2014, 11:42 PM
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

#ifndef UART2_H
#define	UART2_H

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

void InitUART2Pins(void);    // Initializes UART2 Pins
void InitUART2Module(void); // Initializes UART2 Module

void ClearUART2IndexPointer(void);
unsigned int GetUART2IndexPointerValue(void);
unsigned char * GetUART2BufferPointer(void);

void __attribute__((interrupt, no_auto_psv)) _U2RXInterrupt(void);  // UART2 RX ISR
void __attribute__((interrupt, no_auto_psv)) _U2TXInterrupt(void);  // UART2 TX ISR

#ifdef	__cplusplus
}
#endif

#endif	/* UART2_H */

