#include "fsm_tuning.h"

static void apply_tuned_durations(void) {
    if (tun_state == TUN_RED) {
        if (temp_red <= temp_amber) {
            temp_red = temp_amber + 1;
        }
        temp_green = temp_red - temp_amber;
    } else {
        if ((uint16_t)temp_green + (uint16_t)temp_amber > 99) {
            temp_green = 99 - temp_amber;
        }
        temp_red = temp_green + temp_amber;
    }

    time_green = temp_green;
    time_amber = temp_amber;
    time_red = temp_red;
}

void fsm_tuning_run(void) {
    if (isButtonLongPressed(BTN_IDX_1) && b1_long_lock == 0) {
        b1_long_lock = 1;
        system_mode = MODE_AUTO;
        auto_state = AUTO_INIT;
        return;
    }

    if (isButtonLongPressed(BTN_IDX_0) && b0_long_lock == 0) {
        b0_long_lock = 1;
        apply_tuned_durations();
        return;
    }

    if (tun_state == TUN_INIT) {
        temp_green = time_green;
        temp_amber = time_amber;
        temp_red = time_red;
        traffic_set(1, LIGHT_AMBER);
        traffic_set(2, LIGHT_AMBER);
        isButtonPressed(BTN_IDX_0);
        isButtonPressed(BTN_IDX_2);
        isButtonPressed(BTN_IDX_3);
        tun_state = TUN_GREEN;
        return;
    }

    if (isButtonPressed(BTN_IDX_0)) {
        if (tun_state == TUN_GREEN) {
            tun_state = TUN_AMBER;
        } else if (tun_state == TUN_AMBER) {
            tun_state = TUN_RED;
        } else {
            tun_state = TUN_GREEN;
        }
    }

    if (isButtonPressed(BTN_IDX_2)) {
        if (tun_state == TUN_GREEN) {
            temp_green = (temp_green >= 98) ? 1 : (temp_green + 1);
            temp_red = temp_green + temp_amber;
        } else if (tun_state == TUN_AMBER) {
            temp_amber = (temp_amber >= 98) ? 1 : (temp_amber + 1);
            temp_red = temp_green + temp_amber;
        } else {
            temp_red = (temp_red >= 99) ? (temp_amber + 1) : (temp_red + 1);
            temp_green = temp_red - temp_amber;
        }
    }

    if (isButtonPressed(BTN_IDX_3)) {
        if (tun_state == TUN_GREEN) {
            temp_green = (temp_green <= 1) ? 1 : (temp_green - 1);
            temp_red = temp_green + temp_amber;
        } else if (tun_state == TUN_AMBER) {
            temp_amber = (temp_amber <= 1) ? 1 : (temp_amber - 1);
            temp_red = temp_green + temp_amber;
        } else {
            temp_red = (temp_red <= (temp_amber + 1)) ? (temp_amber + 1) : (temp_red - 1);
            temp_green = temp_red - temp_amber;
        }
    }
}
