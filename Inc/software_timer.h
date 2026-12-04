#ifndef INC_SOFTWARE_TIMER_H_
#define INC_SOFTWARE_TIMER_H_

#include "main.h"

#define MAX_TIMERS      5
#define TIMER_TICK_MS   10

void timer_init(void);
void setTimer(uint8_t index, uint32_t duration_ms);
uint8_t isTimerExpired(uint8_t index);
void timer_run(void);

#endif
