#ifndef SHT31_H
#define SHT31_H

#include <driver/i2c_master.h>
#include <esp_err.h>

esp_err_t sht31_init(i2c_master_bus_handle_t bus);
esp_err_t sht31_check_connection(i2c_master_bus_handle_t bus);
esp_err_t sht31_read(float *temperature, float *humidity);

#endif
