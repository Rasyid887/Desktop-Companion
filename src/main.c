#include <driver/gpio.h>
#include <freertos/FreeRTOS.h>
#include <freertos/task.h>
#include <stdio.h>
#include "appConfig.h"
#include "sensor/sht31.h"

static void system_startup(void)
{
    printf("=====================================================\n");
    printf("           Leon+Cromwell Desktop Companion           \n");
    printf("=====================================================\n");
}

static void system_failure(esp_err_t ret, const char *message)
{
    if(ret != ESP_OK)
    {
        printf("%s is not connected.\n", message);
    }

    while(1)
    {
        vTaskDelay(pdMS_TO_TICKS(1000));
    }
}

void SHT31_task(void *pvParameters)
{
    float temperature;
    float humidity;

    while(1)
    {
        if(sht31_read(&temperature, &humidity) == ESP_OK)
        {
            printf("Temperature: %.2f C\n", temperature);
            printf("Humidity: %.2f %%\n", humidity);
        }
        else
        {
            printf("Failed to read SHT31!\n");
        }

        vTaskDelay(pdMS_TO_TICKS(2000));
    }
}

void app_main(void)
{
    system_startup();

    i2c_master_bus_handle_t i2c_bus;

    i2c_master_bus_config_t i2c_config = {
        .i2c_port = I2C_NUM_0,
        .sda_io_num = I2C_SDA1_GPIO,
        .scl_io_num = I2C_SCL1_GPIO,
        .clk_source = I2C_CLK_SRC_DEFAULT,
        .glitch_ignore_cnt = 7,
        .flags.enable_internal_pullup = true,
    };

    ESP_ERROR_CHECK(i2c_new_master_bus(&i2c_config, &i2c_bus));

    ESP_ERROR_CHECK(sht31_init(i2c_bus));

    system_failure(sht31_check_connection(), "SHT31");

    xTaskCreate(SHT31_task, "SHT31 Task", 4096, NULL, 5, NULL);
}
