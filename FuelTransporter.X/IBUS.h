/* 
 * File:   IBUS.h
 * Author: Epsilon 5 Engineering
 *
 * Created on December 18, 2021, 10:16 PM
 */

#ifndef IBUS_H
#define	IBUS_H

#ifdef	__cplusplus
extern "C" {
#endif

#include <stdint.h>          /* For uint32_t definition                       */
#include <stdbool.h>         /* For true/false definition                     */

#include "Flysky.h"

    
#define IBUS_SYNCBYTES 0x4020
#define IBUS_SYNC_LSB (0xFF & IBUS_SYNCBYTES)
#define IBUS_SYNC_MSB (IBUS_SYNCBYTES>>8)
    
typedef struct ibusRxValues IBUS_RX_DATA;
#define IBUS_RX_DATA_SIZE 32

struct ibusRxValues
{
    union
    {
        uint8_t data[32];

        struct
        {
            uint16_t sync;
            
            struct
            {
                union
                {
                    struct
                    {
                        uint16_t x;
                        uint16_t y;
                    }rightJoystick;

                    struct
                    {
                        union
                        {
                            uint16_t chan1;
                            uint16_t aileronA;
                            uint16_t rightJoystickX;
                        };

                        union
                        {
                            uint16_t chan2;
                            uint16_t elevator;
                            uint16_t rightJoystickY;
                        };
                    };
                };

                union
                {
                    struct
                    {
                        uint16_t y;
                        uint16_t x;
                    }leftJoystick;

                    struct
                    {
                        union
                        {
                            uint16_t chan3;
                            uint16_t throttle;
                            uint16_t leftJoystickY;
                        };

                        union
                        {
                            uint16_t chan4;
                            uint16_t rudder;
                            uint16_t leftJoystickX;
                        };
                    };
                };

                union
                {
                    uint16_t chan5;
                    uint16_t aileronB;
                };

                uint16_t chan6;
                uint16_t chan7;
                uint16_t chan8;
                uint16_t chan9;
                uint16_t chan10;
                uint16_t chan11;
                uint16_t chan12;
                uint16_t chan13;
                uint16_t chan14;
            };
            
            uint16_t checksum;
        };
    };
};

    
void UpdateTransmitterValues(void);

void UpdateNewTransmitterValues(TRANSMITTER_INFO * transmitterDataPtr);

TRANSMITTER_INFO * GetInputChannelsPointer(void);

uint16_t GetChannelValue(uint8_t channelNumber);

uint16_t GetChannel1Value(void);
uint16_t GetChannel2Value(void);
uint16_t GetChannel3Value(void);
uint16_t GetChannel4Value(void);
uint16_t GetChannel5Value(void);
uint16_t GetChannel6Value(void);
uint16_t GetChannel7Value(void);
uint16_t GetChannel8Value(void);
uint16_t GetChannel9Value(void);
uint16_t GetChannel10Value(void);
uint16_t GetChannel11Value(void);
uint16_t GetChannel12Value(void);
uint16_t GetChannel13Value(void);
uint16_t GetChannel14Value(void);




#ifdef	__cplusplus
}
#endif

#endif	/* IBUS_H */

