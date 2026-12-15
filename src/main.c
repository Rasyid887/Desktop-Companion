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
        printf_e("%s is not connected.", message);
    }

    while(1)
    {
        vTaskDelay(pdMS_TO_TICKS(INTERNAL_LOOP_1S));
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
            printf_d("Temperature: %.2f C", temperature);
            printf_d("Humidity: %.2f %%", humidity);
        }
        else
        {
            printf_e("Failed to read SHT31!");
        }

        vTaskDelay(pdMS_TO_TICKS(INTERNAL_LOOP_2S));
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

    SYS_FAILURE_CHECK(sht31_check_connection(i2c_bus), "SHT31");

    xTaskCreate(SHT31_task, "SHT31 Task", 4096, NULL, 5, NULL);
}
