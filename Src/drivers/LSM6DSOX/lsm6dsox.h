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
} lsm6_result_t;

typedef struct
{
    float accel_x;
    float accel_y;
    float accel_z;
    float timestamp_ms;
} lsm6_accel_data_s;

typedef struct
{
    float gyro_x;
    float gyro_y;
    float gyro_z;
    float timestamp_ms;
} lsm6_gyro_data_s;

typedef struct
{
    SPI_HandleTypeDef *hspi;
    GPIO_TypeDef *CS_GPIOx;
    uint16_t CS_GPIO_Pin;
} lsm6_device_t;

/**
 * @brief Initialize LSM6DSOX to start outputing gyroscope and accelerometer data.
 * 
 * @param device Pointer to a 'lsm6_device_t' used in SPI read/write operations.
 * 
 * @retval 0 (LSM6_SUCCESS) - Successfully initialized.
 * @retval 1 (LSM6_ERROR) - `NULL` value on one or more parameters.
 * @retval 2 (LSM6_SPI_FAIL) - Failed at one of the SPI read/write operations.
 * @retval 3 (LSM6_WRONG_DEVICE) - Failed to read or verify the DEVID matches the LSM6DSOX DEVID.
 */
lsm6_result_t lsm6_init(lsm6_device_t *device);

/**
 * @brief Returns the xyz data in g's from the LSM6DSOX accelerometer in a `lsm6_accel_data_s` struct.
 * 
 * @param device Pointer to a 'lsm6_device_t' used in SPI read/write operations.
 * @param data Pointer to a `lsm6_accel_data_s` for returning received data.
 * 
 * @retval 0 (LSM6_SUCCESS) - Successfully returned data.
 * @retval 1 (LSM6_ERROR) - `NULL` value on one or more parameters.
 * @retval 2 (LSM6_SPI_FAIL) - Failed at one of the SPI read/write operations.
 */
lsm6_result_t lsm6_get_accel_data(lsm6_device_t *device, lsm6_accel_data_s *data);

/**
 * @brief Returns the xyz data in dps from the LSM6DSOX gyroscope in a `lsm6_gyro_data_s` struct.
 * 
 * @param device Pointer to a 'lsm6_device_t' used in SPI read/write operations.
 * @param data Pointer to a `lsm6_gyro_data_s` for returning received data.
 * 
 * @retval 0 (LSM6_SUCCESS) - Successfully returned data.
 * @retval 1 (LSM6_ERROR) - `NULL` value on one or more parameters.
 * @retval 2 (LSM6_SPI_FAIL) - Failed at one of the SPI read/write operations.
 */
lsm6_result_t lsm6_get_gyro_data(lsm6_device_t *device, lsm6_gyro_data_s *data);

/**
 * @brief Returns the temperature data in celsius from the LSM6DSOX temperature sensor.
 * 
 * @param device Pointer to a 'lsm6_device_t' used in SPI read/write operations.
 * @param data Pointer to a `float` for returning received data.
 * 
 * @retval 0 (LSM6_SUCCESS) - Successfully returned data.
 * @retval 1 (LSM6_ERROR) - `NULL` value on one or more parameters.
 * @retval 2 (LSM6_SPI_FAIL) - Failed at one of the SPI read/write operations.
 */
lsm6_result_t lsm6_get_temp_data(lsm6_device_t *device, float *data);

#endif /* LSM6DSOX_H */
