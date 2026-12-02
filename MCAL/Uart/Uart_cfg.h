/**
 * @file    Uart_cfg.h
 * @brief   Types and declarations for UART (EUSART) configuration.
 * @details @ref uart_channel_cfg_t groups the TX/RX pins, EUSART instance,
 *          bus clock and baud rate. Instances are defined in @c Uart_cfg.c.
 *
 * @ingroup MCAL_UART
 */
#ifndef UART_CFG_H
#define UART_CFG_H

#include "Gpio_cfg.h"
#include "efr32mg24_eusart.h"

/**
 * @defgroup MCAL_UART UART
 * @ingroup  MCAL
 * @brief    Asynchronous serial communication using the EUSART in UART mode.
 * @{
 */

/** @brief Configuration of a UART channel. */
typedef struct
{
    gpio_channel_cfg_t tx_pin;      /**< TX pin (push-pull output). */
    gpio_channel_cfg_t rx_pin;      /**< RX pin (input). */

    sl_bus_clock_t     uart_clock;  /**< Bus clock of the EUSART instance. */
    EUSART_TypeDef    *uart;        /**< Hardware instance, e.g. @c EUSART0. */

    uint32_t           baudrate;    /**< Baud rate (e.g. 115200). */
} uart_channel_cfg_t;

/** @brief UART1 configuration on EUSART0: TX=PA5, RX=PA6, 115200 baud. */
extern const uart_channel_cfg_t uart1_cfg;

/** @} */

#endif /* UART_CFG_H */
