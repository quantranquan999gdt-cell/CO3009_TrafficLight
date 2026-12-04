#ifndef INC_DHT20_H_
#define INC_DHT20_H_

#include "main.h"

#define DHT20_I2C_ADDR  (0x38 << 1)

void dht20_init(I2C_HandleTypeDef *hi2c);
void dht20_read_task(void);
float dht20_get_temperature(void);
float dht20_get_humidity(void);

#endif
