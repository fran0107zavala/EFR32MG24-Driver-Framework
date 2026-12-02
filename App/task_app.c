/**
 * @file    task_app.c
 * @brief   Application task implementations.
 * @details Includes the terminal task (initialization and main loop), the LED and PWM demo tasks, and the idle hook that puts the MCU in EM1.
 *
 * @ingroup APP
 */
#include "task_app.h"
#include "Led_Driver.h"
#include "Terminal.h"
#include "em_emu.h"
#include "NvData.h"
#include "Eeprom_Int.h"
#include "I2C_ctrl.h"
#include <stdio.h>
#include "ADXL345.h"

/** @copydoc g_blink_enabled */
volatile bool g_blink_enabled = true;

/** @copydoc blink_task */
void blink_task(void *arg)
{
  (void)arg;

  Led_Init();

  //Use the provided calculation macro to convert milliseconds to OS ticks
  const TickType_t xDelay = pdMS_TO_TICKS(TOOGLE_DELAY_MS);
  

  while (1) {
    //Wait for specified delay
    vTaskDelay(xDelay);
    
    if (g_blink_enabled) {
            Led_Toggle();
        }

  }
}

/** @copydoc pwm_task */
void pwm_task(void *arg)
{
    (void)arg;

    pwm_init(&pwm_pin);

    while (1)
    {
        pwm_set_duty(&pwm_pin, 10);
        vTaskDelay(pdMS_TO_TICKS(1000));

        pwm_set_duty(&pwm_pin, 50);
        vTaskDelay(pdMS_TO_TICKS(1000));

        pwm_set_duty(&pwm_pin, 90);
        vTaskDelay(pdMS_TO_TICKS(1000));
    }
}

/**
 * @details Startup sequence: initializes the terminal, PWM, LED and ADXL345;
 *          restores @ref g_nv_data from NVM3 (or uses defaults if nothing is
 *          saved), then increments and stores the boot counter. After that it
 *          serves the terminal every 200 ms and prints the accelerometer
 *          monitor when enabled.
 *
 * @copydoc Terminal_task
 */
void Terminal_task(void *arg)
{
    (void)arg;

    int16_t x;
    int16_t y;
    int16_t z;
    char msg[64];

    Terminal_Init();
    pwm_init(&pwm_pin);
    Led_Init();
    ADXL345_Init();

    if (eeprom_read(NVDATA_KEY,
                    &g_nv_data,
                    sizeof(g_nv_data)) != EEPROM_OK)
    {
        g_nv_data.boot_counter = 0;
        g_nv_data.led_state = 0;
        g_nv_data.pwm_duty = 50;
    }

    g_nv_data.boot_counter++;

    eeprom_write(NVDATA_KEY,
                 &g_nv_data,
                 sizeof(g_nv_data));

    Send_Msg("\r\nEscribe 'help' si necesitas ayuda\r\n\n>> ");

    while (1)
{
    Terminal_Poll();

    if (accel_monitor && !terminal_typing)
    {
        ADXL345_ReadXYZ(&x, &y, &z);

        snprintf(msg,
                 sizeof(msg),
                 "\rAccel X=%6d Y=%6d Z=%6d",
                 x,
                 y,
                 z);

        Send_Msg(msg);
    }

    vTaskDelay(pdMS_TO_TICKS(200));
}
}

/**
 * @brief FreeRTOS idle hook.
 * @details When no task is ready, the MCU enters the EM1 low-power mode.
 */
void vApplicationIdleHook(void)
{
    EMU_EnterEM1();
}

