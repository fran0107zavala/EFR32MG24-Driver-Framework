/**
 * @file    PWM_cfg.c
 * @brief   PWM channel configuration instances.
 *
 * @ingroup MCAL_PWM
 */
#include "Pwm_cfg.h"

/** @brief PWM on PA0 using TIMER0 channel 0, 1 kHz, 50 % initial duty. */
const pwm_channel_cfg_t pwm_pin =
{
    .pinPWM =
    {
        .gpio = &pa0,
        .mode = SL_GPIO_MODE_PUSH_PULL,
        .initial_value = false
    },

    .timer_clock = SL_BUS_CLOCK_TIMER0,
    .timer = TIMER0,
    .channel = 0,
    .frequency_hz = 1000U,
    .duty_percent = 50U
};