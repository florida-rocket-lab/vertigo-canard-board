#include "stm32h7xx_hal.h"
#include "lsm6dsox_data.h"
#include "lsm6dsox.h"

#ifdef LSM6_DEBUG
#include <stdio.h>
#endif

/* Useful SPI macros */
#define SPI_READ_BIT (1<<7)
#define SPI_TIMEOUT_MS 10u

/* Change these to match the FSR of the accelerometer and gyro */
#define LSM6_ACCEL_CURRENT_SENSITIVITY LSM6_ACCEL_SENSITIVITY_2G
#define LSM6_GYRO_CURRENT_SENSITIVITY LSM6_GYRO_SENSITIVITY_250DPS

/* Macro to check the result of a lsm6 read/write */
#define LSM6_CHECK(CALL)                               \
    do {                                               \
        lsm6_result_t status = (CALL);                 \
        if (status != LSM6_SUCCESS) { return status; } \
    } while (0)

static lsm6_result_t lsm6_read(lsm6_device_t *device, lsm6_reg_t reg, uint8_t *rx_data, uint8_t size);
static lsm6_result_t lsm6_write(lsm6_device_t *device, lsm6_reg_t reg, const uint8_t *tx_data);

lsm6_result_t lsm6_init(lsm6_device_t *device)
{
    /* Check if any pointers used are NULL */
    if (device == NULL || device->hspi == NULL || device->CS_GPIOx == NULL) 
    {
        #ifdef LSM6_DEBUG
        printf("[ERROR] [LSM6] [INIT] Device struct or some of the device struct's contents are NULL.\n");
        #endif

        return LSM6_ERROR;
    }

    /* Read WHO_AM_I register to verify device is right and SPI works */
    uint8_t result;
    LSM6_CHECK(lsm6_read(device, LSM6_REG_WHO_AM_I, &result, 1));

    if (result != LSM6_DEVID) 
    {
        #ifdef LSM6_DEBUG
        printf("[ERROR] [LSM6] [INIT] DEVID mismatch: %X != %X.\n", LSM6_DEVID, result);
        #endif

        return LSM6_WRONG_DEVICE;
    }

    /* Perform a software reset */
    result = 0b00000001;
    LSM6_CHECK(lsm6_write(device, LSM6_REG_CTRL3_C, &result));

    /* Disable I2C */
    result = 0b00000100;
    LSM6_CHECK(lsm6_write(device, LSM6_REG_CTRL4_C, &result));

    /* Enable accelerometer and set its ODR */
    result = 0b01010000;
    LSM6_CHECK(lsm6_write(device, LSM6_REG_CTRL1_XL, &result));

    /* Enable gyroscope and set its ODR */
    result = 0b01010000;
    LSM6_CHECK(lsm6_write(device, LSM6_REG_CTRL2_G, &result));

    /* Enable timestamp counter */
    result = 0b00100000;
    LSM6_CHECK(lsm6_write(device, LSM6_REG_CTRL10_C, &result));

    #ifdef LSM6_DEBUG
    printf("[DEBUG] [LSM6] [INIT] Function completed successfully.\n");
    #endif

    return LSM6_SUCCESS;
}

lsm6_result_t lsm6_get_accel_data(lsm6_device_t *device, lsm6_accel_data_s *data) 
{
    /* Check if any pointers used are NULL */
    if (device == NULL || device->hspi == NULL || device->CS_GPIOx == NULL || data == NULL) 
    {
        #ifdef LSM6_DEBUG
        printf("[ERROR] [LSM6] [ACCELEROMETER DATA] Data struct, device struct, or some of the device struct's contents are NULL.\n");
        #endif

        return LSM6_ERROR;
    }

    /* Read data from the accelerometer */
    uint8_t rx_buf[6];
    LSM6_CHECK(lsm6_read(device, LSM6_REG_OUTX_L_A, &rx_buf[0], 6));

    /* Multiply raw data with sensitivity and divide by 1000 to get result in g */
    data->accel_x = (int16_t)(((uint16_t)rx_buf[1]<<8) | rx_buf[0]) * LSM6_ACCEL_CURRENT_SENSITIVITY / 1000.f;
    data->accel_y = (int16_t)(((uint16_t)rx_buf[3]<<8) | rx_buf[2]) * LSM6_ACCEL_CURRENT_SENSITIVITY / 1000.f;
    data->accel_z = (int16_t)(((uint16_t)rx_buf[5]<<8) | rx_buf[4]) * LSM6_ACCEL_CURRENT_SENSITIVITY / 1000.f;

    /* Read data from timestamp counter */
    LSM6_CHECK(lsm6_read(device, LSM6_REG_TIMESTAMP0, &rx_buf[0], 4));

    /* Convert timestamp counter raw data to ms */
    uint32_t raw_data = ((uint32_t)rx_buf[3]<<24) | ((uint32_t)rx_buf[2]<<16) | ((uint32_t)rx_buf[1]<<8) | (uint32_t)rx_buf[0];
    data->timestamp_ms = raw_data * 25.f / 1000.f;

    #ifdef LSM6_DEBUG
    printf("[DEBUG] [LSM6] [ACCELEROMETER DATA] Function completed successfully.\n");
    #endif

    return LSM6_SUCCESS;
}

lsm6_result_t lsm6_get_gyro_data(lsm6_device_t *device, lsm6_gyro_data_s *data) 
{
    /* Check if any pointers used are NULL */
    if (device == NULL || device->hspi == NULL || device->CS_GPIOx == NULL || data == NULL) 
    {
        #ifdef LSM6_DEBUG
        printf("[ERROR] [LSM6] [GYRO DATA] Data struct, device struct, or some of the device struct's contents are NULL.\n");
        #endif

        return LSM6_ERROR;
    }

    uint8_t rx_buf[6];
    LSM6_CHECK(lsm6_read(device, LSM6_REG_OUTX_L_G, &rx_buf[0], 6));

    /* Multiply raw data with sensitivity and divide by 1000 to get result in dps */
    data->gyro_x = (int16_t)(((uint16_t)rx_buf[1]<<8) | rx_buf[0]) * LSM6_GYRO_CURRENT_SENSITIVITY / 1000.f;
    data->gyro_y = (int16_t)(((uint16_t)rx_buf[3]<<8) | rx_buf[2]) * LSM6_GYRO_CURRENT_SENSITIVITY / 1000.f;
    data->gyro_z = (int16_t)(((uint16_t)rx_buf[5]<<8) | rx_buf[4]) * LSM6_GYRO_CURRENT_SENSITIVITY / 1000.f;

    /* Read data from timestamp counter */
    LSM6_CHECK(lsm6_read(device, LSM6_REG_TIMESTAMP0, &rx_buf[0], 4));

    /* Convert timestamp counter raw data to ms */
    uint32_t raw_data = ((uint32_t)rx_buf[3]<<24) | ((uint32_t)rx_buf[2]<<16) | ((uint32_t)rx_buf[1]<<8) | (uint32_t)rx_buf[0];
    data->timestamp_ms = raw_data * 25.f / 1000.f;

    #ifdef LSM6_DEBUG
    printf("[DEBUG] [LSM6] [GYRO DATA] Function completed successfully.\n");
    #endif

    return LSM6_SUCCESS;
}

lsm6_result_t lsm6_get_temp_data(lsm6_device_t *device, float *data) 
{
    if (device == NULL || device->hspi == NULL || device->CS_GPIOx == NULL || data == NULL) 
    {
        #ifdef LSM6_DEBUG
        printf("[ERROR] [LSM6] [TEMPERATURE DATA] Data struct, device struct, or some of the device struct's contents are NULL.\n");
        #endif

        return LSM6_ERROR;
    }

    uint8_t rx_buf[2];
    LSM6_CHECK(lsm6_read(device, LSM6_REG_OUT_TEMP_L, &rx_buf[0], sizeof(rx_buf)));

    int16_t raw_data = (int16_t)(((uint16_t)rx_buf[1]<<8) | (uint16_t)rx_buf[0]);
    *data = (raw_data / LSM6_TEMPERATURE_SENSITIVITY) + 25.f;

    #ifdef LSM6_DEBUG
    printf("[DEBUG] [LSM6] [TEMPERATURE DATA] Function completed successfully.\n");
    #endif

    return LSM6_SUCCESS;
}

static lsm6_result_t lsm6_read(lsm6_device_t *device, lsm6_reg_t reg, uint8_t *rx_data, uint8_t size) 
{
    uint8_t rx_buf[1 + size]; /* Holds data from LSM6 regs */
    uint8_t tx_buf[1 + size]; /* Holds register + read bit */

    tx_buf[0] = SPI_READ_BIT | reg; /* Having the read bit tells the IMU that we want to only read */

    /* Ensure remaining tx_buf values don't cause unintended writes */
    for (uint8_t i = 0; i < size; ++i) 
    {
        tx_buf[1 + i] = 0;
    }

    HAL_GPIO_WritePin(device->CS_GPIOx, device->CS_GPIO_Pin, GPIO_PIN_RESET);
    HAL_StatusTypeDef spi_status = HAL_SPI_TransmitReceive(device->hspi, &tx_buf[0], &rx_buf[0], 1 + size, SPI_TIMEOUT_MS);
    HAL_GPIO_WritePin(device->CS_GPIOx, device->CS_GPIO_Pin, GPIO_PIN_SET);

    if (spi_status != HAL_OK) 
    {
        #ifdef LSM6_DEBUG
        printf("[ERROR] [LSM6] [READ] SPI transmit receive failed.\n");
        #endif

        return LSM6_SPI_FAIL;
    }

    for (uint8_t i = 0; i < size; ++i) 
    {
        rx_data[i] = rx_buf[1 + i];
    }

    #ifdef LSM6_DEBUG
    printf("[DEBUG] [LSM6] [READ] Function completed successfully.\n");
    #endif

    return LSM6_SUCCESS;
}

static lsm6_result_t lsm6_write(lsm6_device_t *device, lsm6_reg_t reg, const uint8_t *tx_data) 
{
    uint8_t tx_buf[2];

    tx_buf[0] = reg;
    tx_buf[1] = *tx_data;

    HAL_GPIO_WritePin(device->CS_GPIOx, device->CS_GPIO_Pin, GPIO_PIN_RESET);
    HAL_StatusTypeDef spi_status = HAL_SPI_Transmit(device->hspi, &tx_buf[0], 2, SPI_TIMEOUT_MS);
    HAL_GPIO_WritePin(device->CS_GPIOx, device->CS_GPIO_Pin, GPIO_PIN_SET);

    if (spi_status != HAL_OK) 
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
