/**
 * @file    Uart_ctrl.h
 * @brief   UART transmit and receive API.
 * @details Send and read functions are blocking (polling on the EUSART
 *          flags). For non-blocking reception, call @ref uart_available first.
 *
 * @ingroup MCAL_UART
 */
#ifndef UART_CTRL_H
#define UART_CTRL_H

#include "Uart_cfg.h"
#include "Gpio_ctrl.h"

/**
 * @addtogroup MCAL_UART
 * @{
 */

/**
 * @brief Initializes the UART.
 * @details Enables the clocks, configures the TX/RX pins, routes the EUSART
 *          to those pins (@c GPIO->EUSARTROUTE[0]) and applies the baud rate.
 *
 * @param[in] cfg Channel configuration. Must not be @c NULL.
 *
 * @note Interrupt-driven reception (circular buffer and
 *       @c EUSART0_RX_IRQHandler) is implemented but disabled in
 *       @ref uart_init; reading is currently done by polling.
 */
void uart_init(const uart_channel_cfg_t *cfg);

/**
 * @brief Sends one byte.
 * @details Blocks until there is room in the transmit FIFO.
 *
 * @param[in] cfg  Channel configuration.
 * @param[in] data Byte to transmit.
 */
void uart_send_byte(const uart_channel_cfg_t *cfg, uint8_t data);

/**
 * @brief Reads one received byte.
 * @details Blocks until data is available in the receive FIFO.
 *
 * @param[in] cfg Channel configuration.
 * @return Received byte.
 *
 * @warning Blocks forever if no data arrives. Call @ref uart_available
 *          first to avoid this.
 */
uint8_t uart_read_byte(const uart_channel_cfg_t *cfg);

/**
 * @brief Tells whether received data is pending.
 *
 * @param[in] cfg Channel configuration.
 * @retval true  At least one byte is in the receive FIFO.
 * @retval false No data available.
 */
bool uart_available(const uart_channel_cfg_t *cfg);

/**
 * @brief Sends a @c '\0'-terminated string.
 * @details The terminator is not transmitted. Blocks until all bytes are sent.
 *
 * @param[in] cfg Channel configuration.
 * @param[in] str String to send. Must not be @c NULL.
 */
void uart_send_string(const uart_channel_cfg_t *cfg, const char *str);

/** @} */

#endif /* UART_CTRL_H */
