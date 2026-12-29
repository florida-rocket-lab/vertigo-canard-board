#include "lsm6.h"
#include "lsm6_data.h"
#include "lsm6_spi.h"
#include "lsm6_parsing.h"

#include <stddef.h>
#include <stdbool.h>

#include "platform_irq.h"
#include "platform_time.h"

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

static lsm6_result_t lsm6_write_verify(
    platform_spi_device_t device,
    lsm6_reg_t reg,
    uint8_t value);

/* FUNCTION DEFINITIONS */
lsm6_result_t lsm6_init(lsm6_device_s *device)
{
    LSM6_CHECK(lsm6_reset(device));

    platform_delay_ms(100u);

    uint8_t result;
    /* Ensure that mutiple bytes can be read via SPI */
    result = LSM6_CTRL3_BDU | LSM6_CTRL3_IF_INC;
    LSM6_CHECK(lsm6_write_verify(device->spi_device, LSM6_REG_CTRL3_C, result));

    /* Disable I2C to save on power consumption */
    result = LSM6_CTRL4_I2C_DISABLE;
    LSM6_CHECK(lsm6_write_verify(device->spi_device, LSM6_REG_CTRL4_C, result));

    /* Set the DATA_READY intterupts to be pulsed */
    result = LSM6_COUNTER_BDR_REG1_DATAREADY_PULSED;
    LSM6_CHECK(lsm6_write_verify(device->spi_device, LSM6_REG_COUNTER_BDR_REG1, result));

    /* Set INT1 pin to be triggered when XL data is ready */
    result = LSM6_INT1_CTRL_DRDY_XL;
    LSM6_CHECK(lsm6_write_verify(device->spi_device, LSM6_REG_INT1_CTRL, result));

    /* Enable accelerometer and set its ODR to 833Hz and FS range to +-2g */
    result = LSM6_CTRL1_ODR_XL_833Hz | LSM6_CTRL1_FS_XL_2G;
    LSM6_CHECK(lsm6_write_verify(device->spi_device, LSM6_REG_CTRL1_XL, result));

    /* Enable gyroscope and set its ODR to 833Hz and FS range to +-250 dps */
    result = LSM6_CTRL2_ODR_G_833Hz | LSM6_CTRL2_FS_G_250DPS;
    LSM6_CHECK(lsm6_write_verify(device->spi_device, LSM6_REG_CTRL2_G, result));

    /* Reset interrupt state to avoid stale interrupts. */
    uint32_t primask = platform_enter_critical();

    device->data_ready = false;
    device->timestamp_us = 0u;
    device->initialized = true;

    platform_exit_critical(primask);

    device->initialized = true;

    return LSM6_SUCCESS;
}

lsm6_result_t lsm6_reset(lsm6_device_s *device)
{
    /* Check if device is null */
    if (device == NULL)
    {
        return LSM6_ERROR;
    }

    device->initialized = false;

    /* Read WHO_AM_I register to verify device is right and SPI works */
    uint8_t result;
    LSM6_CHECK(lsm6_read(device->spi_device, LSM6_REG_WHO_AM_I, &result, 1));

    if (result != LSM6_DEVID)
    {
        return LSM6_WRONG_DEVICE;
    }

    /* Perform a software reset */
    LSM6_CHECK(lsm6_write(device->spi_device, LSM6_REG_CTRL3_C, LSM6_CTRL3_SW_RESET));

    uint32_t start_time = platform_get_time_ms();

    while (1)
    {
        platform_delay_ms(5u);

        LSM6_CHECK(lsm6_read(device->spi_device, LSM6_REG_CTRL3_C, &result, 1u));

        if ((result & LSM6_CTRL3_SW_RESET) == 0u)
        {
            return LSM6_SUCCESS;
        }

        if ((platform_get_time_ms() - start_time) > 1000)
        {
            return LSM6_ERROR;
        }
    }
}

lsm6_result_t lsm6_get_data(lsm6_device_s *device, lsm6_data_s *data)
{
    /* Check if any pointers used are NULL */
    if (device == NULL || data == NULL)
    {
        return LSM6_ERROR;
    }

    if (!device->initialized)
    {
        return LSM6_NOT_INITIALIZED;
    }

    uint32_t primask = platform_enter_critical();

    if (!device->data_ready)
    {
        platform_exit_critical(primask);

        return LSM6_DATA_NOT_READY;
    }

    /* Get latest timestamp data */
    uint32_t last_timestamp = device->timestamp_us;
    device->data_ready = false;

    platform_exit_critical(primask);

    /* Read data from the gyroscope and accel */
    uint8_t rx_data[12];
    LSM6_CHECK(lsm6_read(device->spi_device, LSM6_REG_OUTX_L_G, rx_data, 12));

    /* Store the converted valuse into the data pointer */
    lsm6_parse_data(rx_data, data);

    /* Store data from interrupt timestamp */
    data->timestamp_us = last_timestamp;

    return LSM6_SUCCESS;
}

void lsm6_data_ready_isr(lsm6_device_s *device, uint32_t timestamp)
{
    device->timestamp_us = timestamp;
    device->data_ready = true;
}

static lsm6_result_t lsm6_write_verify(
    platform_spi_device_t device,
    lsm6_reg_t reg,
    uint8_t value)
{
    LSM6_CHECK(lsm6_write(device, reg, value));

    uint8_t readback = 0;

    LSM6_CHECK(lsm6_read(device, reg, &readback, 1));

    if (readback != value)
    {
        return LSM6_ERROR;
    }

    return LSM6_SUCCESS;
}