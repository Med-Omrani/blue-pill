
#include "stepper.h"
#include "fonts.h"
#include "SSD1306.h"
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include "main.h"
/* Stepper IN pins */
static GPIO_TypeDef* IN_Port[4] = {GPIOB, GPIOB, GPIOB, GPIOB};
static uint16_t IN_Pin[4] = {GPIO_PIN_3, GPIO_PIN_4, GPIO_PIN_5, GPIO_PIN_8};

/* Step sequence */
static const uint8_t stepSequence[4][4] = {
    {1,0,1,0}, {0,1,1,0}, {0,1,0,1}, {1,0,0,1}
};

/* EN pins (PWM) */
extern TIM_HandleTypeDef htim3;

/* Switches */
static GPIO_TypeDef* stopPort;
static uint16_t stopPin;
static GPIO_TypeDef* startPort;
static uint16_t startPin;
static GPIO_TypeDef* emergencyPort;
static uint16_t emergencyPin;
static GPIO_TypeDef* gatePort;
static uint16_t gatePin;

/* LEDs */
static GPIO_TypeDef* ledPort;
static uint16_t ledRed;
static uint16_t ledYellow;
static uint16_t ledGreen;

/* Motor state */
static float currentAngle = 0.0f;

/* OLED control */
static uint8_t oledEnabled = 0;

/* --- Private functions --- */
static void Stepper_SetStep(const uint8_t step[4]) {
    for(int i=0;i<4;i++)
        HAL_GPIO_WritePin(IN_Port[i], IN_Pin[i], step[i]?GPIO_PIN_SET:GPIO_PIN_RESET);
}

static uint8_t isStopPressed(void)      { return HAL_GPIO_ReadPin(stopPort, stopPin) == GPIO_PIN_RESET; }
static uint8_t isStartPressed(void)     { return HAL_GPIO_ReadPin(startPort, startPin) == GPIO_PIN_RESET; }
static uint8_t isEmergencyPressed(void) { return HAL_GPIO_ReadPin(emergencyPort, emergencyPin) == GPIO_PIN_RESET; }
static uint8_t isGateOpen(void)         { return HAL_GPIO_ReadPin(gatePort, gatePin) == GPIO_PIN_RESET; }

/* --- OLED Functions --- */
void STEPPER_EnableOLED(void) {
    OLED_init();
    oledEnabled = 1;
}

static void updateOLEDStatus(int cyclesLeft, uint32_t estTimeMs) {
   // if(!oledEnabled) return;

    char buf[16];
    unsigned int sec = estTimeMs / 1000;

    OLED_print_text(0, 0, (uint8_t*)"Cycles:", font1);
    OLED_print_text(0, 4, (uint8_t*)"Est:", font1);
    snprintf(buf, sizeof(buf), "%3d", cyclesLeft);
    OLED_print_text(0, 2, (uint8_t*)buf, font1);
    snprintf(buf, sizeof(buf), "%02u min :%02u s", sec/60, sec%60);
    OLED_print_text(0, 6, (uint8_t*)buf, font1);

   // OLED_UpdateScreen();
}


/* LED control + OLED update */
static void setLEDRunning(int cyclesLeft, uint32_t estTimeMs) {
    HAL_GPIO_WritePin(ledPort, ledGreen, GPIO_PIN_SET);
    HAL_GPIO_WritePin(ledPort, ledRed|ledYellow, GPIO_PIN_RESET);

}

static void setLEDStopped(int cyclesLeft, uint32_t estTimeMs) {
    HAL_GPIO_WritePin(ledPort, ledRed, GPIO_PIN_SET);
    HAL_GPIO_WritePin(ledPort, ledGreen|ledYellow, GPIO_PIN_RESET);

}

static void setLEDFinished(void) {
    HAL_GPIO_WritePin(ledPort, ledYellow, GPIO_PIN_SET);
    HAL_GPIO_WritePin(ledPort, ledRed|ledGreen, GPIO_PIN_RESET);

}

/* Convert angle to steps */
static int angleToSteps(float angleDegrees) {
    return (int)(angleDegrees / 1.8f + 0.5f);
}

/* Rotate steps with switches, angle tracking, and cycle info */
static void rotateSteps(int steps, int direction, uint8_t delayMs, int cyclesLeft, uint32_t estTimeMs) {
    for(int i=0;i<steps;i++) {
        /* Emergency stop has highest priority */
        if(isEmergencyPressed()) {
            Stepper_SetStep((uint8_t[4]){0,0,0,0});
            setLEDStopped(cyclesLeft, estTimeMs);
            while(isEmergencyPressed()) HAL_Delay(10);
        }

        /* Stop if stop pressed or gate open */
        while(isStopPressed() || isGateOpen()) {
            Stepper_SetStep((uint8_t[4]){0,0,0,0});
            setLEDStopped(cyclesLeft, estTimeMs);
            HAL_Delay(10);
        }

        /* Only move if start pressed */
        if(!isStartPressed()) {
            HAL_Delay(10);
            i--; // wait without advancing step
            continue;
        }

        /* Motor running */
        setLEDRunning(cyclesLeft, estTimeMs);

        /* Update angle */
        currentAngle += direction * 1.8f;
        if(currentAngle > 360.0f) currentAngle -= 360.0f;
        if(currentAngle < -360.0f) currentAngle += 360.0f;

        /* Step index */
        int stepIndex = ((int)(currentAngle/1.8f)) % 4;
        if(stepIndex < 0) stepIndex += 4;

        Stepper_SetStep(stepSequence[stepIndex]);
        HAL_Delay(delayMs);


    }
    Stepper_SetStep((uint8_t[4]){0,0,0,0});
}


/* --- Public API --- */
void STEPPER_Init(void) {
    currentAngle = 0.0f;

    // Start PWM channels for EN1 (PB0) and EN2 (PB1)
    HAL_TIM_PWM_Start(&htim3, TIM_CHANNEL_3); // EN1
    HAL_TIM_PWM_Start(&htim3, TIM_CHANNEL_4); // EN2

    // Optionally, stop motor at init
    __HAL_TIM_SET_COMPARE(&htim3, TIM_CHANNEL_3, 0);
    __HAL_TIM_SET_COMPARE(&htim3, TIM_CHANNEL_4, 0);
}

void STEPPER_SetSpeed(uint8_t dutyPercent) {
    if(dutyPercent > 100) dutyPercent = 100;

    // Convert duty percent to PWM compare value (16-bit)
    uint32_t pwmValue = (uint32_t)((float)dutyPercent / 100.0f * 65535);

    // Apply PWM to EN1/EN2
    __HAL_TIM_SET_COMPARE(&htim3, TIM_CHANNEL_3, pwmValue); // EN1
    __HAL_TIM_SET_COMPARE(&htim3, TIM_CHANNEL_4, pwmValue); // EN2
}

void STEPPER_Stop(void) {
    Stepper_SetStep((uint8_t[4]){0,0,0,0});
}

/* Configure switches and LEDs */
void STEPPER_EnableSwitchesAndLEDs(GPIO_TypeDef* stopP, uint16_t stopPin_,
                                   GPIO_TypeDef* startP, uint16_t startPin_,
                                   GPIO_TypeDef* emergencyP, uint16_t emergencyPin_,
                                   GPIO_TypeDef* gateP, uint16_t gatePin_,
                                   GPIO_TypeDef* ledP, uint16_t red, uint16_t yellow, uint16_t green) {
    stopPort = stopP; stopPin = stopPin_;
    startPort = startP; startPin = startPin_;
    emergencyPort = emergencyP; emergencyPin = emergencyPin_;
    gatePort = gateP; gatePin = gatePin_;
    ledPort = ledP; ledRed = red; ledYellow = yellow; ledGreen = green;

    GPIO_InitTypeDef GPIO_InitStruct = {0};
    GPIO_InitStruct.Mode  = GPIO_MODE_INPUT;
    GPIO_InitStruct.Pull  = GPIO_PULLUP;
    GPIO_InitStruct.Speed = GPIO_SPEED_FREQ_LOW;

    GPIO_InitStruct.Pin = stopPin;      HAL_GPIO_Init(stopPort, &GPIO_InitStruct);
    GPIO_InitStruct.Pin = startPin;     HAL_GPIO_Init(startPort, &GPIO_InitStruct);
    GPIO_InitStruct.Pin = emergencyPin; HAL_GPIO_Init(emergencyPort, &GPIO_InitStruct);
    GPIO_InitStruct.Pin = gatePin;      HAL_GPIO_Init(gatePort, &GPIO_InitStruct);

    /* LED pins output */
    GPIO_InitStruct.Mode = GPIO_MODE_OUTPUT_PP;
    GPIO_InitStruct.Pull = GPIO_NOPULL;
    GPIO_InitStruct.Speed = GPIO_SPEED_FREQ_LOW;
    GPIO_InitStruct.Pin = red | yellow | green;
    HAL_GPIO_Init(ledPort, &GPIO_InitStruct);
}

/* Rotate functions */
void STEPPER_RotateAngle(float angleDegrees, int direction, uint8_t delayMs, int cyclesLeft, uint32_t estTimeMs) {
    int steps = angleToSteps(angleDegrees);
    rotateSteps(steps, direction, delayMs, cyclesLeft, estTimeMs);
}

float STEPPER_GetCurrentAngle(void) {
    return currentAngle;
}

/* Run cycles with OLED + LED info */
void STEPPER_RunningCycleWithAngleAndInterval(int nbCycles, float angleDegrees,
                                              uint8_t speedPercent, uint32_t intervalMs, uint8_t stepDelayMs) {
    STEPPER_SetSpeed(speedPercent);

    int stepsPerCycle = angleToSteps(angleDegrees) + angleToSteps(angleDegrees*2) + angleToSteps(angleDegrees);
    uint32_t estTimePerCycle = stepsPerCycle * stepDelayMs + intervalMs;

    for(int i=0; i<nbCycles; i++) {
        int cyclesLeft = nbCycles - i - 1;
        uint32_t estTimeLeft = (cyclesLeft + 1) * estTimePerCycle;

        STEPPER_RotateAngle(angleDegrees, STEPPER_CW, stepDelayMs, cyclesLeft, estTimeLeft);
        STEPPER_RotateAngle(angleDegrees*2, STEPPER_CCW, stepDelayMs, cyclesLeft, estTimeLeft);
        STEPPER_RotateAngle(angleDegrees, STEPPER_CW, stepDelayMs, cyclesLeft, estTimeLeft);
        updateOLEDStatus(cyclesLeft,estTimeLeft );
        if(i < nbCycles - 1) HAL_Delay(intervalMs);
    }
    STEPPER_Stop();
    setLEDFinished();
}

