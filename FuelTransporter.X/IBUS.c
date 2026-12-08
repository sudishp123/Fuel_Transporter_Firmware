
/*
 * File:   IBUS.c
 * Author: yveslosier
 *
 * Created on December 18, 2021, 11:16 PM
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

#include "IBUS.h"

#include "UART2.h"
#include "ConfigDevice.h"

TRANSMITTER_INFO inputChannels;
TRANSMITTER_INFO newInputChannels;

TRANSMITTER_INFO secondaryChannels;
TRANSMITTER_INFO newSecondaryChannels;

void UpdateNewTransmitterValues(TRANSMITTER_INFO * transmitterDataPtr)
{
    newInputChannels = *transmitterDataPtr;
}


void UpdateTransmitterValues(void)
{
    if (_U2RXIE == 1)
    {
        _U2RXIE = 0;
        inputChannels = newInputChannels;
        _U2RXIE = 1;
    }
    else
    {
        inputChannels = newInputChannels;
    }
}


TRANSMITTER_INFO * GetInputChannelsPointer(void)
{
    return &inputChannels;
}


uint16_t GetChannelValue(uint8_t channelNumber)
{
    if (channelNumber>0)
    {
        return inputChannels.channels[channelNumber-1];
    }
    else
    {
        return inputChannels.channels[channelNumber];
    }
}



uint16_t GetChannel1Value(void)
{
    return inputChannels.chan1;
}

uint16_t GetChannel2Value(void)
{
    return inputChannels.chan2;
}

uint16_t GetChannel3Value(void)
{
    return inputChannels.chan3;
}

uint16_t GetChannel4Value(void)
{
    return inputChannels.chan4;
}

uint16_t GetChannel5Value(void)
{
    return inputChannels.chan5;
}

uint16_t GetChannel6Value(void)
{
    return inputChannels.chan6;
}

uint16_t GetChannel7Value(void)
{
    return inputChannels.chan7;
}

uint16_t GetChannel8Value(void)
{
    return inputChannels.chan8;
}

uint16_t GetChannel9Value(void)
{
    return inputChannels.chan9;
}

uint16_t GetChannel10Value(void)
{
    return inputChannels.chan10;
}

uint16_t GetChannel11Value(void)
{
    return inputChannels.chan11;
}

uint16_t GetChannel12Value(void)
{
    return inputChannels.chan12;
}

uint16_t GetChannel13Value(void)
{
    return inputChannels.chan13;
}

uint16_t GetChannel14Value(void)
{
    return inputChannels.chan14;
}
