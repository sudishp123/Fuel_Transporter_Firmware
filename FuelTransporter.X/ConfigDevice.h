/* 
 * File:   ConfigDevice.h
 * Author: Yves Losier
 *
 * Created on September 23, 2014, 11:52 PM
 *
 * REVISION HISTORY:
 *~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~
 * Author		Date      	Comments on this revision
 *~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~
 * Y. Losier            23/09/14        First release of source file
 * S. Poojary           18/11/24        Proximity sensor, impeller pin,
 *                                      switch and servo constants
 *
 * ADDITIONAL NOTES:
 *
 */

#ifndef CONFIGDEVICE_H
#define	CONFIGDEVICE_H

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


/* Microcontroller MIPs (FCY) */
#define SYS_FREQ        8000000L
#define FCY             SYS_FREQ/2

//Proximity Sensor Init
#define DIGITAL_SENS _RB2

#define CURIOSITY_LED0_PIN _LATD10

#define _NULL 0

#define ANALOG_MODE    1
#define DIGITAL_MODE   0
#define DIGITAL_INPUT  1
#define DIGITAL_OUTPUT 0
#define DIGITAL_HIGH   1
#define DIGITAL_LOW    0

//UART Channel High and Low Values
#define SWITCHA_HIGH 2000
#define SWITCHA_LOW 1000
#define SWITCHD_HIGH 2000
#define SWITCHD_LOW 1000
#define SWITCHC_ONE 1000
#define SWITCHC_TWO 1500
#define SWITCHC_THREE 2000

//Servo High-Low Values
#define LCLAW_LOW 0.5
#define LCLAW_HIGH 2.5
#define RCLAW_LOW 0.5
#define RCLAW_HIGH 2.5
#define GATE_LOW 0.5
#define GATE_HIGH 2.5

    
// ---------------------------    
// Curiosity Nano onboard LED
// ---------------------------
#define LED0_AD   _ANSELD10
#define LED0_IO   _TRISD10
#define LED0      _LATD10
// ---------------------------
     
    
    
    
#define  UART1_RX_PIN_IO  _TRISF2          //RF2
#define  UART1_RX_PIN     _LATF2           //RF2

#define  UART1_TX_PIN_IO  _TRISF3          //RF3
#define  UART1_Tx_PIN     _LATF3           //RF3

    
#define  UART2_RX_PIN_IO  _TRISC5          //RC5
#define  UART2_RX_PIN     _LATC5           //RC5

#define  UART2_TX_PIN_IO  _TRISC4          //RC4
#define  UART2_Tx_PIN     _LATC4           //RC4

#define DC_MOTOR_PIN_IO _TRISC8 //RC8
#define DC_MOTOR_PIN _LATC8 //Setting Pin to a HIGH/LOW
    
    
#define LED_ON  DIGITAL_LOW
#define LED_OFF DIGITAL_HIGH
    
    
    

void ConfigureOscillator(void);  // Handles clock switching/osc initialization

void InitDevice(void);

void LED0_ON(void);
void LED0_OFF(void);
void LED0_TOGGLE(void);


#ifdef	__cplusplus
}
#endif

#endif	/* CONFIGDEVICE_H */

