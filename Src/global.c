#include "global.h"
#include "fsm_automatic.h"
#include "fsm_manual.h"
#include "fsm_tuning.h"

uint8_t system_mode = MODE_AUTO;
uint8_t auto_state = AUTO_INIT;
uint8_t man_state = MAN_INIT;
uint8_t tun_state = TUN_INIT;

uint8_t time_red = 11;
uint8_t time_green = 7;
uint8_t time_amber = 4;

uint8_t temp_red = 11;
uint8_t temp_green = 7;
uint8_t temp_amber = 4;

uint8_t counter_road1 = 11;
uint8_t counter_road2 = 7;
uint8_t show_dht_flag = 0;

uint8_t b0_long_lock = 0;
uint8_t b1_long_lock = 0;
uint8_t b2_long_lock = 0;

static uint32_t dht_oneshot_id = 0;

static void hide_dht_display_oneshot(void) {
    show_dht_flag = 0;
    dht_oneshot_id = 0;
}

static void lcd_print_2digits(uint8_t val) {
    if (val > 99) {
        val = 99;
    }
    char buf[3];
    buf[0] = (char)('0' + (val / 10));
    buf[1] = (char)('0' + (val % 10));
    buf[2] = '\0';
    lcd_print_string(buf);
}

static char get_auto_road1_char(void) {
    if (auto_state == AUTO_RED1_GREEN2 || auto_state == AUTO_RED1_AMBER2) {
        return 'R';
    }
    if (auto_state == AUTO_GREEN1_RED2) {
        return 'G';
    }
    if (auto_state == AUTO_AMBER1_RED2) {
        return 'Y';
    }
    return '-';
}

static char get_auto_road2_char(void) {
    if (auto_state == AUTO_GREEN1_RED2 || auto_state == AUTO_AMBER1_RED2) {
        return 'R';
    }
    if (auto_state == AUTO_RED1_GREEN2) {
        return 'G';
    }
    if (auto_state == AUTO_RED1_AMBER2) {
        return 'Y';
    }
    return '-';
}

static char get_man_road1_char(void) {
    if (man_state == MAN_GREEN1_RED2) {
        return 'G';
    }
    if (man_state == MAN_AMBER1_RED2) {
        return 'Y';
    }
    if (man_state == MAN_RED1_GREEN2 || man_state == MAN_RED1_AMBER2) {
        return 'R';
    }
    return 'Y';
}

static char get_man_road2_char(void) {
    if (man_state == MAN_RED1_GREEN2) {
        return 'G';
    }
    if (man_state == MAN_RED1_AMBER2) {
        return 'Y';
    }
    if (man_state == MAN_GREEN1_RED2 || man_state == MAN_AMBER1_RED2) {
        return 'R';
    }
    return 'Y';
}

void global_init(void) {
    system_mode = MODE_AUTO;
    auto_state = AUTO_INIT;
    man_state = MAN_INIT;
    tun_state = TUN_INIT;
    show_dht_flag = 0;
    dht_oneshot_id = 0;
    b0_long_lock = 0;
    b1_long_lock = 0;
    b2_long_lock = 0;

    lcd_set_cursor(0, 0);
    lcd_print_string("    STARTING    ");
    lcd_set_cursor(1, 0);
    lcd_print_string("                ");
}

void trigger_dht_display(void) {
    if (dht_oneshot_id != 0) {
        SCH_Delete_Task(dht_oneshot_id);
        dht_oneshot_id = 0;
    }
    show_dht_flag = 1;
    dht_oneshot_id = SCH_Add_Task(hide_dht_display_oneshot, 600, 0);
}

void fsm_run(void) {
    if (!isButtonLongPressed(BTN_IDX_0)) {
        b0_long_lock = 0;
    }
    if (!isButtonLongPressed(BTN_IDX_1)) {
        b1_long_lock = 0;
    }
    if (!isButtonLongPressed(BTN_IDX_2)) {
        b2_long_lock = 0;
    }

    switch (system_mode) {
        case MODE_AUTO:
            fsm_automatic_run();
            break;
        case MODE_MANUAL:
            fsm_manual_run();
            break;
        case MODE_TUNING:
            fsm_tuning_run();
            break;
        default:
            system_mode = MODE_AUTO;
            auto_state = AUTO_INIT;
            break;
    }
}

void lcd_update_task(void) {
    char c1[2] = {'-', '\0'};
    char c2[2] = {'-', '\0'};

    if (system_mode == MODE_AUTO) {
        if (show_dht_flag == 1) {
            lcd_set_cursor(0, 0);
            lcd_print_string("T : ");
            lcd_print_float_1dec(dht20_get_temperature());
            lcd_print_string(" C     ");

            lcd_set_cursor(1, 0);
            lcd_print_string("H%: ");
            lcd_print_float_1dec(dht20_get_humidity());
            lcd_print_string(" %     ");
        } else {
            c1[0] = get_auto_road1_char();
            c2[0] = get_auto_road2_char();

            lcd_set_cursor(0, 0);
            lcd_print_string(c1);
            lcd_print_2digits(counter_road1);
            lcd_print_string(" B1pTunB3 T/H");

            lcd_set_cursor(1, 0);
            lcd_print_string(c2);
            lcd_print_2digits(counter_road2);
            lcd_print_string(" B0pManB2pYel");
        }
    } else if (system_mode == MODE_MANUAL) {
        if (man_state == MAN_FLASH_AMBER) {
            lcd_set_cursor(0, 0);
            lcd_print_string("Y--             ");
            lcd_set_cursor(1, 0);
            lcd_print_string("Y-- B2p AUTO    ");
        } else {
            c1[0] = get_man_road1_char();
            c2[0] = get_man_road2_char();

            lcd_set_cursor(0, 0);
            lcd_print_string(c1);
            lcd_print_string("-- B0  Switch  ");

            lcd_set_cursor(1, 0);
            lcd_print_string(c2);
            lcd_print_string("-- B0p AUTO    ");
        }
    } else if (system_mode == MODE_TUNING) {
        char sel = 'G';
        if (tun_state == TUN_AMBER) {
            sel = 'Y';
        } else if (tun_state == TUN_RED) {
            sel = 'R';
        }
        c1[0] = sel;

        lcd_set_cursor(0, 0);
        lcd_print_string("G");
        lcd_print_2digits(temp_green);
        lcd_print_string(" Y");
        lcd_print_2digits(temp_amber);
        lcd_print_string("  B3 -   ");

        lcd_set_cursor(1, 0);
        lcd_print_string("R");
        lcd_print_2digits(temp_red);
        lcd_print_string("[");
        lcd_print_string(c1);
        lcd_print_string("] B0pSetB2+");
    }
}
