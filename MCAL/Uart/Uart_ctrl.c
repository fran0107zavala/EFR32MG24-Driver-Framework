/**
 * @file    Uart_ctrl.c
 * @brief   UART implementation on top of the EUSART.
 * @details Polling send and read. Includes a circular receive buffer and its ISR, currently not enabled. API documentation is in @ref Uart_ctrl.h.
 *
 * @ingroup MCAL_UART
 */
#include "Uart_ctrl.h"
#include "efr32mg24_eusart.h"
#include "efr32mg24_gpio.h"
#include "efr32mg24b210f1536im48.h"
#include "em_cmu.h"
#include "Gpio_ctrl.h"
#include "Led_Driver.h"
#include "core_cm33.h"
#include "sl_device_clock.h"
#include "em_eusart.h"

/** @brief Size of the circular receive buffer, in bytes. */
#define RX_BUFFER_SIZE 128

/** @brief Circular receive buffer, written by the ISR. */
static volatile uint8_t rx_buffer[RX_BUFFER_SIZE];
/** @brief Write index of the buffer (advanced by the ISR). */
static volatile uint16_t rx_head = 0;
/** @brief Read index of the buffer (would be advanced by the consumer). */
static volatile uint16_t rx_tail = 0;

/** @brief Receive flag (reserved for interrupt-driven use). */
volatile bool uart_rx_flag = false;

void uart_init(const uart_channel_cfg_t *cfg)
{
    /* 1. Clocks: always first */
    sl_clock_manager_enable_bus_clock(SL_BUS_CLOCK_GPIO);
    sl_clock_manager_enable_bus_clock(cfg->uart_clock);   /* SL_BUS_CLOCK_EUSART0 */
    
    /* 2. Pins */
    gpio_init(&cfg->tx_pin);
    gpio_init(&cfg->rx_pin);
    
    /* 3. Route EUSART0 to the pins (uses the port/pin from cfg, no hard-coded values) */
    GPIO->EUSARTROUTE[0].TXROUTE =
          ((uint32_t)cfg->tx_pin.gpio->port << _GPIO_EUSART_TXROUTE_PORT_SHIFT)
        | ((uint32_t)cfg->tx_pin.gpio->pin  << _GPIO_EUSART_TXROUTE_PIN_SHIFT);
    GPIO->EUSARTROUTE[0].RXROUTE =
          ((uint32_t)cfg->rx_pin.gpio->port << _GPIO_EUSART_RXROUTE_PORT_SHIFT)
        | ((uint32_t)cfg->rx_pin.gpio->pin  << _GPIO_EUSART_RXROUTE_PIN_SHIFT);
    GPIO->EUSARTROUTE[0].ROUTEEN = GPIO_EUSART_ROUTEEN_TXPEN | GPIO_EUSART_ROUTEEN_RXPEN;
    
    /* 4. UART configuration */
    EUSART_UartInit_TypeDef init = EUSART_UART_INIT_DEFAULT_HF;
    init.baudrate = cfg->baudrate;
    EUSART_UartInitHf(cfg->uart, &init);

    /* 5. Interrupts */
    /*cfg->uart->IEN_SET = EUSART_IEN_RXFL;

    NVIC_ClearPendingIRQ(EUSART0_RX_IRQn);
    NVIC_EnableIRQ(EUSART0_RX_IRQn);*/
}

/**
 * @brief EUSART0 receive ISR.
 * @details Stores the received byte in the circular buffer. If the buffer is
 *          full, the byte is dropped.
 *
 * @note Only runs if the RX interrupt is enabled in @ref uart_init
 *       (code currently commented out).
 */
void EUSART0_RX_IRQHandler(void)
{
    uint16_t next;
    uint8_t data;

    data = (uint8_t)EUSART0->RXDATA;

    next = (rx_head + 1) % RX_BUFFER_SIZE;

    if (next != rx_tail)
    {
        rx_buffer[rx_head] = data;
        rx_head = next;
    }
}

void uart_send_byte(const uart_channel_cfg_t *cfg, uint8_t data)
{
    while (!(cfg->uart->STATUS & EUSART_STATUS_TXFL)) { }
    cfg->uart->TXDATA = data;
}


uint8_t uart_read_byte(const uart_channel_cfg_t *cfg)
{
    while (!(cfg->uart->STATUS & EUSART_STATUS_RXFL))
    {
    }

    return (uint8_t)cfg->uart->RXDATA;
}

bool uart_available(const uart_channel_cfg_t *cfg)
{
    return (cfg->uart->STATUS & EUSART_STATUS_RXFL);
}

void uart_send_string(const uart_channel_cfg_t *cfg, const char *str)
{
    while (*str != '\0')
    {
        uart_send_byte(cfg, *str++);
    }
}






