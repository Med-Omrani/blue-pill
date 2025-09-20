
#include "keypad.h"
#include "stm32f1xx_hal.h"  // Make sure this is included
#include "SSD1306.h"
#include "fonts.h"
#include <stdlib.h>   // for atoi()

#include <string.h>


#define ROWS 4
#define COLS 3

// ✅ Updated to match your actual wiring
GPIO_TypeDef* rowPorts[ROWS] = {GPIOA, GPIOA, GPIOA, GPIOA};
uint16_t rowPins[ROWS] = {GPIO_PIN_3, GPIO_PIN_4, GPIO_PIN_5, GPIO_PIN_6};  // Rows: A, B, C, D → PA3-PA6

GPIO_TypeDef* colPorts[COLS] = {GPIOA, GPIOA, GPIOA};
uint16_t colPins[COLS] = {GPIO_PIN_0, GPIO_PIN_1, GPIO_PIN_2};              // Cols: 1, 2, 3 → PA0-PA2

// Key mapping — adjust labels if needed (e.g., if you want 'A','B','C','D' on rows)
char keys[ROWS][COLS] = {
    {'1', '2', '3'},   // Row A
    {'4', '5', '6'},   // Row B
    {'7', '8', '9'},   // Row C
    {'*', '0', '#'}    // Row D
};

void KEYPAD_Init(void) {
    GPIO_InitTypeDef GPIO_InitStruct = {0};

    __HAL_RCC_GPIOA_CLK_ENABLE();

    // Rows as OUTPUT — start HIGH (inactive)
    for(int i = 0; i < ROWS; i++) {
        GPIO_InitStruct.Pin = rowPins[i];
        GPIO_InitStruct.Mode = GPIO_MODE_OUTPUT_PP;
        GPIO_InitStruct.Pull = GPIO_NOPULL;
        GPIO_InitStruct.Speed = GPIO_SPEED_FREQ_LOW;
        HAL_GPIO_Init(rowPorts[i], &GPIO_InitStruct);
        HAL_GPIO_WritePin(rowPorts[i], rowPins[i], GPIO_PIN_SET);  // Pull HIGH
    }

    // Columns as INPUT with PULL-UP
    for(int i = 0; i < COLS; i++) {
        GPIO_InitStruct.Pin = colPins[i];
        GPIO_InitStruct.Mode = GPIO_MODE_INPUT;
        GPIO_InitStruct.Pull = GPIO_PULLUP;
        HAL_GPIO_Init(colPorts[i], &GPIO_InitStruct);
    }
}

char KEYPAD_GetKey(void) {
    for(int r = 0; r < ROWS; r++) {
        // Activate current row (drive LOW)
        HAL_GPIO_WritePin(rowPorts[r], rowPins[r], GPIO_PIN_RESET);

        // Small delay for signal to stabilize
        HAL_Delay(1);  // Optional, but helps with noisy reads

        for(int c = 0; c < COLS; c++) {
            if(HAL_GPIO_ReadPin(colPorts[c], colPins[c]) == GPIO_PIN_RESET) {
                // Key detected — wait for key release to avoid repeat triggers
                while(HAL_GPIO_ReadPin(colPorts[c], colPins[c]) == GPIO_PIN_RESET) {
                    HAL_Delay(10);  // Debounce + wait for release
                }

                // Deactivate row before returning
                HAL_GPIO_WritePin(rowPorts[r], rowPins[r], GPIO_PIN_SET);

                return keys[r][c];  // Return detected key
            }
        }

        // Deactivate row
        HAL_GPIO_WritePin(rowPorts[r], rowPins[r], GPIO_PIN_SET);
    }

    return '\0';  // No key pressed

}


int KEYPAD_GetInt(const char* prompt, int maxDigits) {
    char input[16] = {0};
    int idx = 0;
    char key;

    // Clear screen and show prompt
    OLED_clear_screen();
    OLED_print_text(0, 0, (uint8_t*)prompt, font1);

    uint8_t prompt_len = strlen(prompt);
    uint8_t input_y = 2; // Input on line 2

    // Get character width from font (in pixels)
    uint8_t char_width = font1[0]; // 10 pixels

    while (1) {
        key = KEYPAD_GetKey();

        if (key >= '0' && key <= '9' && idx < maxDigits) {
            input[idx++] = key;
            input[idx] = '\0';
            OLED_print_text(prompt_len, input_y, (uint8_t*)input, font1);
        }
        else if (key == '*') {  // Backspace: erase LAST character
            if (idx > 0) {
                // Calculate pixel position of last character
                uint8_t last_char_pixel_x = (prompt_len + idx - 1) * char_width;

                // Go to that position and print space
                // +1 to compensate for x_pos-- in OLED_print_char
                OLED_print_char(last_char_pixel_x + 1, input_y, ' ', font1);

                // Remove from buffer
                idx--;
                input[idx] = '\0';
            }
        }
        else if (key == '#') {
            input[idx] = '\0';
            return atoi(input);
        }

        HAL_Delay(50);
    }
}
