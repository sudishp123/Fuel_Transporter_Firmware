/* 
 * File:   HR_PWM.h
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

#ifndef HR_PWM_H
#define	HR_PWM_H

#ifdef	__cplusplus
extern "C" {
#endif


/* Device header file */
#include "xc.h"

#include <stdint.h>          /* For uint32_t definition                       */
#include <stdbool.h>         /* For true/false definition                     */

// Uncomment the define statements below for the PWM modules used in your project
#define HR_PMW1_SERVO
//#define HR_PMW1_MOTOR
#define	HR_PWM1L_ACTIVE
#define	HR_PWM1H_ACTIVE
    
#define HR_PMW2_SERVO
//#define HR_PMW2_MOTOR
#define	HR_PWM2L_ACTIVE
#define	HR_PWM2H_ACTIVE

#define HR_PMW3_SERVO
//#define HR_PMW3_MOTOR
#define	HR_PWM3L_ACTIVE
#define	HR_PWM3H_ACTIVE

#define HR_PMW4_SERVO
//#define HR_PMW4_MOTOR
#define	HR_PWM4L_ACTIVE
#define	HR_PWM4H_ACTIVE
    
//*******************************************************************************
//  PWM Functions
//*******************************************************************************
void InitPWMModules(void);  // Initialize PWM Hardware Modules based
                            //  on which have been defined above.

#if defined(HR_PWM1L_ACTIVE)
void InitPWM1LPin(void);    // Initializes PWM1L Pin
void EnablePWM1L(void);     // Starts generating signal on associated I/O Pin (Note: Must be PWM Module must be configured)
void DisablePWM1L(void);    // Stops generating signal on associated I/O Pin (Note: Must be PWM Module must be configured)
void SetPWM1LDutyCycle(float cycle);  // Set PWM Duty Cycle value for PWM1L
#if defined(HR_PMW1_SERVO)
void SetPWM1LPulseLength(float length);  // Set PWM Pulse Length value for PWM1L
#endif
#endif

#if defined(HR_PWM1H_ACTIVE)
void InitPWM1HPin(void);    // Initializes PWM1H Pin
void EnablePWM1H(void);     // Starts generating signal on associated I/O Pin (Note: Must be PWM Module must be configured)
void DisablePWM1H(void);    // Stops generating signal on associated I/O Pin (Note: Must be PWM Module must be configured)
void SetPWM1HDutyCycle(float cycle);  // Set PWM Duty Cycle value for PWM1H
#if defined(HR_PMW2_SERVO)
void SetPWM1HPulseLength(float length);  // Set PWM Pulse Length value for PWM1H
#endif
#endif

#if defined(HR_PWM2L_ACTIVE)
void InitPWM2LPin(void);    // Initializes PWM2L Pin
void EnablePWM2L(void);     // Starts generating signal on associated I/O Pin (Note: Must be PWM Module must be configured)
void DisablePWM2L(void);    // Stops generating signal on associated I/O Pin (Note: Must be PWM Module must be configured)
void SetPWM2LDutyCycle(float cycle);  // Set PWM Duty Cycle value for PWM2L
#if defined(HR_PMW2_SERVO)
void SetPWM2LPulseLength(float length);  // Set PWM Pulse Length value for PWM2L
#endif
#endif

#if defined(HR_PWM2H_ACTIVE)
void InitPWM2HPin(void);    // Initializes PWM2H Pin
void EnablePWM2H(void);     // Starts generating signal on associated I/O Pin (Note: Must be PWM Module must be configured)
void DisablePWM2H(void);    // Stops generating signal on associated I/O Pin (Note: Must be PWM Module must be configured)
void SetPWM2HDutyCycle(float cycle);  // Set PWM Duty Cycle value for PWM2H
#if defined(HR_PMW2_SERVO)
void SetPWM2HPulseLength(float length);  // Set PWM Pulse Length value for PWM2H
#endif
#endif

#if defined(HR_PWM3L_ACTIVE)
void InitPWM3LPin(void);    // Initializes PWM3L Pin
void EnablePWM3L(void);     // Starts generating signal on associated I/O Pin (Note: Must be PWM Module must be configured)
void DisablePWM3L(void);    // Stops generating signal on associated I/O Pin (Note: Must be PWM Module must be configured)
void SetPWM3LDutyCycle(float cycle);  // Set PWM Duty Cycle value for PWM3L
#if defined(HR_PMW3_SERVO)
void SetPWM3LPulseLength(float length);  // Set PWM Pulse Length value for PWM3L
#endif
#endif

#if defined(HR_PWM3H_ACTIVE)
void InitPWM3HPin(void);    // Initializes PWM3H Pin
void EnablePWM3H(void);     // Starts generating signal on associated I/O Pin (Note: Must be PWM Module must be configured)
void DisablePWM3H(void);    // Stops generating signal on associated I/O Pin (Note: Must be PWM Module must be configured)
void SetPWM3HDutyCycle(float cycle);  // Set PWM Duty Cycle value for PWM3H
#if defined(HR_PMW3_SERVO)
void SetPWM3HPulseLength(float length);  // Set PWM Pulse Length value for PWM3H
#endif
#endif

#if defined(HR_PWM4L_ACTIVE)
void InitPWM4LPin(void);    // Initializes PWM4L Pin
void EnablePWM4L(void);     // Starts generating signal on associated I/O Pin (Note: Must be PWM Module must be configured)
void DisablePWM4L(void);    // Stops generating signal on associated I/O Pin (Note: Must be PWM Module must be configured)
void SetPWM4LDutyCycle(float cycle);  // Set PWM Duty Cycle value for PWM4L
#if defined(HR_PMW4_SERVO)
void SetPWM4LPulseLength(float length);  // Set PWM Pulse Length value for PWM4L
#endif
#endif

#if defined(HR_PWM4H_ACTIVE)
void InitPWM4HPin(void);    // Initializes PWM4H Pin
void EnablePWM4H(void);     // Starts generating signal on associated I/O Pin (Note: Must be PWM Module must be configured)
void DisablePWM4H(void);    // Stops generating signal on associated I/O Pin (Note: Must be PWM Module must be configured)
void SetPWM4HDutyCycle(float cycle);  // Set PWM Duty Cycle value for PWM4H
#if defined(HR_PMW4_SERVO)
void SetPWM4HPulseLength(float length);  // Set PWM Pulse Length value for PWM4H
#endif
#endif

//*******************************************************************************


#ifdef	__cplusplus
}
#endif

#endif	/* HR_PWM_H */

