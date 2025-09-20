// keypad.h
#ifndef KEYPAD_H
#define KEYPAD_H

#include "stm32f1xx_hal.h"
void KEYPAD_Init(void);
char KEYPAD_GetKey(void);
int KEYPAD_GetInt(const char* prompt, int maxDigits);
#endif
