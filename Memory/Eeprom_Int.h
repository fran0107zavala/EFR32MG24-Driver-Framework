/**
 * @file    Eeprom_Int.h
 * @brief   Non-volatile storage interface (EEPROM emulation).
 * @details Wraps the Silicon Labs NVM3 module, which stores key-identified
 *          objects in the internal flash memory.
 *
 * @ingroup MEMORY
 */
#ifndef EEPROM_INT_H
#define EEPROM_INT_H

#include <stdint.h>

/**
 * @defgroup MEMORY Memory
 * @brief    Non-volatile memory access.
 * @{
 */

/** @brief Result of a non-volatile memory operation. */
typedef enum
{
    EEPROM_OK = 0,  /**< Operation succeeded. */
    EEPROM_ERROR    /**< Operation failed (missing key, flash full, etc.). */
} eeprom_status_t;

/**
 * @brief Stores an object in non-volatile memory.
 *
 * @param[in] key  Key identifying the object.
 * @param[in] data Data to store. Must not be @c NULL.
 * @param[in] len  Size of @p data in bytes.
 *
 * @retval EEPROM_OK    The object was stored successfully.
 * @retval EEPROM_ERROR NVM3 reported an error.
 */
eeprom_status_t eeprom_write(uint32_t key,
                             const void *data,
                             uint32_t len);

/**
 * @brief Reads an object from non-volatile memory.
 *
 * @param[in]  key  Key of the object to read.
 * @param[out] data Destination buffer. Must not be @c NULL.
 * @param[in]  len  Buffer size in bytes (must match the stored size).
 *
 * @retval EEPROM_OK    The object was read successfully.
 * @retval EEPROM_ERROR The key does not exist or NVM3 reported an error.
 */
eeprom_status_t eeprom_read(uint32_t key,
                            void *data,
                            uint32_t len);

/** @} */

#endif /* EEPROM_INT_H */
