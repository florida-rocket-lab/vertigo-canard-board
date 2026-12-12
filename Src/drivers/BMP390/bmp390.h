#ifndef BMP390_H
#define BMP390_H

#include "stm32h7xx_hal.h"

/* ENUMS AND STRUCT DEFINITIONS */
typedef enum
{
    BMP390_SUCCESS,
    BMP390_ERROR,
    BMP390_SPI_FAIL,
    BMP390_WRONG_DEVICE,
} bmp390_result_t;

/**
 * @brief Initialize BMP390 to output pressure data.
 *
 * @param hspi Pointer to a `SPI_HandleTypeDef` used in SPI read/write operations.
 *
 * @retval 0 (BMP390_SUCCESS) - Successfully initialized.
 * @retval 1 (BMP390_ERROR) - `NULL` value on one or more parameters.
 * @retval 2 (BMP390_SPI_FAIL) - Failed at one of the SPI read/write operations.
 * @retval 3 (BMP390_WRONG_DEVICE) - Failed to read or verify the `CHIP_ID` matches the BMP390 DEVID.
 */
bmp390_result_t bmp390_init(SPI_HandleTypeDef *hspi);

/**
 * @brief Returns the raw data from the BMP390 pressure sensor as a `uint32_t`.
 *
 * @param hspi Pointer to a `SPI_HandleTypeDef` used in SPI read/write operations.
 * @param data Pointer to a `uint32_t` for returning received data.
 *
 * @retval 0 (BMP390_SUCCESS) - Successfully initialized.
 * @retval 1 (BMP390_ERROR) - `NULL` value on one or more parameters.
 * @retval 2 (BMP390_SPI_FAIL) - Failed at one of the SPI read/write operations.
 */
bmp390_result_t bmp390_get_raw_pressure(SPI_HandleTypeDef *hspi, uint32_t *data);

bmp390_result_t bmp390_get_raw_temperature(SPI_HandleTypeDef *hspi, uint32_t *data);

bmp390_result_t bmp390_get_compensated_pressure(SPI_HandleTypeDef *hspi, float *data);

bmp390_result_t bmp390_get_compensated_temperature(SPI_HandleTypeDef *hspi, float *data);

#endif /* BMP390_H */
