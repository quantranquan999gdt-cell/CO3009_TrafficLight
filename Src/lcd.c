#include "lcd.h"

static I2C_HandleTypeDef *lcd_i2c = NULL;

static void lcd_write_byte(uint8_t val, uint8_t mode) {
    if (lcd_i2c == NULL) {
        return;
    }
    uint8_t high_nibble = val & 0xF0;
    uint8_t low_nibble = (val << 4) & 0xF0;
    uint8_t buf[4];

    buf[0] = high_nibble | mode | 0x0C;
    buf[1] = high_nibble | mode | 0x08;
    buf[2] = low_nibble | mode | 0x0C;
    buf[3] = low_nibble | mode | 0x08;

    HAL_I2C_Master_Transmit(lcd_i2c, LCD_I2C_ADDR, buf, 4, 20);
}

static void lcd_send_cmd(uint8_t cmd) {
    lcd_write_byte(cmd, 0x00);
}

static void lcd_send_data(uint8_t data) {
    lcd_write_byte(data, 0x01);
}

void lcd_init(I2C_HandleTypeDef *hi2c) {
    lcd_i2c = hi2c;
    HAL_Delay(50);
    lcd_send_cmd(0x30);
    HAL_Delay(5);
    lcd_send_cmd(0x30);
    HAL_Delay(1);
    lcd_send_cmd(0x30);
    HAL_Delay(10);
    lcd_send_cmd(0x20);
    HAL_Delay(10);

    lcd_send_cmd(0x28);
    lcd_send_cmd(0x08);
    lcd_send_cmd(0x01);
    HAL_Delay(2);
    lcd_send_cmd(0x06);
    lcd_send_cmd(0x0C);
}

void lcd_clear(void) {
    lcd_send_cmd(0x01);
}

void lcd_set_cursor(uint8_t row, uint8_t col) {
    uint8_t addr = (row == 0) ? (0x80 + col) : (0xC0 + col);
    lcd_send_cmd(addr);
}

void lcd_print_string(const char *str) {
    while (*str) {
        lcd_send_data((uint8_t)(*str++));
    }
}

void lcd_print_int(int32_t num) {
    char buf[12];
    int idx = 0;
    if (num < 0) {
        lcd_send_data('-');
        num = -num;
    }
    if (num == 0) {
        lcd_send_data('0');
        return;
    }
    while (num > 0 && idx < 11) {
        buf[idx++] = (char)('0' + (num % 10));
        num /= 10;
    }
    while (idx > 0) {
        lcd_send_data((uint8_t)buf[--idx]);
    }
}

void lcd_print_float_1dec(float val) {
    if (val < 0.0f) {
        lcd_send_data('-');
        val = -val;
    }
    int32_t scaled = (int32_t)(val * 10.0f + 0.5f);
    lcd_print_int(scaled / 10);
    lcd_send_data('.');
    lcd_print_int(scaled % 10);
}
