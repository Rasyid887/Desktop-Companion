#ifndef BH1750_H
#define BH1750_H

#include <driver/i2c_master.h>
#include <esp_err.h>

esp_err_t bh1750_init(i2c_master_bus_handle_t bus);
esp_err_t bh1750_check_connection(i2c_master_bus_handle_t bus);
esp_err_t bh1750_read(float *lux_intensity);

#endif
