/**
 * @file    ADXL345.h
 * @brief   Driver for the ADXL345 3-axis accelerometer (I2C interface).
 * @details Uses the I2C MCAL layer (@c i2c0_cfg) to put the sensor in
 *          measurement mode and read the X, Y and Z acceleration.
 *
 * @ingroup ECU_ADXL345
 */
#ifndef ADXL345_H
#define ADXL345_H

#include <stdint.h>

/**
 * @defgroup ECU ECU Abstraction
 * @brief    Drivers for external devices and on-board peripherals, built on
 *           top of the MCAL layer.
 */

/**
 * @defgroup ECU_ADXL345 ADXL345
 * @ingroup  ECU
 * @brief    Digital 3-axis accelerometer.
 * @{
 */

/** @name ADXL345 address and registers
 *  @{ */
#define ADXL345_ADDR      0x53  /**< 7-bit I2C address (ALT ADDRESS pin tied to GND). */

#define ADXL345_DEVID     0x00  /**< Device ID register. */
#define ADXL345_POWER_CTL 0x2D  /**< Power control register (bit 3 = Measure). */

#define ADXL345_DATAX0    0x32  /**< X axis, low byte. */
#define ADXL345_DATAX1    0x33  /**< X axis, high byte. */
#define ADXL345_DATAY0    0x34  /**< Y axis, low byte. */
#define ADXL345_DATAY1    0x35  /**< Y axis, high byte. */
#define ADXL345_DATAZ0    0x36  /**< Z axis, low byte. */
#define ADXL345_DATAZ1    0x37  /**< Z axis, high byte. */
/** @} */

/**
 * @brief Initializes the I2C bus and enables the sensor's measurement mode.
 * @details Calls @ref i2c_init with @c i2c0_cfg and writes @c 0x08 to
 *          @ref ADXL345_POWER_CTL (Measure bit).
 */
void ADXL345_Init(void);

/**
 * @brief Reads the acceleration on all three axes.
 * @details Each axis is made of two registers (low and high byte) combined
 *          into a signed 16-bit integer. Values are raw sensor counts, not
 *          converted to @c g.
 *
 * @param[out] x Acceleration on the X axis.
 * @param[out] y Acceleration on the Y axis.
 * @param[out] z Acceleration on the Z axis.
 *
 * @note The result of the I2C reads is not checked; if the bus fails, the
 *       returned values may be invalid.
 */
void ADXL345_ReadXYZ(int16_t *x,
                     int16_t *y,
                     int16_t *z);

/** @} */

#endif /* ADXL345_H */
