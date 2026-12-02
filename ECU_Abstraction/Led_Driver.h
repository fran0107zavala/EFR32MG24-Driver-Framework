/**
 * @file    Led_Driver.h
 * @brief   User LED driver.
 * @details Abstracts the board LED on top of the GPIO layer (@ref led0).
 *          Also defines the default parameters of the blink task.
 *
 * @ingroup ECU_LED
 */
#ifndef LED_DRIVER_H
#define LED_DRIVER_H

/**
 * @defgroup ECU_LED LED
 * @ingroup  ECU
 * @brief    User LED control.
 * @{
 */

/** @name Blink task parameters
 *  Can be overridden by defining them before including this file.
 *  @{ */
#ifndef TOOGLE_DELAY_MS
#define TOOGLE_DELAY_MS            (1000U)  /**< LED toggle period in ms. */
#endif

#ifndef BLINK_TASK_STACK_SIZE
#define BLINK_TASK_STACK_SIZE      (configMINIMAL_STACK_SIZE) /**< Task stack size (words). */
#endif

#ifndef BLINK_TASK_PRIO
#define BLINK_TASK_PRIO            (20U)    /**< Blink task priority. */
#endif

#ifndef EXAMPLE_USE_STATIC_ALLOCATION
#define EXAMPLE_USE_STATIC_ALLOCATION  (1U) /**< 1 = tasks use static memory; 0 = dynamic. */
#endif
/** @} */

/** @brief Initializes the LED pin. */
void Led_Init(void);

/** @brief Toggles the LED. */
void Led_Toggle(void);

/** @brief Turns the LED on. */
void Led_on(void);

/** @brief Turns the LED off. */
void Led_off(void);

/** @} */

#endif /* LED_DRIVER_H */
