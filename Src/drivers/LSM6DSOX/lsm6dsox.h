#ifndef LSM6DSOX_H
#define LSM6DSOX_H

#include "stm32h7xx_hal.h"

/* DEBUG MACRO */
// #define LSM6_DEBUG /* Uncomment to enable debug print statements */

/* GPIO MACROS */
#define IMU1_CS_Pin GPIO_PIN_7
#define IMU1_CS_GPIO_Port GPIOD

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
} lsm6_accel_data_s;

typedef struct
{
    float gyro_x;
    float gyro_y;
    float gyro_z;
} lsm6_gyro_data_s;

/**
 * @brief Initialize LSM6DSOX to start outputing gyroscope and accelerometer data.
 * 
 * @param hspi Pointer to a 'SPI_HandleTypeDef' used in SPI read/write operations.
 * 
 * @retval 0 (LSM6_SUCCESS) - Successfully initialized.
 * @retval 1 (LSM6_ERROR) - `NULL` value on one or more parameters.
 * @retval 2 (LSM6_SPI_FAIL) - Failed at one of the SPI read/write operations.
 * @retval 3 (LSM6_WRONG_DEVICE) - Failed to read or verify the DEVID matches the LSM6DSOX DEVID.
 */
lsm6_result_t lsm6_init(SPI_HandleTypeDef *hspi);

/**
 * @brief Returns the xyz data from the LSM6DSOX accelerometer in a `lsm6_accel_data_s` struct.
 * 
 * @param hspi Pointer to a 'SPI_HandleTypeDef' used in SPI read/write operations.
 * @param data Pointer to a `lsm6_accel_data_s` for returning received data.
 * 
 * @retval 0 (LSM6_SUCCESS) - Successfully returned data.
 * @retval 1 (LSM6_ERROR) - `NULL` value on one or more parameters.
 * @retval 2 (LSM6_SPI_FAIL) - Failed at one of the SPI read/write operations.
 */
lsm6_result_t lsm6_get_accel_data(SPI_HandleTypeDef *hspi, lsm6_accel_data_s *data);

/**
 * @brief Returns the xyz data from the LSM6DSOX gyroscope in a `lsm6_gyro_data_s` struct.
 * 
 * @param hspi Pointer to a 'SPI_HandleTypeDef' used in SPI read/write operations.
 * @param data Pointer to a `lsm6_gyro_data_s` for returning received data.
 * 
 * @retval 0 (LSM6_SUCCESS) - Successfully returned data.
 * @retval 1 (LSM6_ERROR) - `NULL` value on one or more parameters.
 * @retval 2 (LSM6_SPI_FAIL) - Failed at one of the SPI read/write operations.
 */
lsm6_result_t lsm6_get_gyro_data(SPI_HandleTypeDef *hspi, lsm6_gyro_data_s *data);

#endif /* LSM6DSOX_H */
