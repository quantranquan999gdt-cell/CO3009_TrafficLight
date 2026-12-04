#ifndef INC_TRAFFIC_LIGHT_H_
#define INC_TRAFFIC_LIGHT_H_

#include "main.h"

#define LIGHT_OFF       0
#define LIGHT_RED       1
#define LIGHT_AMBER     2
#define LIGHT_GREEN     3

#define TL_OFF_A        GPIO_PIN_RESET
#define TL_OFF_B        GPIO_PIN_RESET

#define TL_GREEN_A      GPIO_PIN_SET
#define TL_GREEN_B      GPIO_PIN_RESET

#define TL_AMBER_A      GPIO_PIN_RESET
#define TL_AMBER_B      GPIO_PIN_SET

#define TL_RED_A        GPIO_PIN_SET
#define TL_RED_B        GPIO_PIN_SET
void traffic_init(void);
void traffic_set(uint8_t road, uint8_t color);

#endif
