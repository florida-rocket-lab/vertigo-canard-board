#include "stm32h7xx_hal.h"
#include "lsm6dsox.h"

#define SPI_READ_BIT (1<<7)
#define SPI_TIMEOUT 1000u /* In ms */

/* Helpful macro for checking whether the SPI read/write failed or not */
#define SPI_CHECK(CALL)                                         \
    do {                                                        \
        HAL_StatusTypeDef status = (CALL);                      \
        if (status != HAL_OK) { return LSM6DSOX_SPI_FAIL; }     \
    } while (0)

#define LSM6_CHECK(CALL)                                        \
    do {                                                        \
        lsm6dsox_result_t status = (CALL);                      \
        if (status != LSM6DSOX_SUCCESS) { return status; }      \
    } while (0)

static lsm6dsox_result_t lsm6_read(SPI_HandleTypeDef *hspi, lsm6dsox_reg_t reg, uint8_t *rx_data);
static lsm6dsox_result_t lsm6_write(SPI_HandleTypeDef *hspi, lsm6dsox_reg_t reg, const uint8_t *tx_data);

lsm6dsox_result_t lsm6dsox_init(SPI_HandleTypeDef *hspi)
{
    uint8_t result;
    LSM6_CHECK(lsm6_read(hspi, LSM6DSOX_REG_WHO_AM_I, &result));

    // TODO : Add configuration for the IMU

    if (result != LSM6DSOX_DEVID) 
    {
        return LSM6DSOX_WRONG_DEVICE;
    }

    return LSM6DSOX_SUCCESS;
}

lsm6dsox_result_t lsm6dsox_get_accel_data(SPI_HandleTypeDef *hspi, lsm6dsox_accel_data_s *data) 
{
    return LSM6DSOX_SUCCESS;
}

lsm6dsox_result_t lsm6dsox_get_gyro_data(SPI_HandleTypeDef *hspi, lsm6dsox_gyro_data_s *data) 
{
    return LSM6DSOX_SUCCESS;
}

static lsm6dsox_result_t lsm6_read(SPI_HandleTypeDef *hspi, lsm6dsox_reg_t reg, uint8_t *rx_data) 
{
    uint8_t rx_buf[2];
    uint8_t tx_buf[2];

    tx_buf[0] = SPI_READ_BIT | reg;

    SPI_CHECK(HAL_SPI_TransmitReceive(hspi, &tx_buf[0], &rx_buf[0], 2, SPI_TIMEOUT));

    *rx_data = rx_buf[1];

    return LSM6DSOX_SUCCESS;
}

static lsm6dsox_result_t lsm6_write(SPI_HandleTypeDef *hspi, lsm6dsox_reg_t reg, const uint8_t *tx_data) 
{
    uint8_t tx_buf[2];

    tx_buf[0] = reg;
    tx_buf[1] = *tx_data;

    SPI_CHECK(HAL_SPI_Transmit(hspi, &tx_buf[0], 2, SPI_TIMEOUT));

    return LSM6DSOX_SUCCESS;
}
