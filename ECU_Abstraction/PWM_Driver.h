/**
 * @file    PWM_Driver.h
 * @brief   High-level PWM driver.
 * @details Configures a TIMER in PWM mode from a @ref pwm_channel_cfg_t and
 *          allows changing the duty cycle at run time.
 *
 * @ingroup ECU_PWM
 */
#ifndef PWM_DRIVER_H
#define PWM_DRIVER_H

#include "Pwm_cfg.h"
#include "Gpio_ctrl.h"

/**
 * @defgroup ECU_PWM PWM
 * @ingroup  ECU
 * @brief    PWM output with adjustable duty cycle.
 * @{
 */

#define PWM_TASK_STACK_SIZE    256U  /**< PWM task stack size (words). */
#define PWM_TASK_PRIO          2U    /**< PWM task priority. */

/**
 * @brief Initializes and starts the PWM output.
 * @details Computes the TOP value from the timer clock frequency and
 *          @c frequency_hz, configures the channel in PWM mode with the
 *          initial duty from @p cfg, routes the signal to the pin and
 *          enables the timer.
 *
 * @param[in] cfg PWM channel configuration. Must not be @c NULL.
 *
 * @note Pin routing (@c TIMERROUTE[0].CC0ROUTE) and the clock lookup
 *       (@c cmuClock_TIMER0) are fixed to TIMER0 / channel CC0.
 */
void pwm_init(const pwm_channel_cfg_t *cfg);

/**
 * @brief Changes the duty cycle.
 * @details The value is applied on the already configured TOP, without
 *          stopping the timer.
 *
 * @param[in] cfg          PWM channel configuration.
 * @param[in] duty_percent Desired duty cycle in percent (0..100). Values
 *                         above 100 are clamped to 100.
 */
void pwm_set_duty(const pwm_channel_cfg_t *cfg,
                  uint8_t duty_percent);

/**
 * @brief Enables the timer (resumes the PWM signal).
 * @param[in] cfg PWM channel configuration.
 */
void pwm_start(const pwm_channel_cfg_t *cfg);

/**
 * @brief Disables the timer (stops the PWM signal).
 * @param[in] cfg PWM channel configuration.
 */
void pwm_stop(const pwm_channel_cfg_t *cfg);

/** @} */

#endif /* PWM_DRIVER_H */
