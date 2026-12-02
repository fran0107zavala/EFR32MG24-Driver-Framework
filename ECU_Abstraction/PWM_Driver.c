/**
 * @file    PWM_Driver.c
 * @brief   TIMER-based PWM driver implementation.
 * @details API documentation is in @ref PWM_Driver.h.
 *
 * @ingroup ECU_PWM
 */
#include "PWM_Driver.h"
#include "em_timer.h"
#include "em_cmu.h"

void pwm_init(const pwm_channel_cfg_t *cfg)
{
    uint32_t timer_clk;
    uint32_t top;
    uint32_t compare;

    timer_clk = CMU_ClockFreqGet(cmuClock_TIMER0);

    top = timer_clk / cfg->frequency_hz;

    compare = (top * cfg->duty_percent) / 100U;

    TIMER_Init_TypeDef timer_init = TIMER_INIT_DEFAULT;
    TIMER_InitCC_TypeDef cc_init = TIMER_INITCC_DEFAULT;

    sl_clock_manager_enable_bus_clock(cfg->timer_clock);

    gpio_init(&cfg->pinPWM);

    /* Do not start yet */
    timer_init.enable = false;

    TIMER_Init(cfg->timer, &timer_init);

    cc_init.mode = timerCCModePWM;

    TIMER_InitCC(
        cfg->timer,
        cfg->channel,
        &cc_init
    );

    GPIO->TIMERROUTE[0].CC0ROUTE =
        (cfg->pinPWM.gpio->port << _GPIO_TIMER_CC0ROUTE_PORT_SHIFT)
      | (cfg->pinPWM.gpio->pin  << _GPIO_TIMER_CC0ROUTE_PIN_SHIFT);

    GPIO->TIMERROUTE[0].ROUTEEN |= GPIO_TIMER_ROUTEEN_CC0PEN;

    /* Temporary test values */
    TIMER_TopSet(cfg->timer, top);

    TIMER_CompareSet(
        cfg->timer,
        cfg->channel,
        compare
    );

    /* Start PWM */
    TIMER_Enable(cfg->timer, true);
}



void pwm_start(const pwm_channel_cfg_t *cfg)
{
    TIMER_Enable(cfg->timer, true);
}

void pwm_stop(const pwm_channel_cfg_t *cfg)
{
    TIMER_Enable(cfg->timer, false);
}

void pwm_set_duty(const pwm_channel_cfg_t *cfg, uint8_t duty_percent)
{
    uint32_t compare;

    if (duty_percent > 100U)
    {
        duty_percent = 100U;
    }

    compare = (cfg->timer->TOP * duty_percent) / 100U;

    TIMER_CompareSet(
        cfg->timer,
        cfg->channel,
        compare);
}