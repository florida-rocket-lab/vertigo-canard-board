#include "bmp390.h"
#include "bmp390_spi.h"
#include "bmp390_compensation.h"
#include "bmp390_parsing.h"
#include "debug_printf.h"

#include <stdbool.h>
#include "stm32h7xx_hal.h"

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
static volatile bmp_390_interrupt_data_s int_data = {false, 0};
static bmp390_calib_data_s calib = {0};
static bool initialized = false;

/* PUBLIC FUNCTION DEFINITIONS */
bmp390_result_t bmp390_init()
{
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
    HAL_Delay(5);

    /* Enable pressure and temp sensor and set power mode to normal */
    bmp390_pwr_ctrl_u pwr_config = {0};
    pwr_config.press_en = 1;
    pwr_config.temp_en = 1;
    pwr_config.mode = BMP390_NORMAL_MODE;
    BMP390_CHECK(bmp390_write(BMP390_REG_PWR_CTRL, &pwr_config.value));

    /* Configure the interrupt */
    bmp390_int_ctrl_u int_config = {0};
    int_config.int_level = 1;
    int_config.int_latch = 1;
    int_config.drdy_en = 1;
    BMP390_CHECK(bmp390_write(BMP390_REG_INT_CTRL, &int_config.value));

    /* Gather pressure and temperature calibration coefficients from the sensor. */
    bmp390_calib_raw_u raw_data;
    BMP390_CHECK(bmp390_read(BMP390_REG_NVM_PAR_T1_L, raw_data.bytes, 21));

    /* Parse the raw calibration data */
    bmp390_parse_calib_data(&raw_data, &calib);

    initialized = true;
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

    uint32_t primask = __get_PRIMASK();
    __disable_irq();

    /* Return if interrupt flag has not been set */
    if (!int_data.data_ready)
    {
        __set_PRIMASK(primask);
        return BMP390_DATA_NOT_READY;
    }

    /* Set data_ready to false and gather the timestamp.  */
    int_data.data_ready = false;
    uint32_t timestamp = int_data.timestamp;

    __set_PRIMASK(primask);

    /* Gather the raw data from the sensor and clear the interrupt*/
    uint8_t rx_data[14];

    BMP390_CHECK(bmp390_read(BMP390_REG_DATA_0, &rx_data[0], sizeof(rx_data)));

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