/**
 * @file    Terminal.h
 * @brief   UART command terminal.
 * @details Service that receives text lines over UART, parses them and runs
 *          the matching command (LED, PWM, save to memory, accelerometer
 *          monitor, etc.). Type @c help to list the commands.
 *
 * @ingroup SERVICE_TERMINAL
 */
#ifndef TERMINAL_H
#define TERMINAL_H

#include "Uart_ctrl.h"
#include <stdint.h>

/**
 * @defgroup SERVICE_TERMINAL Terminal
 * @ingroup  SERVICE
 * @brief    Command-line interface over UART.
 * @{
 */

#define UART_TASK_STACK_SIZE 2048U  /**< Terminal task stack size (words). */
#define UART_TASK_PRIO 3U           /**< Terminal task priority. */

/** @brief When @c true, the task periodically prints ADXL345 readings. */
extern bool accel_monitor;

/** @brief Set while the user is typing; pauses the monitor output. */
extern volatile bool terminal_typing;

/** @brief Initializes the UART used by the terminal (@c uart1_cfg). */
void Terminal_Init(void);

/**
 * @brief Sends a text message through the terminal.
 * @param[in] Message @c '\0'-terminated string. Must not be @c NULL.
 */
void Send_Msg(const char *Message);

/**
 * @brief Services terminal input without blocking.
 * @details Must be called periodically. Processes every available byte:
 *          echoes printable characters, supports deletion (backspace/DEL)
 *          and, on Enter, runs the typed command. If the accelerometer
 *          monitor is active, Enter turns it off instead.
 */
void Terminal_Poll(void);

/** @} */

#endif /* TERMINAL_H */
