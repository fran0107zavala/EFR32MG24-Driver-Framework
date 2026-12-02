/**
 * @file    Gpio_cfg.h
 * @brief   Types and declarations for GPIO pin configuration.
 * @details Defines @ref gpio_channel_cfg_t, which describes a pin (port/pin,
 *          mode and initial value). Concrete instances (e.g. @ref led0) are
 *          defined in @c Gpio_cfg.c, so porting to another board only requires
 *          editing that file.
 *
 * @ingroup MCAL_GPIO
 */
#ifndef GPIO_CFG_H
#define GPIO_CFG_H

#include "sl_device_gpio.h"
#include <stdbool.h>
#include <stdint.h>
#include "sl_clock_manager.h"
#include "em_timer.h"

/**
 * @defgroup MCAL MCAL (Microcontroller Abstraction Layer)
 * @brief    Lowest layer: direct access to the EFR32MG24 peripherals.
 */

/**
 * @defgroup MCAL_GPIO GPIO
 * @ingroup  MCAL
 * @brief    Digital pin configuration and control.
 * @{
 */

/**
 * @brief Configuration of a GPIO channel.
 *
 * Used on its own (e.g. an LED) and embedded in the configuration of other
 * peripherals (UART, I2C, PWM).
 */
typedef struct
{
    const sl_gpio_t *gpio;          /**< Physical pin (port and number), e.g. @c &pa4. */
    sl_gpio_mode_t   mode;          /**< Pin mode: push-pull, input, wired-AND, etc. */
    bool             initial_value; /**< Logic level applied when the pin is configured. */
} gpio_channel_cfg_t;

/** @brief User LED configuration (pin PA4, push-pull, starts off). */
extern const gpio_channel_cfg_t led0;

/** @} */ /* end of MCAL_GPIO */

#endif /* GPIO_CFG_H */
