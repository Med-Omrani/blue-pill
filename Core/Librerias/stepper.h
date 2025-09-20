//
//#ifndef STEPPER_H
//#define STEPPER_H
//
//#include "stm32f1xx_hal.h"
//
//#ifdef __cplusplus
//extern "C" {
//#endif
//
//#define STEPPER_CW  1
//#define STEPPER_CCW -1
//
///* Basic motor functions */
//void STEPPER_Init(void);
//void STEPPER_SetSpeed(uint8_t dutyPercent);
//void STEPPER_Stop(void);
//void STEPPER_RotateAngle(float angleDegrees, int direction, uint8_t delayMs);
//float STEPPER_GetCurrentAngle(void);
//void STEPPER_RunningCycleWithAngleAndInterval(int nbCycles, float angleDegrees,
//                                              uint8_t speedPercent, uint32_t intervalMs, uint8_t stepDelayMs);
//
///* Switch configuration (original 2 switches) */
//void STEPPER_EnableSwitches(GPIO_TypeDef* stopPort, uint16_t stopPin,
//                            GPIO_TypeDef* startPort, uint16_t startPin);
//
///* Switches + LEDs configuration (new function) */
//void STEPPER_EnableSwitchesAndLEDs(GPIO_TypeDef* stopPort, uint16_t stopPin,
//                                   GPIO_TypeDef* startPort, uint16_t startPin,
//                                   GPIO_TypeDef* emergencyPort, uint16_t emergencyPin,
//                                   GPIO_TypeDef* gatePort, uint16_t gatePin,
//                                   GPIO_TypeDef* ledPort, uint16_t red, uint16_t yellow, uint16_t green);
//
//#ifdef __cplusplus
//}
//#endif
//
//#endif
//*****************
//#ifndef __STEPPER_H
//#define __STEPPER_H
//
//#include "stm32f1xx_hal.h"
//
///* Direction */
//#define STEPPER_CW   1
//#define STEPPER_CCW -1
//
///* Public API */
//void STEPPER_Init(void);
//void STEPPER_SetSpeed(uint8_t dutyPercent);
//void STEPPER_Stop(void);
//
//void STEPPER_EnableSwitchesAndLEDs(GPIO_TypeDef* stopP, uint16_t stopPin,
//                                   GPIO_TypeDef* startP, uint16_t startPin,
//                                   GPIO_TypeDef* emergencyP, uint16_t emergencyPin,
//                                   GPIO_TypeDef* gateP, uint16_t gatePin,
//                                   GPIO_TypeDef* ledP, uint16_t red, uint16_t yellow, uint16_t green);
//
//void STEPPER_RotateAngle(float angleDegrees, int direction, uint8_t delayMs);
//float STEPPER_GetCurrentAngle(void);
//void STEPPER_RunningCycleWithAngleAndInterval(int nbCycles, float angleDegrees,
//                                              uint8_t speedPercent, uint32_t intervalMs, uint8_t stepDelayMs);
//
///* OLED support */
//void STEPPER_EnableOLED(void);
//
//#endif
#ifndef __STEPPER_H__
#define __STEPPER_H__

#include "stm32f1xx_hal.h"
#include <stdint.h>

/* Direction definitions */
#define STEPPER_CW  1
#define STEPPER_CCW -1

/* --- Initialization --- */
void STEPPER_Init(void);
void STEPPER_EnableOLED(void);
void STEPPER_EnableSwitchesAndLEDs(GPIO_TypeDef* stopP, uint16_t stopPin,
                                   GPIO_TypeDef* startP, uint16_t startPin,
                                   GPIO_TypeDef* emergencyP, uint16_t emergencyPin,
                                   GPIO_TypeDef* gateP, uint16_t gatePin,
                                   GPIO_TypeDef* ledP, uint16_t red, uint16_t yellow, uint16_t green);

/* --- Control --- */
void STEPPER_SetSpeed(uint8_t dutyPercent);
void STEPPER_Stop(void);

/* --- Rotation --- */
void STEPPER_RotateAngle(float angleDegrees, int direction, uint8_t delayMs, int cyclesLeft, uint32_t estTimeMs);



/* --- Cycle management --- */
void STEPPER_RunningCycleWithAngleAndInterval(int nbCycles, float angleDegrees,
                                              uint8_t speedPercent, uint32_t intervalMs, uint8_t stepDelayMs);

/* --- Status --- */
float STEPPER_GetCurrentAngle(void);

#endif // __STEPPER_H__


