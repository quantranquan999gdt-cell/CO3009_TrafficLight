#ifndef INC_BUTTON_H_
#define INC_BUTTON_H_

#include "main.h"

#define NUM_BUTTONS             4
#define BUTTON_PRESSED_STATE    GPIO_PIN_RESET
#define LONG_PRESS_TICKS        100

void button_init(void);
void button_reading(void);
uint8_t isButtonPressed(uint8_t index);
uint8_t isButtonLongPressed(uint8_t index);

#endif
