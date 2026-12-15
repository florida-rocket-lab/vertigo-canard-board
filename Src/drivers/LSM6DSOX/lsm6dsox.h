#ifndef LSM6DSOX_H
#define LSM6DSOX_H

#include "stm32h7xx_hal.h"

/* DEBUG MACRO */
// #define LSM6_DEBUG /* Uncomment to enable debug print statements */

/* ENUMS AND STRUCT DEFINITIONS */
typedef enum
{
    LSM6_SUCCESS,
    LSM6_ERROR,
    LSM6_SPI_FAIL,
    LSM6_WRONG_DEVICE,
    LSM6_DATA_NOT_READY,
} lsm6_result_t;

typedef struct
{
    float accel_x;
    float accel_y;
    float accel_z;
    uint64_t timestamp_us;
} lsm6_accel_data_s;

typedef struct
{
    float gyro_x;
    float gyro_y;
    float gyro_z;
    uint64_t timestamp_us;
} lsm6_gyro_data_s;

typedef struct
{
    SPI_HandleTypeDef *hspi;
    GPIO_TypeDef *CS_GPIOx;
    uint16_t CS_GPIO_Pin;
} lsm6_device_s;

/**
 * @brief Initialize LSM6DSOX to start outputing gyroscope and accelerometer data.
 *
 * @param device Pointer to a 'lsm6_device_s' used in SPI read/write operations.
 * @param htim Pointer to a `TIM_HandleTypeDef` used to record a time offset for timestamp counter data
 *             to be consistent with MCU global timer. Set to `NULL` to record no time offset.
 *
 * @retval 0 (LSM6_SUCCESS) - Successfully initialized.
 * @retval 1 (LSM6_ERROR) - `NULL` value on one or more parameters.
 * @retval 2 (LSM6_SPI_FAIL) - Failed at one of the SPI read/write operations.
 * @retval 3 (LSM6_WRONG_DEVICE) - Failed to read or verify the DEVID matches the LSM6DSOX DEVID.
 */
lsm6_result_t lsm6_init(lsm6_device_s *device, TIM_HandleTypeDef *htim);

/**
 * @brief Returns the xyz data in g's from the LSM6DSOX accelerometer and timestamp counter data in a
 *        `lsm6_accel_data_s` struct.
 *
 * @param device Pointer to a 'lsm6_device_s' used in SPI read/write operations.
 * @param data Pointer to a `lsm6_accel_data_s` for returning received data.
 *
 * @retval 0 (LSM6_SUCCESS) - Successfully returned data.
 * @retval 1 (LSM6_ERROR) - `NULL` value on one or more parameters.
 * @retval 2 (LSM6_SPI_FAIL) - Failed at one of the SPI read/write operations.
 *
 * @note Timestamp counter data can be off since it is taken after the MCU has received and processed
 *       accelerometer data.
 */
lsm6_result_t lsm6_get_accel_data(lsm6_device_s *device, lsm6_accel_data_s *data);

/**
 * @brief Returns the xyz data in dps from the LSM6DSOX gyroscope and timestamp counter data in a
 *        `lsm6_gyro_data_s` struct.
 *
 * @param device Pointer to a 'lsm6_device_s' used in SPI read/write operations.
 * @param data Pointer to a `lsm6_gyro_data_s` for returning received data.
 *
 * @retval 0 (LSM6_SUCCESS) - Successfully returned data.
 * @retval 1 (LSM6_ERROR) - `NULL` value on one or more parameters.
 * @retval 2 (LSM6_SPI_FAIL) - Failed at one of the SPI read/write operations.
 *
 * @note Timestamp counter data can be off since it is taken after the MCU has received and processed
 *       gyroscope data.
 */
lsm6_result_t lsm6_get_gyro_data(lsm6_device_s *device, lsm6_gyro_data_s *data);

/**
 * @brief Returns the temperature data in celsius from the LSM6DSOX temperature sensor.
 *
 * @param device Pointer to a 'lsm6_device_s' used in SPI read/write operations.
 * @param data Pointer to a `float` for returning received data.
 *
 * @retval 0 (LSM6_SUCCESS) - Successfully returned data.
 * @retval 1 (LSM6_ERROR) - `NULL` value on one or more parameters.
 * @retval 2 (LSM6_SPI_FAIL) - Failed at one of the SPI read/write operations.
 */
lsm6_result_t lsm6_get_temp_data(lsm6_device_s *device, float *data);

/**
 * @brief Return all the data currently stored within FIFO. Data includes accelerometer, gyroscope, and
 *        timestamp counter data.
 *
 * @param device Pointer to a 'lsm6_device_s' used in SPI read/write operations.
 * @param accel_buf Pointer to an array of `lsm6_accel_data_s` structs for returning accelerometer data.
 * @param gyro_buf Pointer to an array of `lsm6_gyro_data_s` structs for returning gyroscope data.
 * @param buf_capacity A `uint16_t` used to denote that max size of `accel_buf` and `gyro_buf`.
 * @param samples_read Pointer to a `uint16_t` for returning the amount of samples read from FIFO. Set
 *                     to `NULL` to return nothing.
 *
 * @retval 0 (LSM6_SUCCESS) - Successfully returned data.
 * @retval 1 (LSM6_ERROR) - `NULL` value on one or more parameters.
 * @retval 2 (LSM6_SPI_FAIL) - Failed at one of the SPI read/write operations.
 * @retval 4 (LSM6_DATA_NOT_READY) - No data in FIFO storage to be fetched.
 *
 * @note `accel_buf` and `gyro_buf` should be the same size. If they different sizes set `buf_capacity`
 *       to the smaller of the two sizes.
 */
lsm6_result_t lsm6_get_fifo_data(lsm6_device_s *device, lsm6_accel_data_s *accel_buf, lsm6_gyro_data_s *gyro_buf, uint16_t buf_capacity, uint16_t *samples_read);

void lsm6_data_ready_isr(uint32_t timestamp);

#endif /* LSM6DSOX_H */
