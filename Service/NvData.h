/**
 * @file    NvData.h
 * @brief   Application data persisted in non-volatile memory.
 *
 * @ingroup SERVICE_NVDATA
 */
#ifndef NVDATA_H
#define NVDATA_H

#include <stdint.h>

/**
 * @defgroup SERVICE Service
 * @brief    High-level services built on top of the drivers.
 */

/**
 * @defgroup SERVICE_NVDATA NvData
 * @ingroup  SERVICE
 * @brief    Persistent application settings.
 * @{
 */

#define NVDATA_KEY    0x1000  /**< NVM3 key under which @ref g_nv_data is stored. */

/** @brief Persistent application data. */
typedef struct
{
    uint32_t boot_counter;  /**< Number of device boots. */
    uint8_t  pwm_duty;      /**< Last PWM duty cycle, 0..100 %. */
    uint8_t  led_state;     /**< Last LED state (1 = on, 0 = off). */
} app_nv_data_t;

/** @brief RAM copy of the persistent data (compile-time defaults at startup). */
extern app_nv_data_t g_nv_data;

/** @} */

#endif /* NVDATA_H */
