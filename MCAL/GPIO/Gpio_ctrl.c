/**
 * @file    Gpio_ctrl.c
 * @brief   GPIO pin control implementation.
 * @details Wraps the SDK @c sl_gpio_* functions. API documentation is in @ref Gpio_ctrl.h.
 *
 * @ingroup MCAL_GPIO
 */
#include "Gpio_cfg.h"
#include "sl_gpio.h"
#include "Gpio_ctrl.h"
#include "sl_clock_manager.h"
#include "em_timer.h"
#include "em_cmu.h"


void gpio_init(const gpio_channel_cfg_t *cfg)
{
    sl_clock_manager_enable_bus_clock(SL_BUS_CLOCK_GPIO);

    sl_gpio_set_pin_mode(
        cfg->gpio,
        cfg->mode,
        cfg->initial_value);
}

void gpio_toggle(const gpio_channel_cfg_t *cfg)
{
    sl_gpio_toggle_pin(cfg->gpio);
}

void gpio_on(const gpio_channel_cfg_t *cfg)
{
    sl_gpio_set_pin(cfg->gpio);
}

void gpio_off(const gpio_channel_cfg_t *cfg)
{
    sl_gpio_clear_pin(cfg->gpio);
}

