/**
 * @file    NvData.c
 * @brief   Definition and initialization of the persistent data.
 * @details These are the default values; the application overwrites them at startup if it finds data saved in NVM3.
 *
 * @ingroup SERVICE_NVDATA
 */
#include "NvData.h"

/** @brief Persistent data with its default values. */
app_nv_data_t g_nv_data =
{
    .boot_counter = 0,
    .pwm_duty = 50,
    .led_state = 0
};
    