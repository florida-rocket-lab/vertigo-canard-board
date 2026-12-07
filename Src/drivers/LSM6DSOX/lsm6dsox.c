#include "stm32h7xx_hal.h"
#include "lsm6dsox.h"
#include "lsm6dsox_data.h"

#ifdef LSM6_DEBUG
#include <stdio.h>
#endif

#define SPI_READ_BIT (1<<7)
#define SPI_TIMEOUT_MS 10u

/* Macro to check the result of a lsm6 read/write */
#define LSM6_CHECK(CALL)                                        \
    do {                                                        \
        lsm6_result_t status = (CALL);                          \
        if (status != LSM6_SUCCESS) { return status; }          \
    } while (0)

static lsm6_result_t lsm6_read(SPI_HandleTypeDef *hspi, lsm6_reg_t reg, uint8_t *rx_data, uint8_t size);
static lsm6_result_t lsm6_write(SPI_HandleTypeDef *hspi, lsm6_reg_t reg, const uint8_t *tx_data);

lsm6_result_t lsm6_init(SPI_HandleTypeDef *hspi)
{
    if (hspi == NULL) 
    {
        #ifdef LSM6_DEBUG
        printf("[ERROR] [LSM6] [INTI] SPI handle is null.\n");
        #endif
        return LSM6_ERROR;
    }

    uint8_t result;
    LSM6_CHECK(lsm6_read(hspi, LSM6_REG_WHO_AM_I, &result, 1));

    if (result != LSM6_DEVID) 
    {
        #ifdef LSM6_DEBUG
        printf("[ERROR] [LSM6] [INTI] DEVID mismatch: %X != %X.\n", LSM6_DEVID, result);
        #endif
        return LSM6_WRONG_DEVICE;
    }

    /* Perform a software reset */
    result = 0b00000001;
    LSM6_CHECK(lsm6_write(hspi, LSM6_REG_CTRL3_C, &result));

    /* Enable accelerometer and set its ODR */
    result = 0b01010000;
    LSM6_CHECK(lsm6_write(hspi, LSM6_REG_CTRL1_XL, &result));

    /* Enable gyroscope and set its ODR */
    result = 0b01010000;
    LSM6_CHECK(lsm6_write(hspi, LSM6_REG_CTRL2_G, &result));

    #ifdef LSM6_DEBUG
    printf("[DEBUG] [LSM6] [INTI] Function completed successfully.\n");
    #endif

    return LSM6_SUCCESS;
}

lsm6_result_t lsm6_get_accel_data(SPI_HandleTypeDef *hspi, lsm6_accel_data_s *data) 
{
    if (hspi == NULL || data == NULL) 
    {
        #ifdef LSM6_DEBUG
        printf("[ERROR] [LSM6] [ACCELEROMETER DATA] Data struct or SPI handle pointers are NULL.\n");
        #endif
        return LSM6_ERROR;
    }

    uint8_t rx_buf[6];
    LSM6_CHECK(lsm6_read(hspi, LSM6_REG_OUTX_L_A, &rx_buf[0], sizeof(rx_buf)));

    /* Multiply raw data with sensitivity and divide by 1000 to get result in g */
    data->accel_x = (int16_t)((uint16_t)(rx_buf[1]<<8) | rx_buf[0]) * LSM6_ACCEL_SENSITIVITY_2G / 1000.f;
    data->accel_y = (int16_t)((uint16_t)(rx_buf[3]<<8) | rx_buf[2]) * LSM6_ACCEL_SENSITIVITY_2G / 1000.f;
    data->accel_z = (int16_t)((uint16_t)(rx_buf[5]<<8) | rx_buf[4]) * LSM6_ACCEL_SENSITIVITY_2G / 1000.f;

    #ifdef LSM6_DEBUG
    printf("[DEBUG] [LSM6] [ACCELEROMETER DATA] Function completed successfully.\n");
    #endif

    return LSM6_SUCCESS;
}

lsm6_result_t lsm6_get_gyro_data(SPI_HandleTypeDef *hspi, lsm6_gyro_data_s *data) 
{
    if (hspi == NULL || data == NULL) 
    {
        #ifdef LSM6_DEBUG
        printf("[ERROR] [LSM6] [GYRO DATA] Data struct or SPI handle pointers are NULL.\n");
        #endif
        return LSM6_ERROR;
    }

    uint8_t rx_buf[6];
    LSM6_CHECK(lsm6_read(hspi, LSM6_REG_OUTX_L_G, &rx_buf[0], sizeof(rx_buf)));

    /* Multiply raw data with sensitivity and divide by 1000 to get result in dps */
    data->gyro_x = (int16_t)((uint16_t)(rx_buf[1]<<8) | rx_buf[0]) * LSM6_GYRO_SENSITIVITY_125DPS / 1000.f;
    data->gyro_y = (int16_t)((uint16_t)(rx_buf[3]<<8) | rx_buf[2]) * LSM6_GYRO_SENSITIVITY_125DPS / 1000.f;
    data->gyro_z = (int16_t)((uint16_t)(rx_buf[5]<<8) | rx_buf[4]) * LSM6_GYRO_SENSITIVITY_125DPS / 1000.f;

    #ifdef LSM6_DEBUG
    printf("[DEBUG] [LSM6] [GYRO DATA] Function completed successfully.\n");
    #endif

    return LSM6_SUCCESS;
}

static lsm6_result_t lsm6_read(SPI_HandleTypeDef *hspi, lsm6_reg_t reg, uint8_t *rx_data, uint8_t size) 
{
    uint8_t rx_buf[size]; /* Holds data from LSM6 regs */
    uint8_t tx_buf; /* Holds register + read bit */

    tx_buf = SPI_READ_BIT | reg;

    // HAL_GPIO_WritePin(IMU1_CS_GPIO_Port, IMU1_CS_Pin, GPIO_PIN_RESET);
    // SPI_CHECK(HAL_SPI_TransmitReceive(hspi, &tx_buf[0], &rx_buf[0], size + 1, SPI_TIMEOUT_MS));
    // HAL_GPIO_WritePin(IMU1_CS_GPIO_Port, IMU1_CS_Pin, GPIO_PIN_SET);

    HAL_GPIO_WritePin(IMU1_CS_GPIO_Port, IMU1_CS_Pin, GPIO_PIN_RESET);
    HAL_StatusTypeDef tx_status = HAL_SPI_Transmit(hspi, &tx_buf, 1, SPI_TIMEOUT_MS);
    HAL_StatusTypeDef rx_status = HAL_SPI_Receive(hspi, &rx_buf[0], size, SPI_TIMEOUT_MS);
    HAL_GPIO_WritePin(IMU1_CS_GPIO_Port, IMU1_CS_Pin, GPIO_PIN_SET);

    if (tx_status != HAL_OK || rx_status != HAL_OK) 
    {
        #ifdef LSM6_DEBUG
        printf("[ERROR] [LSM6] [READ] SPI read or write failed.\n");
        #endif
        return LSM6_SPI_FAIL;
    }

    for (uint8_t i = 0; i < size; ++i) 
    {
        rx_data[i] = rx_buf[i];
    }

    #ifdef LSM6_DEBUG
    printf("[DEBUG] [LSM6] [READ] Function completed successfully.\n");
    #endif

    return LSM6_SUCCESS;
}

static lsm6_result_t lsm6_write(SPI_HandleTypeDef *hspi, lsm6_reg_t reg, const uint8_t *tx_data) 
{
    uint8_t tx_buf[2];

    tx_buf[0] = reg;
    tx_buf[1] = *tx_data;

    HAL_GPIO_WritePin(IMU1_CS_GPIO_Port, IMU1_CS_Pin, GPIO_PIN_RESET);
    HAL_StatusTypeDef tx_status = HAL_SPI_Transmit(hspi, &tx_buf[0], 2, SPI_TIMEOUT_MS);
    HAL_GPIO_WritePin(IMU1_CS_GPIO_Port, IMU1_CS_Pin, GPIO_PIN_SET);

    if (tx_status != HAL_OK) 
    {
        #ifdef LSM6_DEBUG
        printf("[ERROR] [LSM6] [WRITE] SPI read or write failed.\n");
        #endif
        return LSM6_SPI_FAIL;
    }

    #ifdef LSM6_DEBUG
    printf("[DEBUG] [LSM6] [WRITE] Function completed successfully.\n");
    #endif

    return LSM6_SUCCESS;
}
