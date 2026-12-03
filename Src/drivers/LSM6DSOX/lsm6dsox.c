#include "stm32h7xx_hal.h"
#include "lsm6dsox.h"

#define SPI_READ_BIT (1<<7)
#define SPI_TIMEOUT_MS 100u

#define LSM6_ACCEL_SENSITIVITY_2G   0.061f
#define LSM6_ACCEL_SENSITIVITY_4G   0.122f
#define LSM6_ACCEL_SENSITIVITY_8G   0.244f
#define LSM6_ACCEL_SENSITIVITY_16G  0.488f

#define LSM6_GYRO_SENSITIVITY_125DPS    4.375f
#define LSM6_GYRO_SENSITIVITY_250DPS    8.75f
#define LSM6_GYRO_SENSITIVITY_500DPS    17.5f
#define LSM6_GYRO_SENSITIVITY_1000DPS   35.f
#define LSM6_GYRO_SENSITIVITY_2000DPS   70.f

/* Helpful macro for checking whether the SPI read/write failed or not */
#define SPI_CHECK(CALL)                                         \
    do {                                                        \
        HAL_StatusTypeDef status = (CALL);                      \
        if (status != HAL_OK) { return LSM6_SPI_FAIL; }         \
    } while (0)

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
    // TODO : Maybe put CS enable here

    if (hspi == NULL) 
    {
        return LSM6_ERROR;
    }

    uint8_t result;
    LSM6_CHECK(lsm6_read(hspi, LSM6_REG_WHO_AM_I, &result, 1));

    if (result != LSM6_DEVID) 
    {
        return LSM6_WRONG_DEVICE;
    }

    // TODO : Add configuration for the IMU

    return LSM6_SUCCESS;
}

lsm6_result_t lsm6_get_accel_data(SPI_HandleTypeDef *hspi, lsm6_accel_data_s *data) 
{
    if (hspi == NULL || data == NULL) 
    {
        return LSM6_ERROR;
    }

    uint8_t rx_buf[6];
    LSM6_CHECK(lsm6_read(hspi, LSM6_REG_OUTX_L_A, &rx_buf[0], sizeof(rx_buf)));

    /* Mutiply raw data with sensitity and divide by 1000 to get result in g */
    data->accel_x = (int16_t)((uint16_t)(rx_buf[1]<<8) | rx_buf[0]) * LSM6_ACCEL_SENSITIVITY_2G / 1000.f;
    data->accel_y = (int16_t)((uint16_t)(rx_buf[3]<<8) | rx_buf[2]) * LSM6_ACCEL_SENSITIVITY_2G / 1000.f;
    data->accel_z = (int16_t)((uint16_t)(rx_buf[5]<<8) | rx_buf[4]) * LSM6_ACCEL_SENSITIVITY_2G / 1000.f;

    return LSM6_SUCCESS;
}

lsm6_result_t lsm6_get_gyro_data(SPI_HandleTypeDef *hspi, lsm6_gyro_data_s *data) 
{
    if (hspi == NULL || data == NULL) 
    {
        return LSM6_ERROR;
    }

    uint8_t rx_buf[6];
    LSM6_CHECK(lsm6_read(hspi, LSM6_REG_OUTX_L_G, &rx_buf[0], sizeof(rx_buf)));

    /* Mutiply raw data with sensitity and divide by 1000 to get result in dps */
    data->gyro_x = (int16_t)((uint16_t)(rx_buf[1]<<8) | rx_buf[0]) * LSM6_GYRO_SENSITIVITY_125DPS / 1000.f;
    data->gyro_y = (int16_t)((uint16_t)(rx_buf[3]<<8) | rx_buf[2]) * LSM6_GYRO_SENSITIVITY_125DPS / 1000.f;
    data->gyro_z = (int16_t)((uint16_t)(rx_buf[5]<<8) | rx_buf[4]) * LSM6_GYRO_SENSITIVITY_125DPS / 1000.f;

    return LSM6_SUCCESS;
}

static lsm6_result_t lsm6_read(SPI_HandleTypeDef *hspi, lsm6_reg_t reg, uint8_t *rx_data, uint8_t size) 
{
    uint8_t rx_buf[size + 1]; /* Extra space for garbage data from sending reg addr */
    uint8_t tx_buf[size + 1]; // FIXME : Uninitalized indicies may cause issues.

    tx_buf[0] = SPI_READ_BIT | reg;

    SPI_CHECK(HAL_SPI_TransmitReceive(hspi, &tx_buf[0], &rx_buf[0], size + 1, SPI_TIMEOUT_MS));

    for (uint8_t i = 0; i < size; ++i) 
    {
        rx_data[i] = rx_buf[i + 1];
    }

    return LSM6_SUCCESS;
}

static lsm6_result_t lsm6_write(SPI_HandleTypeDef *hspi, lsm6_reg_t reg, const uint8_t *tx_data) 
{
    uint8_t tx_buf[2];

    tx_buf[0] = reg;
    tx_buf[1] = *tx_data;

    SPI_CHECK(HAL_SPI_Transmit(hspi, &tx_buf[0], 2, SPI_TIMEOUT_MS));

    return LSM6_SUCCESS;
}
