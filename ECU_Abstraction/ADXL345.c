/**
 * @file    ADXL345.c
 * @brief   ADXL345 accelerometer driver implementation.
 * @details Each axis is read with two single-byte I2C transactions (low and high register). API documentation is in @ref ADXL345.h.
 *
 * @ingroup ECU_ADXL345
 */
#include "ADXL345.h"
#include "I2C_ctrl.h"
#include "I2C_cfg.h"

extern const i2c_channel_cfg_t i2c0_cfg;

void ADXL345_Init(void)
{
    i2c_init(&i2c0_cfg);
    i2c_write_reg(&i2c0_cfg,
                  ADXL345_ADDR,
                  ADXL345_POWER_CTL,
                  0x08);
}

void ADXL345_ReadXYZ(int16_t *x,
                     int16_t *y,
                     int16_t *z)
{
    uint8_t xl, xh;
    uint8_t yl, yh;
    uint8_t zl, zh;

    i2c_read_reg(&i2c0_cfg, ADXL345_ADDR, ADXL345_DATAX0, &xl);
    i2c_read_reg(&i2c0_cfg, ADXL345_ADDR, ADXL345_DATAX1, &xh);

    i2c_read_reg(&i2c0_cfg, ADXL345_ADDR, ADXL345_DATAY0, &yl);
    i2c_read_reg(&i2c0_cfg, ADXL345_ADDR, ADXL345_DATAY1, &yh);

    i2c_read_reg(&i2c0_cfg, ADXL345_ADDR, ADXL345_DATAZ0, &zl);
    i2c_read_reg(&i2c0_cfg, ADXL345_ADDR, ADXL345_DATAZ1, &zh);

    *x = (int16_t)((xh << 8) | xl);
    *y = (int16_t)((yh << 8) | yl);
    *z = (int16_t)((zh << 8) | zl);
}