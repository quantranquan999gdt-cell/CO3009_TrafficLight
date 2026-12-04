#include "button.h"

static GPIO_TypeDef* button_ports[NUM_BUTTONS] = {
    BTN_1_GPIO_Port,
    BTN_2_GPIO_Port,
    BTN_3_GPIO_Port,
    BTN_4_GPIO_Port,
};

static uint16_t button_pins[NUM_BUTTONS] = {
    BTN_1_Pin,
    BTN_2_Pin,
    BTN_3_Pin,
    BTN_4_Pin,
};

static GPIO_PinState debounce0[NUM_BUTTONS];
static GPIO_PinState debounce1[NUM_BUTTONS];
static GPIO_PinState debounce2[NUM_BUTTONS];
static GPIO_PinState stable_state[NUM_BUTTONS];
static GPIO_PinState prev_stable_state[NUM_BUTTONS];
static uint8_t pressed_flag[NUM_BUTTONS];
static uint8_t long_pressed_flag[NUM_BUTTONS];
static uint16_t hold_counter[NUM_BUTTONS];

void button_init(void) {
    GPIO_PinState released = (BUTTON_PRESSED_STATE == GPIO_PIN_RESET) ? GPIO_PIN_SET : GPIO_PIN_RESET;
    for (uint8_t i = 0; i < NUM_BUTTONS; i++) {
        debounce0[i] = released;
        debounce1[i] = released;
        debounce2[i] = released;
        stable_state[i] = released;
        prev_stable_state[i] = released;
        pressed_flag[i] = 0;
        long_pressed_flag[i] = 0;
        hold_counter[i] = 0;
    }
}

void button_reading(void) {
    for (uint8_t i = 0; i < NUM_BUTTONS; i++) {
        debounce2[i] = debounce1[i];
        debounce1[i] = debounce0[i];
        debounce0[i] = HAL_GPIO_ReadPin(button_ports[i], button_pins[i]);

        if (debounce0[i] == debounce1[i] && debounce1[i] == debounce2[i]) {
            prev_stable_state[i] = stable_state[i];
            stable_state[i] = debounce0[i];

            if (stable_state[i] == BUTTON_PRESSED_STATE) {
                if (prev_stable_state[i] != BUTTON_PRESSED_STATE) {
                    pressed_flag[i] = 1;
                    hold_counter[i] = 0;
                } else {
                    if (hold_counter[i] < LONG_PRESS_TICKS) {
                        hold_counter[i]++;
                    } else {
                        long_pressed_flag[i] = 1;
                    }
                }
            } else {
                hold_counter[i] = 0;
                long_pressed_flag[i] = 0;
            }
        }
    }
}

uint8_t isButtonPressed(uint8_t index) {
    if (index >= NUM_BUTTONS) {
        return 0;
    }
    if (pressed_flag[index] == 1) {
        pressed_flag[index] = 0;
        return 1;
    }
    return 0;
}

uint8_t isButtonLongPressed(uint8_t index) {
    if (index >= NUM_BUTTONS) {
        return 0;
    }
    return long_pressed_flag[index];
}
