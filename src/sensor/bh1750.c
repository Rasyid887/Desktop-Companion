#include <freertos/FreeRTOS.h>
#include <freertos/task.h>
#include <stdint.h>
#include <sensor/bh1750.h>

#define BH1750_ADDRESS 0x23
#define BH1750_MEASURE_CMD 0x20
#define BH1750_MEASURE_TIME 180

/*
 * Initialize BH1750 sensor.
 */
static i2c_master_dev_handle_t bh1750_handle;

esp_err_t bh1750_init(i2c_master_bus_handle_t bus)
{
    i2c_device_config_t dev_config = {
        .dev_addr_length = I2C_ADDR_BIT_LEN_7,
        .device_address = BH1750_ADDRESS,
        .scl_speed_hz = 100000,
    };

    return i2c_master_bus_add_device(bus, &dev_config, &bh1750_handle);
}

/*
 * Check connection BH1750 sensor.
 */
esp_err_t bh1750_check_connection(i2c_master_bus_handle_t bus)
{
    return i2c_master_probe(bus, BH1750_ADDRESS, 100);
}

/*
 * Read data from BH1750 sensor.
 */
esp_err_t bh1750_read(float *lux_intensity)
{
    uint8_t command = BH1750_MEASURE_CMD;

    uint8_t data[2];

    // Validate sensor output
    if(lux_intensity == NULL)
    {
        return ESP_ERR_INVALID_ARG;
    }

    // Request a measurement
    esp_err_t ret = i2c_master_transmit(
        bh1750_handle,
        &command,
        1,
        100
    );

    if(ret != ESP_OK)
    {
        return ret;
    }

    vTaskDelay(pdMS_TO_TICKS(BH1750_MEASURE_TIME));

    // Read from bh1750
    ret = i2c_master_receive(
        bh1750_handle,
        data,
        sizeof(data),
        100
    );

    if(ret != ESP_OK)
    {
        return ret;
    }

    // Convert BH1750 raw data
    uint16_t raw_lux_intensity = ((uint16_t)data[0] << 8 | data[1]);

    *lux_intensity = (float)raw_lux_intensity / 1.2f;

    return ESP_OK;
}
