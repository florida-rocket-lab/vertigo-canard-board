#include "stm32h7xx_hal.h"
#include "lsm6dsox_data.h"
#include "lsm6dsox.h"
#include <stdbool.h>
#include <string.h>
#include "debug_printf.h"

/* Useful SPI macros */
#define SPI_READ_BIT (1 << 7)
#define SPI_TIMEOUT_MS 1u

/* Change these to match the FSR of the accelerometer and gyro */
#define LSM6_ACCEL_CURRENT_SENSITIVITY LSM6_ACCEL_SENSITIVITY_2G
#define LSM6_GYRO_CURRENT_SENSITIVITY LSM6_GYRO_SENSITIVITY_250DPS

#define LSM6_MAX_READ_SIZE 12u
/* Macro to check the result of a lsm6 read/write */
#define LSM6_CHECK(CALL)               \
    do                                 \
    {                                  \
        lsm6_result_t status = (CALL); \
        if (status != LSM6_SUCCESS)    \
        {                              \
            return status;             \
        }                              \
    } while (0)

/* GLOBAL VARIABLE DECLARATIONS */
static volatile lsm6_interrupt_data_s int_data = {0};

/* STATIC FUNCTION DECLARATIONS */
static lsm6_result_t lsm6_read(lsm6_device_s *device, lsm6_reg_t reg, uint8_t *rx_data, uint16_t size);
static lsm6_result_t lsm6_write(lsm6_device_s *device, lsm6_reg_t reg, const uint8_t *tx_data);

/* CONVERSION FUNCTION DECLARATIONS */
static inline float lsm6_accel_to_g(int16_t raw_data);
static inline float lsm6_gyro_to_dps(int16_t raw_data);

/* FUNCTION DEFINITIONS */
lsm6_result_t lsm6_init(lsm6_device_s *device)
{
    /* Check if any pointers used are NULL */
    if (device == NULL || device->hspi == NULL || device->CS_GPIOx == NULL)
    {
        LSM6_ERROR("[INIT] Device struct or some of the device struct's contents are NULL.\n");

        return LSM6_ERROR;
    }

    /* Read WHO_AM_I register to verify device is right and SPI works */
    uint8_t result;
    LSM6_CHECK(lsm6_read(device, LSM6_REG_WHO_AM_I, &result, 1));

    if (result != LSM6_DEVID)
    {
        LSM6_ERROR("[INIT] DEVID mismatch: %X != %X.\n", LSM6_DEVID, result);

        return LSM6_WRONG_DEVICE;
    }

    /* Perform a software reset */
    result = LSM6_CTRL3_SW_RESET;
    LSM6_CHECK(lsm6_write(device, LSM6_REG_CTRL3_C, &result));
    HAL_Delay(1);

    /* Ensure that mutiple bytes can be read via SPI */
    result = LSM6_CTRL3_BDU | LSM6_CTRL3_IF_INC;
    LSM6_CHECK(lsm6_write(device, LSM6_REG_CTRL3_C, &result));

    /* Disable I2C to save on power consumption */
    result = LSM6_CTRL4_I2C_DISABLE;
    LSM6_CHECK(lsm6_write(device, LSM6_REG_CTRL4_C, &result));

    /* Set the DATA_READY intterupts to be pulsed */
    result = LSM6_COUNTER_BDR_REG1_DATAREADY_PULSED;
    LSM6_CHECK(lsm6_write(device, LSM6_REG_COUNTER_BDR_REG1, &result));

    /* Set INT1 pin to be triggered when XL data is ready */
    result = LSM6_INT1_CTRL_DRDY_XL;
    LSM6_CHECK(lsm6_write(device, LSM6_REG_INT1_CTRL, &result));

    /* Enable accelerometer and set its ODR to 833Hz and FS range to +-2g */
    result = LSM6_CTRL1_ODR_XL_833Hz | LSM6_CTRL1_FS_XL_2G;
    LSM6_CHECK(lsm6_write(device, LSM6_REG_CTRL1_XL, &result));

    /* Enable gyroscope and set its ODR to 833Hz and FS range to +-250 dps */
    result = LSM6_CTRL2_ODR_G_833Hz | LSM6_CTRL2_FS_G_250DPS;
    LSM6_CHECK(lsm6_write(device, LSM6_REG_CTRL2_G, &result));

    LSM6_INFO("[INIT] Function completed successfully.\n");

    return LSM6_SUCCESS;
}

lsm6_result_t lsm6_get_data(lsm6_device_s *device, lsm6_data_s *data)
{
    /* Check if any pointers used are NULL */
    if (device == NULL || device->hspi == NULL || device->CS_GPIOx == NULL || data == NULL)
    {
        LSM6_ERROR("[GET DATA] Data struct, device struct, or some of the device struct's contents are NULL.\n");

        return LSM6_ERROR;
    }

    uint32_t primask = __get_PRIMASK();
    __disable_irq();

    if (!int_data.data_ready)
    {
        __set_PRIMASK(primask);
        LSM6_INFO("[GET DATA] Sensor is not ready.\n");

        return LSM6_DATA_NOT_READY;
    }

    /* Get latest timestamp data */
    uint32_t last_timestamp = int_data.timestamp;
    int_data.data_ready = false;

    __set_PRIMASK(primask);

    /* Read data from the gyroscope and accel */
    lsm6_raw_data_u raw_data = {0};
    LSM6_CHECK(lsm6_read(device, LSM6_REG_OUTX_L_G, raw_data.bytes, 12));

    /* Store the converted valuse into the data pointer */
    data->gyro_x = lsm6_gyro_to_dps(raw_data.raw_gyro_x);
    data->gyro_y = lsm6_gyro_to_dps(raw_data.raw_gyro_y);
    data->gyro_z = lsm6_gyro_to_dps(raw_data.raw_gyro_z);

    data->accel_x = lsm6_accel_to_g(raw_data.raw_accel_x);
    data->accel_y = lsm6_accel_to_g(raw_data.raw_accel_y);
    data->accel_z = lsm6_accel_to_g(raw_data.raw_accel_z);

    /* Store data from interrupt timestamp */
    data->timestamp_us = last_timestamp;

    LSM6_INFO("[GET DATA] Function completed successfully.\n");

    return LSM6_SUCCESS;
}

void lsm6_data_ready_isr(uint32_t timestamp)
{
    int_data.timestamp = timestamp;
    int_data.data_ready = true;
}

static lsm6_result_t lsm6_read(lsm6_device_s *device, lsm6_reg_t reg, uint8_t *rx_data, uint16_t size)
{
    uint8_t rx_buf[LSM6_MAX_READ_SIZE + 1u]; /* Holds data from LSM6 regs */
    uint8_t tx_buf[LSM6_MAX_READ_SIZE + 1u]; /* Holds register + read bit */

    if (size > LSM6_MAX_READ_SIZE || size == 0u)
    {
        return LSM6_ERROR;
    }

    tx_buf[0] = SPI_READ_BIT | reg; /* Having the read bit tells the IMU that we want to only read */

    /* Ensure remaining tx_buf values don't cause unintended writes */
    memset(&tx_buf[1], 0, size);

    HAL_GPIO_WritePin(device->CS_GPIOx, device->CS_GPIO_Pin, GPIO_PIN_RESET);
    HAL_StatusTypeDef spi_status = HAL_SPI_TransmitReceive(device->hspi, &tx_buf[0], &rx_buf[0], 1 + size, SPI_TIMEOUT_MS);
    HAL_GPIO_WritePin(device->CS_GPIOx, device->CS_GPIO_Pin, GPIO_PIN_SET);

    if (spi_status != HAL_OK)
    {
        LSM6_ERROR("[READ] SPI transmit receive failed.\n");

        return LSM6_SPI_FAIL;
    }

    memcpy(rx_data, &rx_buf[1], size);

    LSM6_INFO("[READ] Function completed successfully.\n");

    return LSM6_SUCCESS;
}

static lsm6_result_t lsm6_write(lsm6_device_s *device, lsm6_reg_t reg, const uint8_t *tx_data)
{
    uint8_t tx_buf[2];

    tx_buf[0] = reg;
    tx_buf[1] = *tx_data;

    HAL_GPIO_WritePin(device->CS_GPIOx, device->CS_GPIO_Pin, GPIO_PIN_RESET);
    HAL_StatusTypeDef spi_status = HAL_SPI_Transmit(device->hspi, &tx_buf[0], 2, SPI_TIMEOUT_MS);
    HAL_GPIO_WritePin(device->CS_GPIOx, device->CS_GPIO_Pin, GPIO_PIN_SET);

    if (spi_status != HAL_OK)
    {
        LSM6_ERROR("[WRITE] SPI read or write failed.\n");

        return LSM6_SPI_FAIL;
    }

    LSM6_INFO("[WRITE] Function completed successfully.\n");

    return LSM6_SUCCESS;
}

/* CONVERSION FUNCTIONS DEFINITIONS */
static inline float lsm6_accel_to_g(int16_t raw_data)
{
    return raw_data * LSM6_ACCEL_CURRENT_SENSITIVITY / 1000.f;
}

static inline float lsm6_gyro_to_dps(int16_t raw_data)
{
    return raw_data * LSM6_GYRO_CURRENT_SENSITIVITY / 1000.f;
}