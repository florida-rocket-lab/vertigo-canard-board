#ifndef BMP390_H
#define BMP390_H

#include "bmp390_data.h"

/* ENUMS AND STRUCT DEFINITIONS */

/**
 * @brief Initialize BMP390 to output pressure and temperature data.
 * *
 * @retval 0 (BMP390_SUCCESS) - Successfully initialized.
 * @retval 1 (BMP390_ERROR) - `NULL` value on one or more parameters.
 * @retval 2 (BMP390_SPI_FAIL) - Failed at one of the SPI read/write operations.
 * @retval 3 (BMP390_WRONG_DEVICE) - Failed to read or verify the `CHIP_ID` matches the BMP390 DEVID.
 */
bmp390_result_t bmp390_init(void);

/**
 * @brief Reset the BMP390 to low power mode. Driver must be initialized again to be functional.
 * *
 * @retval 0 (BMP390_SUCCESS) - Successfully initialized.
 * @retval 1 (BMP390_ERROR) - `NULL` value on one or more parameters.
 * @retval 2 (BMP390_SPI_FAIL) - Failed at one of the SPI read/write operations.
 * @retval 3 (BMP390_WRONG_DEVICE) - Failed to read or verify the `CHIP_ID` matches the BMP390 DEVID.
 */
bmp390_result_t bmp390_reset(void);

/**
 * @brief Get timestamped temperature and pressure data from BMP390
 *
 * @param data Pointer to a `bmp390_data` that will store the timestamp, temperature, and pressure
 *
 * @retval 0 (BMP390_SUCCESS) - Successfully gathered new value from BMP390.
 * @retval 1 (BMP390_ERROR) - `NULL` value on one or more parameters.
 * @retval 2 (BMP390_SPI_FAIL) - Failed at one of the SPI read/write operations.
 * @retval 4 (BMP390_DATA_NOT_READY) - BMP390 not ready to output new value.
 * @retval 5 (BMP390_NOT_INITIALIZED) - BMP390 not initialized.
 */
bmp390_result_t bmp390_get_data(bmp390_data *data);

/**
 * @brief Gets called from BMP390 isr, sets the data_ready flag to true
 *
 * @param timestamp Time in us of the ISR call.
 */
void bmp390_data_ready_isr(uint32_t timestamp);

#endif /* BMP390_H */
