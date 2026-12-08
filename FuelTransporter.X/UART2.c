/*
 * File:   UART2.c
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

#include "UART2.h"
#include "IBUS.h"
#include "ConfigDevice.h"


unsigned int  UART2Index = 0;
unsigned char UART2Buffer[32];




//*******************************************************************************
//
//    Function:       InitUART2Pins
//    Description:    Configure UART2 Pins
//
//    Note: The initialization function does NOT configure the UART2 module
//
//*******************************************************************************
void InitUART2Pins(void)
{
     // UART TX pin
    UART2_TX_PIN_IO = DIGITAL_OUTPUT;
    //_TRISF3 = 0;  // output digital I/O

    // UART RX pin
    UART2_RX_PIN_IO = DIGITAL_INPUT;
    //_TRISF2 = 1;  // input  digital I/O

    //*************************************************************
    // Unlock Registers:
    //
    // Clear the bit 6 of OSCCONL to unlock Pin Re-map
    //
    //*************************************************************
    __builtin_write_OSCCONL(OSCCON & 0xbf);
    //*************************************************************

    _U2RXR = 53;  // UART2 RX mapped onto RP53 (RC5))
    _RP52R = 3;   // UART2 TX mapped onto RP52 (RC4))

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
//    Function:       InitUART2Module
//    Description:    Configures UART2 Module
//
//    Note: The initialization function does NOT configure the UART2 I/O pins
//
//*******************************************************************************
void InitUART2Module(void)
{
U2MODEbits.UARTEN = 0;	// Bit15 TX, RX DISABLED, ENABLE at end of func
    
    U2MODEbits.MOD = 0;  // Asynchronous 8-bit UART
    
    //U2MODEbits.BRGH = 0;	// Bit3 16 clocks per bit period
    //U2MODEbits.BRGH = 1;	// Bit3 4 clocks per bit period
    
    U2MODEbits.USIDL = 0;	// Bit13 Continue in Idle
    U2MODEbits.WAKE = 0;	// Bit7 No Wake up (since we don't sleep here)
    U2MODEbits.ABAUD = 0;	// Bit5 No Autobaud (would require sending '55')
    
    U2MODEHbits.BCLKSEL = 0;  //  0 == Fcy (40MIPS)
    U2MODEHbits.BCLKMOD = 1;  //  1 == Uses fractional Baud Rate Generation
    
    //  Fractional Baud Rate Equation
    //  U2BRG = Fcy/BaudRate
    //  U2BRG = 4M/19200
    //  U2BRG = 208.333333 = 208
    U2BRG = 35;

    U2MODEHbits.STSEL = 0;  // 1 stop bit
    
    U2MODEHbits.UTXINV = 0;

    U2STAHbits.UTXISEL = 0;  //  Sets transmit interrupt when there are eight empty slots in the buffer; TX buffer is empty
    U2STAHbits.URXISEL = 0;  //  Triggers receive interrupt when there is one word or more in the buffer

    _U2TXIF = 0;	// Clear the UART2 Transmit Interrupt Flag
    _U2TXIE = 1;	// Enable UART2 Transmit Interrupts
    _U2RXIF = 0;	// Clear the UART2 Receive Interrupt Flag
    _U2RXIE = 1;	// Enable UART2 Receive Interrupts
    
    U2MODEbits.UARTEN = 1;	// Turn the peripheral on
    
    U2MODEbits.UTXEN = 1;
    U2MODEbits.URXEN = 1;

}
//*******************************************************************************




//*******************************************************************************
//
//    Function:       ClearUART2IndexPointer
//    Description:    Reset UART2 Index Pointer in preparation for new incoming
//                     data on UART2 RX pin.
//
//*******************************************************************************
void ClearUART2IndexPointer(void)
{
    UART2Index = 0;
}
//*******************************************************************************



//*******************************************************************************
//
//    Function:       GetUART2IndexPointerValue
//    Description:    Return current UART2 Index Pointer value
//
//*******************************************************************************
unsigned int GetUART2IndexPointerValue(void)
{
    return UART2Index;
}
//*******************************************************************************



//*******************************************************************************
//
//    Function:       GetUART2BufferPointer
//    Description:    Return UART2 Buffer Pointer Address
//
//*******************************************************************************
unsigned char * GetUART2BufferPointer(void)
{
    return UART2Buffer;
}
//*******************************************************************************



//*******************************************************************************
//
//    Function:       UART2 RX ISR
//    Description:    Handles interrupts caused by UART2 RX module.
//                    Used to store incoming byte into a buffer in RAM.  The
//                     ISR will also increment the UART2Index which indicates
//                     how many bytes have been received since last clearing
//                     the buffer.
//
//                     Note: This is NOT a circular buffer implementation...
//
//*******************************************************************************
void __attribute__((interrupt, no_auto_psv)) _U2RXInterrupt(void)
{
    UART2Buffer[UART2Index] = U2RXREG; // Retrieving UART char from HW RX buffer

    if (UART2Index == 0)
    {
        if (UART2Buffer[UART2Index]==0x20)  // 0x20 is the first iBus sync byte
        {
            UART2Index++;  // Incrementing the index pointer
        }
    }
    else if (UART2Index == 1)
    {
        if (UART2Buffer[UART2Index]==0x40)  // 0x40 is the second iBus sync byte
        {
            UART2Index++;  // Incrementing the index pointer
        }
        else if (UART2Buffer[UART2Index]==0x20)
        { 
            UART2Index = 1;
        }
        else
        {
            UART2Index = 0;
        }
    }
    else
    {
        UART2Index++;  // Incrementing the index pointer
    }
    
    if (UART2Index >= 32)
    {
        UpdateNewTransmitterValues((TRANSMITTER_INFO *)&UART2Buffer[2]);
        UART2Index = 0;
    }
    
    _U2RXIF = 0;  // Clear the UART Rx Interrupt Flag
}
//*******************************************************************************

//*******************************************************************************
//
//    Function:       UART2 TX ISR
//    Description:    Handles interrupts caused by UART2 TX module.
//                    Currently not used for anything since printf() is used to
//                     transmit data on the UART2 TX pin.
//  
//*******************************************************************************
void __attribute__((interrupt, no_auto_psv)) _U2TXInterrupt(void)
{
    _U2TXIF = 0;  // Clear the UART Rx Interrupt Flag
}
//*******************************************************************************



