/**
 * @file    Led_Driver.c
 * @brief   User LED driver implementation.
 * @details Delegates to the GPIO layer using @ref led0. API documentation is in @ref Led_Driver.h.
 *
 * @ingroup ECU_LED
 */
#include "Led_Driver.h"
#include "Gpio_cfg.h"
#include "Gpio_ctrl.h"


void Led_Init()
{
    gpio_init(&led0);
}

void Led_Toggle()
{
    gpio_toggle(&led0);
}

void Led_on(void)
{
    gpio_on(&led0);
}

void Led_off(void)
{
    gpio_off(&led0);
}