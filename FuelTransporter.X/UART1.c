/*
 * File:   UART1.c
 * Author: Yves Losier
 *
 * Created on September 30, 2014, 11:46 PM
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

#include "UART1.h"
#include "IBUS.h"
#include "ConfigDevice.h"


unsigned int  UART1Index = 0;
unsigned char UARTBuffer[32];




//*******************************************************************************
//
//    Function:       InitUART1Pins
//    Description:    Configure UART1 Pins
//
//    Note: The initialization function does NOT configure the UART1 module
//
//*******************************************************************************
void InitUART1Pins(void)
{
    // UART TX pin
    _TRISC10 = 0;  // output digital I/O

    // UART RX pin
    _TRISC11 = 1;  // input  digital I/O

    //*************************************************************
    // Unlock Registers:
    //
    // Clear the bit 6 of OSCCONL to unlock Pin Re-map
    //
    //*************************************************************
    __builtin_write_OSCCONL(OSCCON & 0xbf);
    //*************************************************************

    _U1RXR = 59;  // UART1 RX mapped onto RP59 (RC11))
    _RP58R = 1;   // UART1 TX mapped onto RP58 (RC10))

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
//    Function:       InitUART1Module
//    Description:    Configures UART1 Module
//
//    Note: The initialization function does NOT configure the UART1 I/O pins
//
//*******************************************************************************
void InitUART1Module(void)
{
U1MODEbits.UARTEN = 0;	// Bit15 TX, RX DISABLED, ENABLE at end of func
    
    U1MODEbits.MOD = 0;  // Asynchronous 8-bit UART
    
    //U1MODEbits.BRGH = 0;	// Bit3 16 clocks per bit period
    //U1MODEbits.BRGH = 1;	// Bit3 4 clocks per bit period
    
    U1MODEbits.USIDL = 0;	// Bit13 Continue in Idle
    U1MODEbits.WAKE = 0;	// Bit7 No Wake up (since we don't sleep here)
    U1MODEbits.ABAUD = 0;	// Bit5 No Autobaud (would require sending '55')
    
    U1MODEHbits.BCLKSEL = 0;  //  0 == Fcy (40MIPS)
    U1MODEHbits.BCLKMOD = 1;  //  1 == Uses fractional Baud Rate Generation
    
    //  Fractional Baud Rate Equation
    //  U1BRG = Fcy/BaudRate
    //  U1BRG = 4M/19200
    //  U1BRG = 208.333333 = 208
    U1BRG = 35;

    U1MODEHbits.STSEL = 0;  // 1 stop bit
    
    U1MODEHbits.UTXINV = 0;

    U1STAHbits.UTXISEL = 0;  //  Sets transmit interrupt when there are eight empty slots in the buffer; TX buffer is empty
    U1STAHbits.URXISEL = 0;  //  Triggers receive interrupt when there is one word or more in the buffer
    
    _U1TXIF = 0;	// Clear the UART1 Transmit Interrupt Flag
    _U1TXIE = 1;	// Enable UART1 Transmit Interrupts
    _U1RXIF = 0;	// Clear the UART1 Receive Interrupt Flag
    _U1RXIE = 1;	// Enable UART1 Receive Interrupts
    
    U1MODEbits.UARTEN = 1;	// Turn the peripheral on
    
    U1MODEbits.UTXEN = 1;
    U1MODEbits.URXEN = 1;

}
//*******************************************************************************




//*******************************************************************************
//
//    Function:       ClearUART1IndexPointer
//    Description:    Reset UART1 Index Pointer in preparation for new incoming
//                     data on UART1 RX pin.
//
//*******************************************************************************
void ClearUART1IndexPointer(void)
{
    UART1Index = 0;
}
//*******************************************************************************



//*******************************************************************************
//
//    Function:       GetUART1IndexPointerValue
//    Description:    Return current UART1 Index Pointer value
//
//*******************************************************************************
unsigned int GetUART1IndexPointerValue(void)
{
    return UART1Index;
}
//*******************************************************************************



//*******************************************************************************
//
//    Function:       GetUART1BufferPointer
//    Description:    Return UART1 Buffer Pointer Address
//
//*******************************************************************************
unsigned char * GetUART1BufferPointer(void)
{
    return UARTBuffer;
}
//*******************************************************************************



//*******************************************************************************
//
//    Function:       UART1 RX ISR
//    Description:    Handles interrupts caused by UART1 RX module.
//                    Used to store incoming byte into a buffer in RAM.  The
//                     ISR will also increment the UART1Index which indicates
//                     how many bytes have been received since last clearing
//                     the buffer.
//
//                     Note: This is NOT a circular buffer implementation...
//
//*******************************************************************************
void __attribute__((interrupt, no_auto_psv)) _U1RXInterrupt(void)
{
    UARTBuffer[UART1Index] = U1RXREG; // Retrieving UART char from HW RX buffer

    UART1Index++;  // Incrementing the index pointer

    _U1RXIF = 0;  // Clear the UART Rx Interrupt Flag
}
//*******************************************************************************

//*******************************************************************************
//
//    Function:       UART1 TX ISR
//    Description:    Handles interrupts caused by UART1 TX module.
//                    Currently not used for anything since printf() is used to
//                     transmit data on the UART1 TX pin.
//  
//*******************************************************************************
void __attribute__((interrupt, no_auto_psv)) _U1TXInterrupt(void)
{
    _U1TXIF = 0;  // Clear the UART Rx Interrupt Flag
}
//*******************************************************************************



