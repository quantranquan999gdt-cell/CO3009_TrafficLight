#include "fsm_manual.h"

static uint8_t flash_on = 1;

void fsm_manual_run(void) {
    if (man_state == MAN_FLASH_AMBER) {
        if (isButtonLongPressed(BTN_IDX_2) && b2_long_lock == 0) {
            b2_long_lock = 1;
            system_mode = MODE_AUTO;
            auto_state = AUTO_INIT;
            return;
        }
        if (isTimerExpired(TIMER_BLINK)) {
            flash_on = (flash_on == 0) ? 1 : 0;
            if (flash_on) {
                traffic_set(1, LIGHT_AMBER);
                traffic_set(2, LIGHT_AMBER);
            } else {
                traffic_set(1, LIGHT_OFF);
                traffic_set(2, LIGHT_OFF);
            }
            setTimer(TIMER_BLINK, 500);
        }
        return;
    }

    if (isButtonLongPressed(BTN_IDX_0) && b0_long_lock == 0) {
        b0_long_lock = 1;
        system_mode = MODE_AUTO;
        auto_state = AUTO_INIT;
        return;
    }

    switch (man_state) {
        case MAN_INIT:
            traffic_set(1, LIGHT_GREEN);
            traffic_set(2, LIGHT_RED);
            isButtonPressed(BTN_IDX_0);
            man_state = MAN_GREEN1_RED2;
            break;

        case MAN_GREEN1_RED2:
            if (isButtonPressed(BTN_IDX_0)) {
                traffic_set(1, LIGHT_AMBER);
                traffic_set(2, LIGHT_RED);
                setTimer(TIMER_MAN, (uint32_t)time_amber * 1000);
                man_state = MAN_AMBER1_RED2;
            }
            break;

        case MAN_AMBER1_RED2:
            if (isTimerExpired(TIMER_MAN)) {
                traffic_set(1, LIGHT_RED);
                traffic_set(2, LIGHT_GREEN);
                man_state = MAN_RED1_GREEN2;
            }
            break;

        case MAN_RED1_GREEN2:
            if (isButtonPressed(BTN_IDX_0)) {
                traffic_set(1, LIGHT_RED);
                traffic_set(2, LIGHT_AMBER);
                setTimer(TIMER_MAN, (uint32_t)time_amber * 1000);
                man_state = MAN_RED1_AMBER2;
            }
            break;

        case MAN_RED1_AMBER2:
            if (isTimerExpired(TIMER_MAN)) {
                traffic_set(1, LIGHT_GREEN);
                traffic_set(2, LIGHT_RED);
                man_state = MAN_GREEN1_RED2;
            }
            break;

        default:
            man_state = MAN_INIT;
            break;
    }
}
