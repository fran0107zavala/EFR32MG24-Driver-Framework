/**
 * @file    Uart_cfg.c
 * @brief   UART configuration instances.
 *
 * @ingroup MCAL_UART
 */
#include "Uart_cfg.h"
#include "efr32mg24b210f1536im48.h"
#include "sl_device_clock.h"
#include "sl_device_gpio.h"
#include <stdbool.h>

/** @brief EUSART0 as UART: TX on PA5, RX on PA6, 115200 baud. */
const uart_channel_cfg_t uart1_cfg =
{
    .tx_pin =
    {
        .gpio = &pa5,
        .mode = SL_GPIO_MODE_PUSH_PULL,
        .initial_value = true
    },
    
    .rx_pin = 
    {
        .gpio = &pa6,
        .mode = SL_GPIO_MODE_INPUT,
        .initial_value = false
    }, 

    .uart = EUSART0,
    .uart_clock = SL_BUS_CLOCK_EUSART0,
    .baudrate = 115200U
};