#include "driver/gpio.h"
#include <stdbool.h>

#define RELAY_GPIO 18

// Initialize the GPIO used to control the relay
void app_driver_light_init(void)
{
    gpio_config_t io_conf = {
        .pin_bit_mask = 1ULL << RELAY_GPIO,
        .mode = GPIO_MODE_OUTPUT,
        .pull_up_en = 0,
        .pull_down_en = 0,
        .intr_type = GPIO_INTR_DISABLE
    };
    gpio_config(&io_conf);
}

// Set the relay state based on the Matter On/Off command
void app_driver_light_set(bool on)
{
    // For active-low relay (common modules), invert logic:
    // on=true -> level=0 (relay ON), on=false -> level=1 (relay OFF)
    gpio_set_level(RELAY_GPIO, on ? 0 : 1);
}
