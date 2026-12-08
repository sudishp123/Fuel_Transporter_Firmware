/* 
 * File:   Flysky.h
 * Author: Epsilon 5 Engineering
 *
 * Created on December 18, 2021, 10:32 PM
 */

#ifndef FLYSKY_H
#define	FLYSKY_H

#ifdef	__cplusplus
extern "C" {
#endif

#include <stdint.h>          /* For uint32_t definition                       */
#include <stdbool.h>         /* For true/false definition                     */
    
    
typedef struct transmitterInfo TRANSMITTER_INFO;
struct transmitterInfo
{
    union
    {
        uint16_t channels[14];
        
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
                        uint16_t roll;
                        uint16_t rightJoystickX;
                    };

                    union
                    {
                        uint16_t chan2;
                        uint16_t elevator;
                        uint16_t pitch;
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
                        uint16_t yaw;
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
    };
};
        
        

#ifdef	__cplusplus
}
#endif

#endif	/* FLYSKY_H */

