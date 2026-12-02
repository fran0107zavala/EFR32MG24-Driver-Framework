/**
 * @file    I2C_ctrl.c
 * @brief   Polling I2C master implementation.
 * @details Uses emlib @c I2C_TransferInit / @c I2C_Transfer in a blocking loop. API documentation is in @ref I2C_ctrl.h.
 *
 * @ingroup MCAL_I2C
 */
#include "I2C_ctrl.h"
#include "efr32mg24_gpio.h"
#include "sl_device_clock.h"
#include "sl_clock_manager.h"
#include <stdint.h>
#include "em_i2c.h"

void i2c_init(const i2c_channel_cfg_t *cfg)
{
    /* 1. Clocks */
    sl_clock_manager_enable_bus_clock(SL_BUS_CLOCK_GPIO);
    sl_clock_manager_enable_bus_clock(cfg->i2c_clock);

    /* 2. Pins */
    gpio_init(&cfg->scl_pin);
    gpio_init(&cfg->sda_pin);

    /* 3. Route I2C0 to the pins (uses the port/pin from cfg, no hard-coded values) */
    GPIO->I2CROUTE[0].SCLROUTE = 
            ((uint32_t)cfg->scl_pin.gpio->port << _GPIO_I2C_SCLROUTE_PORT_SHIFT) 
        |   ((uint32_t)cfg->scl_pin.gpio->pin << _GPIO_I2C_SCLROUTE_PIN_SHIFT);

    GPIO->I2CROUTE[0].SDAROUTE = 
            ((uint32_t)cfg->sda_pin.gpio->port << _GPIO_I2C_SDAROUTE_PORT_SHIFT) 
        |   ((uint32_t)cfg->sda_pin.gpio->pin << _GPIO_I2C_SDAROUTE_PIN_SHIFT);

    GPIO->I2CROUTE[0].ROUTEEN = GPIO_I2C_ROUTEEN_SCLPEN | GPIO_I2C_ROUTEEN_SDAPEN;

    /* 4. I2C initialization */
    I2C_Init_TypeDef init = I2C_INIT_DEFAULT;
    init.freq = cfg->frequency;
    I2C_Init(cfg->i2c, &init);
}

bool i2c_read_reg(const i2c_channel_cfg_t *cfg,
                  uint8_t slave_addr,
                  uint8_t reg_addr,
                  uint8_t *value)
{
    I2C_TransferSeq_TypeDef seq;
    I2C_TransferReturn_TypeDef ret;

    seq.addr  = slave_addr << 1;
    seq.flags = I2C_FLAG_WRITE_READ;

    seq.buf[0].data = &reg_addr;
    seq.buf[0].len  = 1;

    seq.buf[1].data = value;
    seq.buf[1].len  = 1;

    ret = I2C_TransferInit(cfg->i2c, &seq);

    while (ret == i2cTransferInProgress)
    {
        ret = I2C_Transfer(cfg->i2c);
    }

    return (ret == i2cTransferDone);
}

bool i2c_write_reg(const i2c_channel_cfg_t *cfg,
                   uint8_t slave_addr,
                   uint8_t reg_addr,
                   uint8_t value)
{
    I2C_TransferSeq_TypeDef seq;
    I2C_TransferReturn_TypeDef ret;

    uint8_t data[2];

    data[0] = reg_addr;
    data[1] = value;

    seq.addr = slave_addr << 1;
    seq.flags = I2C_FLAG_WRITE;

    seq.buf[0].data = data;
    seq.buf[0].len  = 2;

    ret = I2C_TransferInit(cfg->i2c, &seq);

    while (ret == i2cTransferInProgress)
    {
        ret = I2C_Transfer(cfg->i2c);
    }

    return (ret == i2cTransferDone);
}

