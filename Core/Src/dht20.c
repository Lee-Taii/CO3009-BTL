#include "dht20.h"

extern I2C_HandleTypeDef hi2c1;

#define DHT20_ADDR          (0x38 << 1)
#define DHT20_CMD_STATUS    0x71
#define DHT20_RESOLUTION    1048576.0f

float dht20_temp = 0.0f;
float dht20_humi = 0.0f;

void DHT20_Init(void) {
    HAL_Delay(100);
    uint8_t status = 0;
    uint8_t cmd = DHT20_CMD_STATUS;
    HAL_I2C_Master_Transmit(&hi2c1, DHT20_ADDR, &cmd, 1, 10);
    HAL_I2C_Master_Receive(&hi2c1, DHT20_ADDR, &status, 1, 10);
}

void DHT20_Read(void) {
    uint8_t trigger[3] = {0xAC, 0x33, 0x00};
    uint8_t data[7] = {0};

    if (HAL_I2C_Master_Transmit(&hi2c1, DHT20_ADDR, trigger, 3, 10) != HAL_OK) return;

    HAL_Delay(80);

    if (HAL_I2C_Master_Receive(&hi2c1, DHT20_ADDR, data, 7, 10) != HAL_OK) return;

    if ((data[0] & 0x80) == 0) {
        uint32_t raw_humi = ((uint32_t)data[1] << 12) | ((uint32_t)data[2] << 4) | (data[3] >> 4);
        uint32_t raw_temp = (((uint32_t)data[3] & 0x0F) << 16) | ((uint32_t)data[4] << 8) | data[5];

        dht20_humi = (raw_humi * 100.0f) / DHT20_RESOLUTION;
        dht20_temp = ((raw_temp * 200.0f) / DHT20_RESOLUTION) - 50.0f;
    }
}
