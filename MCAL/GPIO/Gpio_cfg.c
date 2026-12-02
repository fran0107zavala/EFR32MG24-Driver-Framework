/**
 * @file    Gpio_cfg.c
 * @brief   GPIO pin configuration instances.
 * @details Physical pins are assigned to board functions here. To port to another board, edit this file.
 *
 * @ingroup MCAL_GPIO
 */
#include "Gpio_cfg.h"
#include "efr32mg24b210f1536im48.h"
#include "sl_device_clock.h"
#include "sl_device_gpio.h"
#include <stdbool.h>

/** @brief User LED on PA4 (push-pull, starts off). */
const gpio_channel_cfg_t led0 =
{
    .gpio = &pa4,
    .mode = SL_GPIO_MODE_PUSH_PULL,
    .initial_value = false
};





