#ifndef INC_GLOBAL_H_
#define INC_GLOBAL_H_

#include "main.h"
#include "scheduler.h"
#include "software_timer.h"
#include "button.h"
#include "traffic_light.h"
#include "dht20.h"
#include "lcd.h"

#define BTN_IDX_0           0
#define BTN_IDX_1           1
#define BTN_IDX_2           2
#define BTN_IDX_3           3

#define TIMER_AUTO          0
#define TIMER_1S            1
#define TIMER_MAN           2
#define TIMER_BLINK         3

#define MODE_AUTO           0
#define MODE_MANUAL         1
#define MODE_TUNING         2

#define AUTO_INIT           0
#define AUTO_RED1_GREEN2    1
#define AUTO_RED1_AMBER2    2
#define AUTO_GREEN1_RED2    3
#define AUTO_AMBER1_RED2    4

#define MAN_INIT            10
#define MAN_GREEN1_RED2     11
#define MAN_AMBER1_RED2     12
#define MAN_RED1_GREEN2     13
#define MAN_RED1_AMBER2     14
#define MAN_FLASH_AMBER     15

#define TUN_INIT            20
#define TUN_GREEN           21
#define TUN_AMBER           22
#define TUN_RED             23

extern uint8_t system_mode;
extern uint8_t auto_state;
extern uint8_t man_state;
extern uint8_t tun_state;

extern uint8_t time_red;
extern uint8_t time_green;
extern uint8_t time_amber;

extern uint8_t temp_red;
extern uint8_t temp_green;
extern uint8_t temp_amber;

extern uint8_t counter_road1;
extern uint8_t counter_road2;
extern uint8_t show_dht_flag;

extern uint8_t b0_long_lock;
extern uint8_t b1_long_lock;
extern uint8_t b2_long_lock;

void global_init(void);
void fsm_run(void);
void lcd_update_task(void);
void trigger_dht_display(void);

#endif
