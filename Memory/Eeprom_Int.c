/**
 * @file    Eeprom_Int.c
 * @brief   Non-volatile storage implementation on top of NVM3.
 * @details Maps NVM3 @c Ecode_t codes to @ref eeprom_status_t. Uses the default handle @c nvm3_defaultHandle.
 *
 * @ingroup MEMORY
 */
#include "Eeprom_Int.h"

#include "nvm3.h"
#include "nvm3_default.h"

eeprom_status_t eeprom_write(uint32_t key,
                             const void *data,
                             uint32_t len)
{
    Ecode_t status;

    status = nvm3_writeData(nvm3_defaultHandle,
                            key,
                            data,
                            len);

    if (status == ECODE_NVM3_OK)
    {
        return EEPROM_OK;
    }

    return EEPROM_ERROR;
}

eeprom_status_t eeprom_read(uint32_t key,
                            void *data,
                            uint32_t len)
{
    Ecode_t status;

    status = nvm3_readData(nvm3_defaultHandle,
                           key,
                           data,
                           len);

    if (status == ECODE_NVM3_OK)
    {
        return EEPROM_OK;
    }

    return EEPROM_ERROR;
}