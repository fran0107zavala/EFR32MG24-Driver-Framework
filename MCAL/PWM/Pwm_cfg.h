/**
 * @file    Pwm_cfg.h
 * @brief   Types and declarations for TIMER-based PWM configuration.
 * @details @ref pwm_channel_cfg_t describes the output pin, the timer, the
 *          capture/compare channel, the frequency and the initial duty cycle.
 *          Instances are defined in @c PWM_cfg.c.
 *
 * @ingroup MCAL_PWM
 */
#ifndef PWM_CFG_H
#define PWM_CFG_H

#include "Gpio_cfg.h"

/**
 * @defgroup MCAL_PWM PWM
 * @ingroup  MCAL
 * @brief    PWM signal generation using the EFR32MG24 TIMER peripherals.
 * @{
 */

/** @brief Configuration of a PWM channel. */
typedef struct
{
    gpio_channel_cfg_t pinPWM;       /**< PWM output pin. */
    sl_bus_clock_t     timer_clock;  /**< Timer bus clock. */
    TIMER_TypeDef     *timer;        /**< Hardware instance, e.g. @c TIMER0. */
    uint8_t            channel;      /**< Timer CC channel (0..2). */
    uint32_t           frequency_hz; /**< PWM carrier frequency in Hz. */
    uint8_t            duty_percent; /**< Initial duty cycle, 0..100 %. */
} pwm_channel_cfg_t;

/** @brief PWM configuration: TIMER0 CC0 on PA0, 1 kHz, 50 % duty. */
extern const pwm_channel_cfg_t pwm_pin;

/** @} */

#endif /* PWM_CFG_H */
