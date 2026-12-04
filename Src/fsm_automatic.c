#include "fsm_automatic.h"

void fsm_automatic_run(void) {
    if (isButtonLongPressed(BTN_IDX_0) && b0_long_lock == 0) {
        b0_long_lock = 1;
        show_dht_flag = 0;
        system_mode = MODE_MANUAL;
        man_state = MAN_INIT;
        return;
    }

    if (isButtonLongPressed(BTN_IDX_1) && b1_long_lock == 0) {
        b1_long_lock = 1;
        show_dht_flag = 0;
        system_mode = MODE_TUNING;
        tun_state = TUN_INIT;
        return;
    }

    if (isButtonLongPressed(BTN_IDX_2) && b2_long_lock == 0) {
        b2_long_lock = 1;
        show_dht_flag = 0;
        system_mode = MODE_MANUAL;
        man_state = MAN_FLASH_AMBER;
        traffic_set(1, LIGHT_AMBER);
        traffic_set(2, LIGHT_AMBER);
        setTimer(TIMER_BLINK, 500);
        return;
    }

    if (isButtonPressed(BTN_IDX_3)) {
        trigger_dht_display();
    }

    switch (auto_state) {
        case AUTO_INIT:
            if (time_red != (time_green + time_amber)) {
                time_red = time_green + time_amber;
            }
            traffic_set(1, LIGHT_RED);
            traffic_set(2, LIGHT_GREEN);
            counter_road1 = time_red;
            counter_road2 = time_green;
            setTimer(TIMER_AUTO, (uint32_t)time_green * 1000);
            setTimer(TIMER_1S, 1000);
            auto_state = AUTO_RED1_GREEN2;
            break;

        case AUTO_RED1_GREEN2:
            if (isTimerExpired(TIMER_1S)) {
                if (counter_road1 > 0) {
                    counter_road1--;
                }
                if (counter_road2 > 0) {
                    counter_road2--;
                }
                setTimer(TIMER_1S, 1000);
            }
            if (isTimerExpired(TIMER_AUTO)) {
                traffic_set(1, LIGHT_RED);
                traffic_set(2, LIGHT_AMBER);
                counter_road1 = time_amber;
                counter_road2 = time_amber;
                setTimer(TIMER_AUTO, (uint32_t)time_amber * 1000);
                setTimer(TIMER_1S, 1000);
                auto_state = AUTO_RED1_AMBER2;
            }
            break;

        case AUTO_RED1_AMBER2:
            if (isTimerExpired(TIMER_1S)) {
                if (counter_road1 > 0) {
                    counter_road1--;
                }
                if (counter_road2 > 0) {
                    counter_road2--;
                }
                setTimer(TIMER_1S, 1000);
            }
            if (isTimerExpired(TIMER_AUTO)) {
                traffic_set(1, LIGHT_GREEN);
                traffic_set(2, LIGHT_RED);
                counter_road1 = time_green;
                counter_road2 = time_red;
                setTimer(TIMER_AUTO, (uint32_t)time_green * 1000);
                setTimer(TIMER_1S, 1000);
                auto_state = AUTO_GREEN1_RED2;
            }
            break;

        case AUTO_GREEN1_RED2:
            if (isTimerExpired(TIMER_1S)) {
                if (counter_road1 > 0) {
                    counter_road1--;
                }
                if (counter_road2 > 0) {
                    counter_road2--;
                }
                setTimer(TIMER_1S, 1000);
            }
            if (isTimerExpired(TIMER_AUTO)) {
                traffic_set(1, LIGHT_AMBER);
                traffic_set(2, LIGHT_RED);
                counter_road1 = time_amber;
                counter_road2 = time_amber;
                setTimer(TIMER_AUTO, (uint32_t)time_amber * 1000);
                setTimer(TIMER_1S, 1000);
                auto_state = AUTO_AMBER1_RED2;
            }
            break;

        case AUTO_AMBER1_RED2:
            if (isTimerExpired(TIMER_1S)) {
                if (counter_road1 > 0) {
                    counter_road1--;
                }
                if (counter_road2 > 0) {
                    counter_road2--;
                }
                setTimer(TIMER_1S, 1000);
            }
            if (isTimerExpired(TIMER_AUTO)) {
                traffic_set(1, LIGHT_RED);
                traffic_set(2, LIGHT_GREEN);
                counter_road1 = time_red;
                counter_road2 = time_green;
                setTimer(TIMER_AUTO, (uint32_t)time_green * 1000);
                setTimer(TIMER_1S, 1000);
                auto_state = AUTO_RED1_GREEN2;
            }
            break;

        default:
            auto_state = AUTO_INIT;
            break;
    }
}
