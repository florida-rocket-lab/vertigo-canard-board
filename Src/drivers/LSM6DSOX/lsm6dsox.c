#include "stm32h7xx_hal.h"
#include "lsm6dsox.h"

#define SPI_READ_BIT (1<<7)
#define SPI_TIMEOUT 1000u /* In ms */

/* Helpful macro for checking whether the SPI read/write failed or not */
#define SPI_CHECK(CALL)                                         \
    do {                                                        \
        HAL_StatusTypeDef status = (CALL);                      \
        if (status != HAL_OK) { return LSM6_SPI_FAIL; }     \
    } while (0)

#define LSM6_CHECK(CALL)                                        \
    do {                                                        \
        lsm6_result_t status = (CALL);                      \
        if (status != LSM6_SUCCESS) { return status; }      \
    } while (0)

static lsm6_result_t lsm6_read(SPI_HandleTypeDef *hspi, lsm6_reg_t reg, uint8_t *rx_data);
static lsm6_result_t lsm6_write(SPI_HandleTypeDef *hspi, lsm6_reg_t reg, const uint8_t *tx_data);

lsm6_result_t lsm6_init(SPI_HandleTypeDef *hspi)
{
    uint8_t result;
    LSM6_CHECK(lsm6_read(hspi, LSM6_REG_WHO_AM_I, &result));

    if (result != LSM6_DEVID) 
    {
        return LSM6_WRONG_DEVICE;
    }

    // TODO : Add configuration for the IMU

    return LSM6_SUCCESS;
}

lsm6_result_t lsm6_get_accel_data(SPI_HandleTypeDef *hspi, lsm6_accel_data_s *data) 
{
    return LSM6_SUCCESS;
}

lsm6_result_t lsm6_get_gyro_data(SPI_HandleTypeDef *hspi, lsm6_gyro_data_s *data) 
{
    return LSM6_SUCCESS;
}

static lsm6_result_t lsm6_read(SPI_HandleTypeDef *hspi, lsm6_reg_t reg, uint8_t *rx_data) 
{
    uint8_t rx_buf[2];
    uint8_t tx_buf[2];

    tx_buf[0] = SPI_READ_BIT | reg;

    SPI_CHECK(HAL_SPI_TransmitReceive(hspi, &tx_buf[0], &rx_buf[0], 2, SPI_TIMEOUT));

    *rx_data = rx_buf[1];

    return LSM6_SUCCESS;
}

static lsm6_result_t lsm6_write(SPI_HandleTypeDef *hspi, lsm6_reg_t reg, const uint8_t *tx_data) 
{
    uint8_t tx_buf[2];

    tx_buf[0] = reg;
    tx_buf[1] = *tx_data;

    SPI_CHECK(HAL_SPI_Transmit(hspi, &tx_buf[0], 2, SPI_TIMEOUT));

    return LSM6_SUCCESS;
}
