#ifndef LSM6DSOX_H
#define LSM6DSOX_H

#include "stm32h7xx_hal.h"
#include <stdbool.h>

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
    float gyro_x;
    float gyro_y;
    float gyro_z;
    float accel_x;
    float accel_y;
    float accel_z;
    uint32_t timestamp_us;
} lsm6_data_s;

typedef struct
{
    /* Hardware configuration */
    SPI_HandleTypeDef *hspi;
    GPIO_TypeDef *CS_GPIOx;
    uint16_t CS_GPIO_Pin;

    /* Interrupt state */
    volatile bool data_ready;
    volatile uint32_t timestamp_us;
    volatile uint32_t interrupt_count;
} lsm6_device_s;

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
 * @note Timestamp counter data can be off since it is taken after the MCU has received and processed
 *       gyroscope data.
 */
lsm6_result_t lsm6_get_data(lsm6_device_s *device, lsm6_data_s *data);

void lsm6_data_ready_isr(lsm6_device_s *device, uint32_t timestamp);

#endif /* LSM6DSOX_H */
