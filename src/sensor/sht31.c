#include <freertos/FreeRTOS.h>
#include <freertos/task.h>
#include <stdint.h>
#include "sensor/sht31.h"

#define SHT31_ADDRESS 0x44
#define SHT31_MEASURE_CMD_1 0x24
#define SHT31_MEASURE_CMD_2 0x00

/*
 * Calculate CRC-8 used by SHT31 to detect data transmission errors.
 * Initialize CRC-8 to 0xFF (based on datasheet), then process each input byte using XOR.
 * Initialize polynomial to 0x31 (based on datasheet), then process each bit using left shift and polynomial. 
 * CRC-8 stand for Cyclic Redudancy Check. 
 * It is an 8-bit error detenction mechanism that helps ESP verify the integrity of data received from SHT31. 
 */
static uint8_t sht31_crc8(const uint8_t *data, uint8_t len)
{
    uint8_t crc = 0xFF;

    for(uint8_t i = 0; i < len; i++)
    {
        crc ^= data[i];

        for(uint8_t bit = 0; bit < 8; bit++)
        {
            if(crc & 0x80)
            {
                crc = (crc << 1) ^ 0x31;
            }
            else
            {
                crc <<= 1;
            }
        }
    }

    return crc;
}

/*
 * Initialize SHT31 sensor.
 */
static i2c_master_dev_handle_t sht31_handle;

esp_err_t sht31_init(i2c_master_bus_handle_t bus)
{
    i2c_device_config_t dev_config = {
        .dev_addr_length = I2C_ADDR_BIT_LEN_7,
        .device_address = SHT31_ADDRESS,
        .scl_speed_hz = 100000,
    };

    return i2c_master_bus_add_device(bus, &dev_config, &sht31_handle);
}

/*
 * Check connection SHT31 sensor.
 */
esp_err_t sht31_check_connection(void)
{
    uint8_t command[2] = {
        SHT31_MEASURE_CMD_1,
        SHT31_MEASURE_CMD_2,
    };

    uint8_t data[6];
    
    // Request a measurement
    esp_err_t ret = i2c_master_transmit(
        sht31_handle,
        command,
        sizeof(command),
        100
    );

    if(ret != ESP_OK)
    {
        return ret;
    }

    vTaskDelay(pdMS_TO_TICKS(20));

    // Read from SHT31
    ret = i2c_master_receive(
        sht31_handle,
        data,
        sizeof(data),
        100
    );

    if(ret != ESP_OK)
    {
        return ret;
    }

    return ESP_OK;
}

/*
 * Read data from SHT31 sensor.
 */
esp_err_t sht31_read(float *temperature, float *humidity)
{
    // Validate sensor output
    if(temperature == NULL || humidity == NULL)
    {
        return ESP_ERR_INVALID_ARG;
    }

    // Validate sensor connection
    /*esp_err_t ret = sht31_check_connection();

    if(ret != ESP_OK)
    {
        return ret;
    }*/

    uint8_t command[2] = {
        SHT31_MEASURE_CMD_1,
        SHT31_MEASURE_CMD_2,
    };

    uint8_t data[6];

    // Request a measurement
    esp_err_t ret = i2c_master_transmit(
        sht31_handle,
        command,
        sizeof(command),
        100
    );

    if(ret != ESP_OK)
    {
        return ret;
    }

    vTaskDelay(pdMS_TO_TICKS(20));

    // Read from SHT31
    ret = i2c_master_receive(
        sht31_handle,
        data,
        sizeof(data),
        100
    );

    if(ret != ESP_OK)
    {
        return ret;
    }

    // Validate CRC
    if(sht31_crc8(&data[0], 2) != data[2] || sht31_crc8(&data[3], 2) != data[5])
    {
        return ESP_ERR_INVALID_CRC;
    }

    // Convert SHT31 raw data
    uint16_t raw_temperature = (data[0] << 8 | data[1]);
    uint16_t raw_humidity = (data[3] << 8 | data[4]);

    *temperature = -45.0f + (175.0f * raw_temperature / 65535.0f);
    *humidity = 100.0f * raw_humidity / 65535.0f;

    return ESP_OK;
}
