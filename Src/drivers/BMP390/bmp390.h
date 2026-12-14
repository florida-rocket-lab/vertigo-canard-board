#ifndef BMP390_H
#define BMP390_H

#include "stm32h7xx_hal.h"
#include "bmp390_data.h"
#include <stdbool.h>

/* ENUMS AND STRUCT DEFINITIONS */
typedef enum
{
    BMP390_SUCCESS,
    BMP390_ERROR,
    BMP390_SPI_FAIL,
    BMP390_WRONG_DEVICE,
    BMP390_DATA_NOT_READY,
} bmp390_result_t;

typedef struct
{
    float temp_c;
    float pressure_pa;
    uint32_t timestamp;
} bmp390_data;

/**
 * @brief Initialize BMP390 to output pressure and temperature data.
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
 * @brief Get timestamped temperature and pressure data from BMP390
 *
 * @param data Pointer to a `bmp390_data` that will store the timestamp, temperature, and pressure
 * @param hspi Pointer to a `SPI_HandleTypeDef` used in SPI read/write operations.
 *
 * @retval 0 (BMP390_SUCCESS) - Successfully gathered new value from BMP390.
 * @retval 1 (BMP390_ERROR) - `NULL` value on one or more parameters.
 * @retval 2 (BMP390_SPI_FAIL) - Failed at one of the SPI read/write operations.
 * @retval 4 (BMP390_DATA_NOT_READY) - BMP390 not ready to output new value.
 */
bmp390_result_t bmp390_get_data(SPI_HandleTypeDef *hspi, bmp390_data *data);

/**
 * @brief Gets called from BMP390 isr, sets the data_ready flag to true
 *
 * @param timestamp Time in us of the ISR call.
 */
void bmp390_data_ready_isr(uint32_t timestamp);

#endif /* BMP390_H */
