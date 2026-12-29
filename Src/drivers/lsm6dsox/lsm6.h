#ifndef LSM6_H
#define LSM6_H

#include "lsm6_data.h"

/**
 * @brief Initialize LSM6DSOX to start outputing gyroscope and accelerometer data.
 *
 * @param device Pointer to a 'lsm6_device_s' used in SPI read/write operations.
 *
 * @retval 0 (LSM6_SUCCESS) - Successfully initialized.
 * @retval 1 (LSM6_ERROR) - `NULL` value on one or more parameters.
 * @retval 2 (LSM6_SPI_FAIL) - Failed at one of the SPI read/write operations.
 * @retval 3 (LSM6_WRONG_DEVICE) - Failed to read or verify the DEVID matches the LSM6DSOX DEVID.
 */
lsm6_result_t lsm6_init(lsm6_device_s *device);

/**
 * @brief Reset LSM6DSOX and put it in low power mode.
 *
 * @param device Pointer to a 'lsm6_device_s' used in SPI read/write operations.
 *
 * @retval 0 (LSM6_SUCCESS) - Successfully initialized.
 * @retval 1 (LSM6_ERROR) - `NULL` value on one or more parameters.
 * @retval 2 (LSM6_SPI_FAIL) - Failed at one of the SPI read/write operations.
 * @retval 3 (LSM6_WRONG_DEVICE) - Failed to read or verify the DEVID matches the LSM6DSOX DEVID.
 */
lsm6_result_t lsm6_reset(lsm6_device_s *device);

/**
 * @brief Returns the xyz data in dps and xyz data in g's from the LSM6DSOX gyroscope and accelerometer with a timestamp in a
 *        `lsm6_data_s` struct.
 *
 * @param device Pointer to a 'lsm6_device_s' used in SPI read/write operations.
 * @param data Pointer to a `lsm6_data_s` for returning received data.
 *
 * @retval 0 (LSM6_SUCCESS) - Successfully returned data.
 * @retval 1 (LSM6_ERROR) - `NULL` value on one or more parameters.
 * @retval 2 (LSM6_SPI_FAIL) - Failed at one of the SPI read/write operations.
 * @retval 4 (LSM6_DATA_NOT_READY) - IMU is not ready to return new data.
 * @retval 5 (LSM6_NOT_INITIALIZED) - IMU is not initialized.

 * @note Timestamp counter data can be off since it is taken after the MCU has received and processed
 *       gyroscope data.
 */
lsm6_result_t lsm6_get_data(lsm6_device_s *device, lsm6_data_s *data);

void lsm6_data_ready_isr(lsm6_device_s *device, uint32_t timestamp);

#endif /* LSM6_H */
