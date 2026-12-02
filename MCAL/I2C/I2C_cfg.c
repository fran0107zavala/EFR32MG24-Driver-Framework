/**
 * @file    I2C_cfg.c
 * @brief   I2C peripheral configuration instances.
 *
 * @ingroup MCAL_I2C
 */
#include "I2C_cfg.h"
#include "efr32mg24b210f1536im48.h"
#include "sl_device_clock.h"
#include <stdbool.h>

/** @brief I2C0 on PB4 (SCL) and PB5 (SDA) at 100 kHz, with pull-up. */
const i2c_channel_cfg_t i2c0_cfg =
{
    .scl_pin = 
    {
        .gpio = &pb4,
        .mode = SL_GPIO_MODE_WIRED_AND_PULLUP,
        .initial_value = true
    },

    .sda_pin = 
    {
        .gpio = &pb5,
        .mode = SL_GPIO_MODE_WIRED_AND_PULLUP,
        .initial_value = true
    },
    
    .i2c = I2C0,
    .i2c_clock = SL_BUS_CLOCK_I2C0,
    .frequency = 100000
};