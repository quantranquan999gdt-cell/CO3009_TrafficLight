#include "traffic_light.h"

void traffic_init(void) {
    traffic_set(1, LIGHT_OFF);
    traffic_set(2, LIGHT_OFF);
}

void traffic_set(uint8_t road, uint8_t color) {
    GPIO_PinState pinA = TL_OFF_A;
    GPIO_PinState pinB = TL_OFF_B;

    switch (color) {
        case LIGHT_RED:
            pinA = TL_RED_A;
            pinB = TL_RED_B;
            break;
        case LIGHT_AMBER:
            pinA = TL_AMBER_A;
            pinB = TL_AMBER_B;
            break;
        case LIGHT_GREEN:
            pinA = TL_GREEN_A;
            pinB = TL_GREEN_B;
            break;
        default:
            pinA = TL_OFF_A;
            pinB = TL_OFF_B;
            break;
    }

    if (road == 1) {
        HAL_GPIO_WritePin(TL1_A_GPIO_Port, TL1_A_Pin, pinA);
        HAL_GPIO_WritePin(TL1_B_GPIO_Port, TL1_B_Pin, pinB);
    } else if (road == 2) {
        HAL_GPIO_WritePin(TL2_A_GPIO_Port, TL2_A_Pin, pinA);
        HAL_GPIO_WritePin(TL2_B_GPIO_Port, TL2_B_Pin, pinB);
    }
}
