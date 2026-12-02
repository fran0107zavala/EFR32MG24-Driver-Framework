/**
 * @file    task_app.h
 * @brief   Application tasks.
 *
 * @ingroup APP
 */
#ifndef TASK_APP_H
#define TASK_APP_H

#include <stdint.h>

#include "FreeRTOS.h"
#include "task.h"
#include "Led_Driver.h"
#include "Gpio_ctrl.h"
#include "Pwm_Driver.h"
#include "Terminal.h"
#include <stdbool.h>

/**
 * @defgroup APP Application
 * @brief    FreeRTOS tasks that make up the application.
 * @{
 */

/** @brief Enables automatic LED blinking; the @c led_on / @c led_off commands disable it. */
extern volatile bool g_blink_enabled;

/**
 * @brief Task that blinks the LED.
 * @param[in] arg Unused.
 */
void blink_task(void *arg);

/**
 * @brief Demo task that cycles the PWM duty through 10, 50 and 90 %.
 * @param[in] arg Unused.
 */
void pwm_task(void *arg);

/**
 * @brief Main task: initializes peripherals, restores saved data and serves the terminal.
 * @param[in] arg Unused.
 */
void Terminal_task(void *arg);

/** @} */

#endif /* TASK_APP_H */
