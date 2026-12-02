/**
 * @file    Gpio_ctrl.h
 * @brief   GPIO pin control API.
 * @details Functions to initialize and drive a pin described by a
 *          @ref gpio_channel_cfg_t. Thin wrapper over the Silicon Labs
 *          @c sl_gpio driver.
 *
 * @ingroup MCAL_GPIO
 */
#ifndef GPIO_CTRL_H
#define GPIO_CTRL_H

#include "Gpio_cfg.h"

/**
 * @addtogroup MCAL_GPIO
 * @{
 */

/**
 * @brief Initializes a GPIO pin.
 * @details Enables the GPIO bus clock and sets the pin mode and initial value
 *          according to @p cfg.
 *
 * @param[in] cfg Pin configuration. Must not be @c NULL.
 */
void gpio_init(const gpio_channel_cfg_t *cfg);

/**
 * @brief Toggles the pin's logic level.
 * @param[in] cfg Pin configuration (already initialized with @ref gpio_init).
 */
void gpio_toggle(const gpio_channel_cfg_t *cfg);

/**
 * @brief Drives the pin high.
 * @param[in] cfg Pin configuration (already initialized with @ref gpio_init).
 */
void gpio_on(const gpio_channel_cfg_t *cfg);

/**
 * @brief Drives the pin low.
 * @param[in] cfg Pin configuration (already initialized with @ref gpio_init).
 */
void gpio_off(const gpio_channel_cfg_t *cfg);

/** @} */

#endif /* GPIO_CTRL_H */
