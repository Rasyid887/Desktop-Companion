#ifndef APP_CONFIG_H
#define APP_CONFIG_H

// Application information
#define APP_NAME "Leon+Cromwell Desktop Companion"
#define APP_VERSION "1.0.0"

// Hardware configuration
#define LED_GPIO GPIO_NUM_2
#define I2C_SDA1_GPIO GPIO_NUM_21
#define I2C_SCL1_GPIO GPIO_NUM_22

// Device behaviour configuration
#define DEBUG_MODE 0
#define INTERNAL_LOOP_1S 1000
#define INTERNAL_LOOP_2S 2000
#define INTERNAL_LOOP_3S 3000
#define printf_d(format, ...) printf("[DEBUG] " format "\n", ##__VA_ARGS__)
#define printf_e(format, ...) printf("[ERROR] " format "\n", ##__VA_ARGS__)

// Function
#define SYS_FAILURE_CHECK(ret, message) \
    do { \
        if((ret) != ESP_OK)\
        { \
            system_failure((ret), (message)); \
        } \
    } while(0)

#endif
