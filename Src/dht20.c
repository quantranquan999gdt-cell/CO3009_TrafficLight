#include "dht20.h"

static I2C_HandleTypeDef *dht_i2c = NULL;
static float current_temp = 0.0f;
static float current_hum = 0.0f;
static uint8_t read_phase = 0;

void dht20_init(I2C_HandleTypeDef *hi2c) {
    dht_i2c = hi2c;
    read_phase = 0;
    uint8_t status = 0;
    if (HAL_I2C_Master_Receive(dht_i2c, DHT20_I2C_ADDR, &status, 1, 50) == HAL_OK) {
        if ((status & 0x18) != 0x18) {
            uint8_t init_cmd[3] = {0xBE, 0x08, 0x00};
            HAL_I2C_Master_Transmit(dht_i2c, DHT20_I2C_ADDR, init_cmd, 3, 50);
        }
    }
}

void dht20_read_task(void) {
    if (dht_i2c == NULL) {
        return;
    }

    if (read_phase == 0) {
        uint8_t trigger_cmd[3] = {0xAC, 0x33, 0x00};
        if (HAL_I2C_Master_Transmit(dht_i2c, DHT20_I2C_ADDR, trigger_cmd, 3, 50) == HAL_OK) {
            read_phase = 1;
        }
    } else {
        uint8_t rx_buf[7] = {0};
        if (HAL_I2C_Master_Receive(dht_i2c, DHT20_I2C_ADDR, rx_buf, 7, 50) == HAL_OK) {
            if ((rx_buf[0] & 0x80) == 0) {
                uint32_t raw_hum = ((uint32_t)rx_buf[1] << 12) | ((uint32_t)rx_buf[2] << 4) | ((uint32_t)rx_buf[3] >> 4);
                uint32_t raw_temp = (((uint32_t)rx_buf[3] & 0x0F) << 16) | ((uint32_t)rx_buf[4] << 8) | (uint32_t)rx_buf[5];

                current_hum = ((float)raw_hum * 100.0f) / 1048576.0f;
                current_temp = (((float)raw_temp * 200.0f) / 1048576.0f) - 50.0f;
            }
        }
        read_phase = 0;
    }
}

float dht20_get_temperature(void) {
    return current_temp;
}

float dht20_get_humidity(void) {
    return current_hum;
}
