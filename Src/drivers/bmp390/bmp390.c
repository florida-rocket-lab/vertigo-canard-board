#include "bmp390.h"
#include "bmp390_spi.h"
#include "bmp390_compensation.h"
#include "bmp390_parsing.h"

#include <stddef.h>
#include <stdbool.h>
#include "platform_irq.h"
#include "platform_time.h"

#define BMP390_CHECK(CALL)               \
    do                                   \
    {                                    \
        bmp390_result_t status = (CALL); \
        if (status != BMP390_SUCCESS)    \
        {                                \
            return status;               \
        }                                \
    } while (0)

typedef enum
{
    BMP390_MEAS_IDLE,
    BMP390_MEAS_READ_DATA
} bmp390_measurement_state_t;

/* STATIC VARIABLE DECLARATIONS */
static volatile bmp390_interrupt_data_s int_data = {false, 0};
static bmp390_calib_data_s calib = {0};
static bool initialized = false;

/* STATIC FUNCTION DECLARATIONS */
static bmp390_result_t bmp390_write_verify(bmp390_reg_t reg, const uint8_t *tx_data);

/* PUBLIC FUNCTION DEFINITIONS */
bmp390_result_t bmp390_init(void)
{
    BMP390_CHECK(bmp390_reset());

    uint8_t data;

    /* Set the oversampling rate for both temp and press to 1x */
    data = BMP390_OSR_PRESS_X1 | BMP390_OSR_TEMP_X1;
    BMP390_CHECK(bmp390_write_verify(BMP390_REG_OSR, &data));

    /* Set the output data rate to 200 Hz */
    data = BMP390_ODR_200Hz;
    BMP390_CHECK(bmp390_write_verify(BMP390_REG_ODR, &data));

    /* Set the IIR filter to off */
    data = BMP390_CONFIG_IIR_FILTER_OFF;
    BMP390_CHECK(bmp390_write_verify(BMP390_REG_CONFIG, &data));

    /* Configure the interrupt */
    data = BMP390_INT_CTRL_LEVEL | BMP390_INT_CTRL_DRDY_EN;
    BMP390_CHECK(bmp390_write_verify(BMP390_REG_INT_CTRL, &data));

    /* Gather pressure and temperature calibration coefficients from the sensor. */
    bmp390_calib_raw_u raw_data;
    BMP390_CHECK(bmp390_read(BMP390_REG_NVM_PAR_T1_L, raw_data.bytes, sizeof(raw_data.bytes)));

    /* Parse the raw calibration data */
    bmp390_parse_calib_data(&raw_data, &calib);

    /* Enable pressure and temp sensor and set power mode to normal */
    data = BMP390_PWR_CTRL_PRESS_EN | BMP390_PWR_CTRL_TEMP_EN | BMP390_PWR_CTRL_NORMAL_MODE;
    BMP390_CHECK(bmp390_write_verify(BMP390_REG_PWR_CTRL, &data));

    initialized = true;
    return BMP390_SUCCESS;
}

bmp390_result_t bmp390_reset(void)
{
    /* Set the initialized flag to false in case of a repeated call*/
    initialized = false;

    /* Read CHIP_ID and store it in `data` */
    uint8_t data;
    BMP390_CHECK(bmp390_read(BMP390_REG_CHIP_ID, &data, 1));

    /* Check that device id matches register */
    if (data != BMP390_DEVID)
    {
        return BMP390_WRONG_DEVICE;
    }

    /* Perform a software reset and wait 5ms */
    data = BMP390_SOFTRESET;
    BMP390_CHECK(bmp390_write(BMP390_REG_CMD, &data));

    uint32_t start_time = platform_get_time_ms();

    while (1)
    {
        platform_delay_ms(5u);
        BMP390_CHECK(bmp390_read(BMP390_REG_STATUS, &data, 1));
        if ((data & BMP390_STATUS_CMD_RDY) != 0)
        {
            break;
        }

        if ((platform_get_time_ms() - start_time) > 1000)
        {
            return BMP390_ERROR;
        }
    }

    /* Reset the interrupt flags without any interrupts present */
    uint32_t primask = platform_enter_critical();

    int_data.data_ready = false;
    int_data.timestamp = 0u;

    platform_exit_critical(primask);

    return BMP390_SUCCESS;
}

bmp390_result_t bmp390_get_data(bmp390_data *data)
{
    if (data == NULL)
    {
        return BMP390_ERROR;
    }

    if (!initialized)
    {
        return BMP390_NOT_INITIALIZED;
    }

    uint32_t primask = platform_enter_critical();

    /* Return if interrupt flag has not been set */
    if (!int_data.data_ready)
    {
        platform_exit_critical(primask);
        return BMP390_DATA_NOT_READY;
    }

    /* Set data_ready to false and gather the timestamp.  */
    int_data.data_ready = false;
    uint32_t timestamp = int_data.timestamp;

    platform_exit_critical(primask);

    /* Gather the raw data from the sensor */
    uint8_t rx_data[6];
    bmp390_result_t status = bmp390_read(
        BMP390_REG_DATA_0,
        rx_data,
        sizeof(rx_data));

    /* If SPI read fails, set data_ready to true so a subsequent get_data call can try again without waiting for another int. */
    if (status != BMP390_SUCCESS)
    {
        uint32_t primask = platform_enter_critical();

        if (!int_data.data_ready)
        {
            int_data.timestamp = timestamp;
            int_data.data_ready = true;
        }

        platform_exit_critical(primask);

        return status;
    }

    if (int_data.data_ready)
    {
        /* Data overrun occured, the SPI read acquired values that were one period newer than the timestamped indicates. */
        return BMP390_DATA_NOT_READY;
    }

    /* Parse the raw data into a struct */
    bmp390_raw_data_s raw_data = {0};
    bmp390_parse_raw_data(rx_data, &raw_data);

    /* Compensate the raw data with the calibration data */
    bmp390_compensate(&raw_data, &calib, data);

    data->timestamp = timestamp;

    return BMP390_SUCCESS;
}

void bmp390_data_ready_isr(uint32_t timestamp)
{
    int_data.timestamp = timestamp;
    int_data.data_ready = true;
}

static bmp390_result_t bmp390_write_verify(bmp390_reg_t reg, const uint8_t *tx_data)
{
    BMP390_CHECK(bmp390_write(reg, tx_data));

    uint8_t read_data;
    BMP390_CHECK(bmp390_read(reg, &read_data, 1));

    if (*tx_data != read_data)
    {
        return BMP390_ERROR;
    }

    BMP390_CHECK(bmp390_read(BMP390_REG_ERR, &read_data, 1));

    if ((read_data & BMP390_ERR_CONF) != 0)
    {
        return BMP390_SPI_FAIL;
    }

    return BMP390_SUCCESS;
}