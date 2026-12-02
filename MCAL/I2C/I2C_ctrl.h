/**
 * @file    I2C_ctrl.h
 * @brief   API for accessing registers of I2C slave devices.
 * @details Transfers are blocking (polling): the functions do not return
 *          until the bus transaction finishes or fails.
 *
 * @ingroup MCAL_I2C
 */
#ifndef I2C_CTRL_H
#define I2C_CTRL_H

#include "I2C_cfg.h"

/**
 * @addtogroup MCAL_I2C
 * @{
 */

/**
 * @brief Initializes the I2C peripheral as a master.
 * @details Enables the clocks, configures the SCL/SDA pins, routes the
 *          peripheral signals to those pins through @c GPIO->I2CROUTE[0]
 *          and applies the frequency from @p cfg.
 *
 * @param[in] cfg Channel configuration. Must not be @c NULL.
 *
 * @note Routing always uses index 0 of @c I2CROUTE, so it is currently only
 *       valid for @c I2C0.
 */
void i2c_init(const i2c_channel_cfg_t *cfg);

/**
 * @brief Reads an 8-bit register from a slave.
 * @details Performs a write-read transaction: sends @p reg_addr, then reads
 *          one byte (with repeated start).
 *
 * @param[in]  cfg        I2C channel configuration.
 * @param[in]  slave_addr 7-bit slave address (without the R/W bit).
 * @param[in]  reg_addr   Address of the register to read.
 * @param[out] value      Destination of the byte read. Must not be @c NULL.
 *
 * @retval true  The transfer completed successfully.
 * @retval false An error occurred (NACK, lost arbitration, etc.); @p value is not valid.
 */
bool i2c_read_reg(const i2c_channel_cfg_t *cfg,
                  uint8_t slave_addr,
                  uint8_t reg_addr,
                  uint8_t *value);

/**
 * @brief Writes an 8-bit register on a slave.
 *
 * @param[in] cfg        I2C channel configuration.
 * @param[in] slave_addr 7-bit slave address (without the R/W bit).
 * @param[in] reg_addr   Address of the register to write.
 * @param[in] value      Value to write.
 *
 * @retval true  The transfer completed successfully.
 * @retval false An error occurred (NACK, lost arbitration, etc.).
 */
bool i2c_write_reg(const i2c_channel_cfg_t *cfg,
                   uint8_t slave_addr,
                   uint8_t reg_addr,
                   uint8_t value);

/** @} */

#endif /* I2C_CTRL_H */
