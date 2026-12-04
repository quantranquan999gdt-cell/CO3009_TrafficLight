#ifndef INC_LCD_H_
#define INC_LCD_H_

#include "main.h"

#define LCD_I2C_ADDR    (0x21 << 1)

void lcd_init(I2C_HandleTypeDef *hi2c);
void lcd_clear(void);
void lcd_set_cursor(uint8_t row, uint8_t col);
void lcd_print_string(const char *str);
void lcd_print_int(int32_t num);
void lcd_print_float_1dec(float val);

#endif
