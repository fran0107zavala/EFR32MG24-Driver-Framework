/**
 * @file    I2C_cfg.h
 * @brief   Types and declarations for I2C peripheral configuration.
 * @details @ref i2c_channel_cfg_t groups the pins, hardware instance, bus
 *          clock and speed. Instances are defined in @c I2C_cfg.c.
 *
 * @ingroup MCAL_I2C
 */
#ifndef I2C_CFG_H
#define I2C_CFG_H

#include "Gpio_ctrl.h"
#include "sl_device_peripheral.h"
#include "Gpio_cfg.h"

/**
 * @defgroup MCAL_I2C I2C
 * @ingroup  MCAL
 * @brief    I2C master communication (register read/write).
 * @{
 */

/** @brief Configuration of an I2C channel. */
typedef struct
{
    gpio_channel_cfg_t scl_pin;   /**< SCL pin (clock). Wired-AND with pull-up. */
    gpio_channel_cfg_t sda_pin;   /**< SDA pin (data). Wired-AND with pull-up. */

    I2C_TypeDef     *i2c;         /**< Hardware instance, e.g. @c I2C0. */
    sl_bus_clock_t   i2c_clock;   /**< Bus clock of the instance. */

    uint32_t         frequency;   /**< Bus frequency in Hz (e.g. 100000). */
} i2c_channel_cfg_t;

/** @brief I2C0 configuration: SCL=PB4, SDA=PB5, 100 kHz. */
extern const i2c_channel_cfg_t i2c0_cfg;

/** @} */

#endif /* I2C_CFG_H */
