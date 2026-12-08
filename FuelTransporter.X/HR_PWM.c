/*
 * File:   HR_PWM.c
 * Author: Yves Losier
 *
 * Created on October 17, 2024, 1:18 PM
 *
 * REVISION HISTORY:
 *~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~
 * Author		Date      	Comments on this revision
 *~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~
 * Y. Losier            17/10/24        First release of source file
 *
 * ADDITIONAL NOTES:  Code used to configure/use High Resolution PWM Modules
 *
 */


/* Device header file */
#include "xc.h"

#include <stdint.h>          /* For uint32_t definition                       */
#include <stdbool.h>         /* For true/false definition                     */

#include "HR_PWM.h"


//*******************************************************************************
//
//    Function:       InitPWMModules
//    Description:    Configures PWM Modules and I/O Pins
//
//*******************************************************************************
void InitPWMModules(void)
{
    // MCLKSEL FOSC - System Clock; DIVSEL 1:4; 
    PCLKCONbits.MCLKSEL = 0;  // 0 == FOSC (8MHz if FRC is used on dsPIC33CK...)
    PCLKCONbits.DIVSEL  = 1;  // 0 == 1:2, 1 == 1:4, 2 == 1:8, 3 == 1:16
    
    // MPER holds a common period value that can be used by all PWM modules (it isn't currently... YGL)
    MPER = 40000;  // (ClockSource/ClockDivider)*DesiredPeriod (8000000/4)*0.02 = 40000


#if defined(HR_PWM1L_ACTIVE) || defined(HR_PWM1H_ACTIVE)
    PG1CONLbits.CLKSEL  = 2; // 2 == PWM1 Module uses Master PWM Clock for source
    PG1CONHbits.MPERSEL = 0; // PWM1 Module uses PG1PER register value for its period
    PG1CONLbits.MODSEL  = 2; // 2 == PWM1 Modules produces 2 independent PWM outputs
    PG1CONHbits.UPDMOD  = 1; // 1 == Immediate update of the registers when UPDREQ is set to 1
    PG1IOCONHbits.PMOD  = 1; // 1 == PWM1 output pins are independent from each other

#if defined(HR_PMW1_SERVO) && defined(HR_PMW1_MOTOR)
    #error Cannot define PWM1 as both a servo module and a motor module    
#elif defined(HR_PMW1_SERVO)
    PG1PER = 40000; // (40000 == 20ms Period, 50Hz Frequency)
#elif defined(HR_PMW1_MOTOR)
    PG1PER = 100; // (100 == 50us Period, 20kHz Frequency)
#else
    #error Must define PWM1 as either a servo module or a motor module    
#endif

    
    #if defined(HR_PWM1L_ACTIVE)
    InitPWM1LPin();
    #endif

    #if defined(HR_PWM1H_ACTIVE)
    InitPWM1HPin();
    #endif

    PG1CONLbits.ON = 1;  // PWM Module generating signals    
    // Note: Although PWM signals are being generated, the
    //        the I/O pin must be set to output the signal
    //        using the associated PENH or PENL bit in the
    //        PGxIOCONH register.
#endif


#if defined(HR_PWM2L_ACTIVE) || defined(HR_PWM2H_ACTIVE)    
    PG2CONLbits.CLKSEL  = 2; // 2 == PWM2 Module uses Master PWM Clock for source
    PG2CONHbits.MPERSEL = 0; // PWM2 Module uses PG2PER register value for its period
    PG2CONLbits.MODSEL  = 2; // 2 == PWM2 Modules produces 2 independent PWM outputs
    PG2CONHbits.UPDMOD  = 1; // 1 == Immediate update of the registers when UPDREQ is set to 1
    PG2IOCONHbits.PMOD  = 1; // 1 == PWM2 output pins are independent from each other

#if defined(HR_PMW2_SERVO) && defined(HR_PMW2_MOTOR)
    #error Cannot define PWM2 as both a servo module and a motor module    
#elif defined(HR_PMW2_SERVO)
    PG2PER = 40000; // (40000 == 20ms Period, 50Hz Frequency)
#elif defined(HR_PMW2_MOTOR)
    PG2PER = 100; // (100 == 50us Period, 20kHz Frequency)
#else
    #error Must define PWM2 as either a servo module or a motor module    
#endif
    
    
    
    #if defined(HR_PWM2L_ACTIVE)
    InitPWM2LPin();
    #endif

    #if defined(HR_PWM2H_ACTIVE)    
    InitPWM2HPin();
    #endif
    
    PG2CONLbits.ON = 1;  // PWM Module generating signals
    // Note: Although PWM signals are being generated, the
    //        the I/O pin must be set to output the signal
    //        using the associated PENH or PENL bit in the
    //        PGxIOCONH register.
#endif

#if defined(HR_PWM3L_ACTIVE) || defined(HR_PWM3H_ACTIVE)    
    PG3CONLbits.CLKSEL  = 2; // 2 == PWM3 Module uses Master PWM Clock for source
    PG3CONHbits.MPERSEL = 0; // PWM3 Module uses PG3PER register value for its period
    PG3CONLbits.MODSEL  = 2; // 2 == PWM3 Modules produces 2 independent PWM outputs
    PG3CONHbits.UPDMOD  = 1; // 1 == Immediate update of the registers when UPDREQ is set to 1
    PG3IOCONHbits.PMOD  = 1; // 1 == PWM3 output pins are independent from each other

#if defined(HR_PMW3_SERVO) && defined(HR_PMW3_MOTOR)
    #error Cannot define PWM3 as both a servo module and a motor module    
#elif defined(HR_PMW3_SERVO)
    PG3PER = 40000; // (40000 == 20ms Period, 50Hz Frequency)
#elif defined(HR_PMW3_MOTOR)
    PG3PER = 100; // (100 == 50us Period, 20kHz Frequency)
#else
    #error Must define PWM3 as either a servo module or a motor module    
#endif
    
    #if defined(HR_PWM3L_ACTIVE)
    InitPWM3LPin();
    #endif

    #if defined(HR_PWM3H_ACTIVE)
    InitPWM3HPin();
    #endif

    PG3CONLbits.ON = 1;  // PWM Module generating signals
    // Note: Although PWM signals are being generated, the
    //        the I/O pin must be set to output the signal
    //        using the associated PENH or PENL bit in the
    //        PGxIOCONH register.
#endif
    
#if defined(HR_PWM4L_ACTIVE) || defined(HR_PWM4H_ACTIVE)    
    PG4CONLbits.CLKSEL = 2; // 2 == PWM4 Module uses Master PWM Clock for source
    PG4CONHbits.MPERSEL = 0; // PWM4 Module uses PG4PER register value for its period
    PG4CONLbits.MODSEL = 2; // 2 == PWM4 Modules produces 2 independent PWM outputs
    PG4CONHbits.UPDMOD  = 1; // 1 == Immediate update of the registers when UPDREQ is set to 1
    PG4IOCONHbits.PMOD = 1; // 1 == PWM4 output pins are independent from each other

#if defined(HR_PMW4_SERVO) && defined(HR_PMW4_MOTOR)
    #error Cannot define PWM4 as both a servo module and a motor module    
#elif defined(HR_PMW4_SERVO)
    PG4PER = 40000; // (40000 == 20ms Period, 50Hz Frequency)
#elif defined(HR_PMW4_MOTOR)
    PG4PER = 100; // (100 == 50us Period, 20kHz Frequency)
#else
    #error Must define PWM4 as either a servo module or a motor module    
#endif
    
    #if defined(HR_PWM4L_ACTIVE)
    InitPWM4LPin();
    #endif

    #if defined(HR_PWM4H_ACTIVE)
    InitPWM4HPin();
    #endif

    PG4CONLbits.ON = 1;  // PWM Module generating signals
    // Note: Although PWM signals are being generated, the
    //        the I/O pin must be set to output the signal
    //        using the associated PENH or PENL bit in the
    //        PGxIOCONH register.
#endif

}
//*******************************************************************************



#if defined(HR_PWM1L_ACTIVE)
void InitPWM1LPin(void)
{
    _TRISB15 = 0;  // output digital I/O (to be used for PWM1L)
}

void EnablePWM1L(void)
{
    PG1IOCONHbits.PENL = 1;
}

void DisablePWM1L(void)
{
    PG1IOCONHbits.PENL = 0;
}

void SetPWM1LDutyCycle(float cycle)
{
    float dutyCycle;

    if (cycle > 100)
    {
        cycle = 100;
    }
    else if (cycle < 0)
    {
        cycle = 0;
    }
    
    dutyCycle = (PG1PER * cycle) / 100;
    
    PG1DC = (uint16_t)dutyCycle;
    
    PG1STATbits.UPDREQ = 1;  // MUST write to UPDREQ bit to trigger the PWM updates
}

#if defined(HR_PMW1_SERVO)
void SetPWM1LPulseLength(float length)
{
    if (length > 2.5)
    {
        length = 2.5;
    }
    else if (length < 0.5)
    {
        length = 0.5;
    }
    
    SetPWM1LDutyCycle(length/20*100);
}
#endif

#endif


#if defined(HR_PWM1H_ACTIVE)
void InitPWM1HPin(void)
{
    _TRISB14 = 0;  // output digital I/O (to be used for PWM1H)
}

void EnablePWM1H(void)
{
    PG1IOCONHbits.PENH = 1;
}

void DisablePWM1H(void)
{
    PG1IOCONHbits.PENH = 0;
}

void SetPWM1HDutyCycle(float cycle)
{
    float dutyCycle;

    if (cycle > 100)
    {
        cycle = 100;
    }
    else if (cycle < 0)
    {
        cycle = 0;
    }
    
    dutyCycle = (PG1PER * cycle) / 100;
    
    PG1TRIGB = (uint16_t)dutyCycle;
    
    PG1STATbits.UPDREQ = 1;  // MUST write to UPDREQ bit to trigger the PWM updates
}

#if defined(HR_PMW2_SERVO)
void SetPWM1HPulseLength(float length)
{
    if (length > 2.5)
    {
        length = 2.5;
    }
    else if (length < 0.5)
    {
        length = 0.5;
    }
    
    SetPWM1HDutyCycle(length/20*100);
}
#endif

#endif


#if defined(HR_PWM2L_ACTIVE)
void InitPWM2LPin(void)
{
    _TRISB13 = 0;  // output digital I/O (to be used for PWM2L)
}

void EnablePWM2L(void)
{
    PG2IOCONHbits.PENL = 1;
}

void DisablePWM2L(void)
{
    PG2IOCONHbits.PENL = 0;
}

void SetPWM2LDutyCycle(float cycle)
{
    float dutyCycle;

    if (cycle > 100)
    {
        cycle = 100;
    }
    else if (cycle < 0)
    {
        cycle = 0;
    }
    
    dutyCycle = (PG2PER * cycle) / 100;
    
    PG2DC = (uint16_t)dutyCycle;
    
    PG2STATbits.UPDREQ = 1;  // MUST write to UPDREQ bit to trigger the PWM updates
}

#if defined(HR_PMW2_SERVO)
void SetPWM2LPulseLength(float length)
{
    if (length > 2.5)
    {
        length = 2.5;
    }
    else if (length < 0.5)
    {
        length = 0.5;
    }
    
    SetPWM2LDutyCycle(length/20*100);
}
#endif

#endif


#if defined(HR_PWM2H_ACTIVE)
void InitPWM2HPin(void)
{
    _TRISB12 = 0;  // output digital I/O (to be used for PWM2H)
}

void EnablePWM2H(void)
{
    PG2IOCONHbits.PENH = 1;
}

void DisablePWM2H(void)
{
    PG2IOCONHbits.PENH = 0;
}

void SetPWM2HDutyCycle(float cycle)
{
    float dutyCycle;

    if (cycle > 100)
    {
        cycle = 100;
    }
    else if (cycle < 0)
    {
        cycle = 0;
    }
    
    dutyCycle = (PG2PER * cycle) / 100;
    
    PG2TRIGB = (uint16_t)dutyCycle;
    
    PG2STATbits.UPDREQ = 1;  // MUST write to UPDREQ bit to trigger the PWM updates
}

#if defined(HR_PMW2_SERVO)
void SetPWM2HPulseLength(float length)
{
    if (length > 2.5)
    {
        length = 2.5;
    }
    else if (length < 0.5)
    {
        length = 0.5;
    }
    
    SetPWM2HDutyCycle(length/20*100);
}
#endif

#endif


#if defined(HR_PWM3L_ACTIVE)
void InitPWM3LPin(void)
{
    _TRISB11 = 0;  // output digital I/O (to be used for PWM3L)
}

void EnablePWM3L(void)
{
    PG3IOCONHbits.PENL = 1;
}

void DisablePWM3L(void)
{
    PG3IOCONHbits.PENL = 0;
}

void SetPWM3LDutyCycle(float cycle)
{
    float dutyCycle;

    if (cycle > 100)
    {
        cycle = 100;
    }
    else if (cycle < 0)
    {
        cycle = 0;
    }
    
    dutyCycle = (PG3PER * cycle) / 100;
    
    PG3DC = (uint16_t)dutyCycle;
    
    PG3STATbits.UPDREQ = 1;  // MUST write to UPDREQ bit to trigger the PWM updates
}

#if defined(HR_PMW3_SERVO)
void SetPWM3LPulseLength(float length)
{
    if (length > 2.5)
    {
        length = 2.5;
    }
    else if (length < 0.5)
    {
        length = 0.5;
    }
    
    SetPWM3LDutyCycle(length/20*100);
}
#endif

#endif


#if defined(HR_PWM3H_ACTIVE)
void InitPWM3HPin(void)
{
    _TRISB10 = 0;  // output digital I/O (to be used for PWM3H)
}

void EnablePWM3H(void)
{
    PG3IOCONHbits.PENH = 1;
}

void DisablePWM3H(void)
{
    PG3IOCONHbits.PENH = 0;
}

void SetPWM3HDutyCycle(float cycle)
{
    float dutyCycle;

    if (cycle > 100)
    {
        cycle = 100;
    }
    else if (cycle < 0)
    {
        cycle = 0;
    }
    
    dutyCycle = (PG3PER * cycle) / 100;
    
    PG3TRIGB = (uint16_t)dutyCycle;
    
    PG3STATbits.UPDREQ = 1;  // MUST write to UPDREQ bit to trigger the PWM updates
}

#if defined(HR_PMW3_SERVO)
void SetPWM3HPulseLength(float length)
{
    if (length > 2.5)
    {
        length = 2.5;
    }
    else if (length < 0.5)
    {
        length = 0.5;
    }
    
    SetPWM3HDutyCycle(length/20*100);
}
#endif

#endif


#if defined(HR_PWM4L_ACTIVE)
void InitPWM4LPin(void)
{
    _TRISD8 = 0;  // output digital I/O (to be used for PWM4L)
    
    __builtin_write_OSCCONL(OSCCON & 0xbf);
    _RP72R = 35; // PWM4L Output (mapped onto pin RD8/RP72)
    __builtin_write_OSCCONL(OSCCON | 0x40);
}

void EnablePWM4L(void)
{
    PG4IOCONHbits.PENL = 1;
}

void DisablePWM4L(void)
{
    PG4IOCONHbits.PENL = 0;
}

void SetPWM4LDutyCycle(float cycle)
{
    float dutyCycle;

    if (cycle > 100)
    {
        cycle = 100;
    }
    else if (cycle < 0)
    {
        cycle = 0;
    }
    
    dutyCycle = (PG4PER * cycle) / 100;
    
    PG4DC = (uint16_t)dutyCycle;
    
    PG4STATbits.UPDREQ = 1;  // MUST write to UPDREQ bit to trigger the PWM updates
}

#if defined(HR_PMW4_SERVO)
void SetPWM4LPulseLength(float length)
{
    if (length > 2.5)
    {
        length = 2.5;
    }
    else if (length < 0.5)
    {
        length = 0.5;
    }
    
    SetPWM4LDutyCycle(length/20*100);
}
#endif

#endif


#if defined(HR_PWM4H_ACTIVE)
void InitPWM4HPin(void)
{
    _TRISD1 = 0;  // output digital I/O (to be used for PWM4H)
    
    __builtin_write_OSCCONL(OSCCON & 0xbf);
    _RP65R = 34; // PWM4H Output (mapped onto pin RD1/RP65)
    __builtin_write_OSCCONL(OSCCON | 0x40);

}

void EnablePWM4H(void)
{
    PG4IOCONHbits.PENH = 1;
}

void DisablePWM4H(void)
{
    PG4IOCONHbits.PENH = 0;
}

void SetPWM4HDutyCycle(float cycle)
{
    float dutyCycle;

    if (cycle > 100)
    {
        cycle = 100;
    }
    else if (cycle < 0)
    {
        cycle = 0;
    }
    
    dutyCycle = (PG4PER * cycle) / 100;
    
    PG4TRIGB = (uint16_t)dutyCycle;
    
    PG4STATbits.UPDREQ = 1;  // MUST write to UPDREQ bit to trigger the PWM updates
}

#if defined(HR_PMW4_SERVO)
void SetPWM4HPulseLength(float length)
{
    if (length > 2.5)
    {
        length = 2.5;
    }
    else if (length < 0.5)
    {
        length = 0.5;
    }
    
    SetPWM4HDutyCycle(length/20*100);
}
#endif

#endif
