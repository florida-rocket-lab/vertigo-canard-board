#ifndef W25Q64_H
#define W25Q64_H

#include <stdint.h>
#include "stm32h7xx_hal.h"

/*
 * W25Q64 external flash driver
 *
 * Blocking API over the STM32H7 QUADSPI HAL in indirect mode. Every command is
 * sent on a single data line; waits use QSPI auto polling of BUSY bit with
 * datasheet-max timeouts (no delay() calls). Addresses are byte offsets
 * 0 .. W25Q64_FLASH_SIZE-1 into the chip
 *
 * Flash rules the caller MUST follow:
 *  - Erase before writing
 *  - Erase works on whole 4 KB sectors or 64 KB blocks (aligned addresses)
 *  - Erases block the CPU (up to ~0.4 s per sector, ~2 s per block worst
 *    case)
 */

/* DEBUG MACRO */
// #define W25Q64_DEBUG 
/* Uncomment for debug output prints*/

/* ENUMS AND STRUCT DEFINITIONS */
typedef enum
{
    W25Q64_SUCCESS,
    W25Q64_ERROR,        /* NULL pointer, out-of-range or misaligned argument */
    W25Q64_QSPI_FAIL,    /* a QSPI transfer failed, or the chip stayed busy past its datasheet maximum */
    W25Q64_WRONG_DEVICE, /* JEDEC ID is not a W25Q64 */
} w25q64_result_t;

/**
 * @brief Wait until the chip is idle and check that it is a W25Q64.
 *
 * @param hqspi Pointer to the initialized `QSPI_HandleTypeDef` (from MX_QUADSPI_Init).
 *
 * @retval 0 (W25Q64_SUCCESS)      - Chip answered with a W25Q64 JEDEC ID.
 * @retval 1 (W25Q64_ERROR)        - `hqspi` is NULL.
 * @retval 2 (W25Q64_QSPI_FAIL)    - A QSPI transfer failed, or the chip stayed busy.
 * @retval 3 (W25Q64_WRONG_DEVICE) - JEDEC ID did not match (wrong chip, wiring or pins).
 */
w25q64_result_t w25q64_init(QSPI_HandleTypeDef *hqspi);

/**
 * @brief Read `len` bytes starting at `addr`.
 *
 * @retval 0 (W25Q64_SUCCESS), 1 (W25Q64_ERROR) - NULL or out of range, 2 (W25Q64_QSPI_FAIL)
 */
w25q64_result_t w25q64_read(QSPI_HandleTypeDef *hqspi, uint32_t addr, uint8_t *data, uint32_t len);

/**
 * @brief Program `len` bytes starting at `addr` (any alignment, any length).
 *
 * Splits the data at 256-byte page boundaries and waits for each page to
 * finish. The target range must already be erased.
 *
 * @retval 0 (W25Q64_SUCCESS), 1 (W25Q64_ERROR) - NULL or out of range, 2 (W25Q64_QSPI_FAIL)
 */
w25q64_result_t w25q64_write(QSPI_HandleTypeDef *hqspi, uint32_t addr, const uint8_t *data, uint32_t len);

/**
 * @brief Erase the 4 KB sector at `addr` (must be 4096-byte aligned). Blocks until done.
 *
 * @retval 0 (W25Q64_SUCCESS), 1 (W25Q64_ERROR) - misaligned or out of range, 2 (W25Q64_QSPI_FAIL)
 */
w25q64_result_t w25q64_erase_sector(QSPI_HandleTypeDef *hqspi, uint32_t addr);

/**
 * @brief Erase the 64 KB block at `addr` (must be 65536-byte aligned). Blocks until done.
 *
 * @retval 0 (W25Q64_SUCCESS), 1 (W25Q64_ERROR) - misaligned or out of range, 2 (W25Q64_QSPI_FAIL)
 */
w25q64_result_t w25q64_erase_block(QSPI_HandleTypeDef *hqspi, uint32_t addr);

/**
 * @brief Health check for self-test/telemetry: chip is idle and answers with a W25Q64 ID.
 *        The 10 ms ready poll and the ID transfers have separate timeouts.
 *
 * @retval 0 (W25Q64_SUCCESS), 1 (W25Q64_ERROR), 2 (W25Q64_QSPI_FAIL) - includes stuck busy,
 *         3 (W25Q64_WRONG_DEVICE)
 */
w25q64_result_t w25q64_health(QSPI_HandleTypeDef *hqspi);

#endif /* W25Q64_H */
