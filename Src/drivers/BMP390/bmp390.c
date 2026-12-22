#include "bmp390.h"
#include "bmp390_compensation.h"
#include "spi.h"
#include <math.h>

/* MACROS */
#define SPI_PERIPHERAL hspi1
#define SPI_READ_BIT (1 << 7)
#define SPI_TIMEOUT_MS 1u

#define BMP390_MAX_READ_SIZE 21u

#define BMP390_CHECK(CALL)               \
    do                                   \
    {                                    \
        bmp390_result_t status = (CALL); \
        if (status != BMP390_SUCCESS)    \
        {                                \
            return status;               \
        }                                \
    } while (0)

/* STATIC VARIABLE DECLARATIONS */
static volatile bmp_390_interrupt_data_s int_data = {false, 0};
static bmp390_calib_data_s calib = {0};

static bool initialized = false;

/* STATIC FUNCTION DECLARATIONS */
static bmp390_result_t bmp390_read(bmp390_reg_t reg, uint8_t *rx_data, uint8_t size);
static bmp390_result_t bmp390_write(bmp390_reg_t reg, const uint8_t *tx_data);
static bmp390_result_t bmp390_get_raw_data(bmp390_raw_data_s *data);
static bmp390_result_t bmp390_get_calib_data(void);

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
    bmp390_calib_data_s calib;
    BMP390_CHECK(bmp390_get_calib_data());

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

    /* Read int status register to clear the interrupt. */
    uint8_t int_buff;
    BMP390_CHECK(bmp390_read(BMP390_REG_INT_STATUS, &int_buff, 1));

    /* Gather the raw data from the sensor */
    bmp390_raw_data_s raw_data = {0};
    BMP390_CHECK(bmp390_get_raw_data(&raw_data));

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

/* PRIVATE FUNCTION DEFINITIONS */
static bmp390_result_t bmp390_read(bmp390_reg_t reg, uint8_t *rx_data, uint8_t size)
{
    if (size > BMP390_MAX_READ_SIZE)
    {
        return BMP390_ERROR;
    }

    uint8_t rx_buf[BMP390_MAX_READ_SIZE + 2u];       /* Extra space for garbage data from sending reg addr */
    uint8_t tx_buf[BMP390_MAX_READ_SIZE + 2u] = {0}; /* Extra space for sending reg addr */

    tx_buf[0] = SPI_READ_BIT | reg;

    HAL_GPIO_WritePin(BMP390_1_CS_GPIO_Port, BMP390_1_CS_Pin, GPIO_PIN_RESET);
    HAL_StatusTypeDef spi_status = HAL_SPI_TransmitReceive(&SPI_PERIPHERAL, &tx_buf[0], &rx_buf[0], size + 2, SPI_TIMEOUT_MS);
    HAL_GPIO_WritePin(BMP390_1_CS_GPIO_Port, BMP390_1_CS_Pin, GPIO_PIN_SET);

    if (spi_status != HAL_OK)
    {
        return BMP390_SPI_FAIL;
    }

    for (uint8_t i = 0; i < size; ++i)
    {
        rx_data[i] = rx_buf[2 + i]; /* First two bytes from rx_buf are garbage data */
    }

    return BMP390_SUCCESS;
}

static bmp390_result_t bmp390_write(bmp390_reg_t reg, const uint8_t *tx_data)
{
    uint8_t tx_buf[2];

    tx_buf[0] = reg;
    tx_buf[1] = *tx_data;

    HAL_GPIO_WritePin(BMP390_1_CS_GPIO_Port, BMP390_1_CS_Pin, GPIO_PIN_RESET);
    HAL_StatusTypeDef spi_status = HAL_SPI_Transmit(&SPI_PERIPHERAL, &tx_buf[0], 2, SPI_TIMEOUT_MS);
    HAL_GPIO_WritePin(BMP390_1_CS_GPIO_Port, BMP390_1_CS_Pin, GPIO_PIN_SET);

    if (spi_status != HAL_OK)
    {
        return BMP390_SPI_FAIL;
    }

    return BMP390_SUCCESS;
}

static bmp390_result_t bmp390_get_raw_data(bmp390_raw_data_s *data)
{
    if (data == NULL)
    {
        return BMP390_ERROR;
    }

    uint8_t rx_data[6];
    BMP390_CHECK(bmp390_read(BMP390_REG_DATA_0, &rx_data[0], 6));

    data->pressure = ((uint32_t)rx_data[2] << 16) | ((uint32_t)rx_data[1] << 8) | (uint32_t)rx_data[0];
    data->temp = ((uint32_t)rx_data[5] << 16) | ((uint32_t)rx_data[4] << 8) | (uint32_t)rx_data[3];

    return BMP390_SUCCESS;
}

static bmp390_result_t bmp390_get_calib_data()
{
    /* Check if the calibration has already been pulled from the sensor. */
    if (calib.configured)
    {
        return BMP390_SUCCESS;
    }

    bmp390_calib_raw_u raw_data;
    BMP390_CHECK(bmp390_read(BMP390_REG_NVM_PAR_T1_L, raw_data.bytes, 21));

    calib.par_t1 = raw_data.par_t1 / pow(2.0, -8);
    calib.par_t2 = raw_data.par_t2 / pow(2.0, 30);
    calib.par_t3 = raw_data.par_t3 / pow(2.0, 48);

    calib.par_p1 = (raw_data.par_p1 - pow(2.0, 14)) / pow(2.0, 20);
    calib.par_p2 = (raw_data.par_p2 - pow(2.0, 14)) / pow(2.0, 29);
    calib.par_p3 = raw_data.par_p3 / pow(2.0, 32);
    calib.par_p4 = raw_data.par_p4 / pow(2.0, 37);
    calib.par_p5 = raw_data.par_p5 / pow(2.0, -3);
    calib.par_p6 = raw_data.par_p6 / pow(2.0, 6);
    calib.par_p7 = raw_data.par_p7 / pow(2.0, 8);
    calib.par_p8 = raw_data.par_p8 / pow(2.0, 15);
    calib.par_p9 = raw_data.par_p9 / pow(2.0, 48);
    calib.par_p10 = raw_data.par_p10 / pow(2.0, 48);
    calib.par_p11 = raw_data.par_p11 / pow(2.0, 65);
    calib.configured = 1;

    return BMP390_SUCCESS;
}
