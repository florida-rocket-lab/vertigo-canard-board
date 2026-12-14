#include "stm32h7xx_hal.h"
#include "bmp390.h"
#include "spi.h"
#include <math.h>
#include <stdio.h>

/* SPI MACROS */
#define SPI_READ_BIT (1 << 7)
#define SPI_TIMEOUT_MS 10u

/* GPIO MACROS */
#define BARO1_CS_Pin GPIO_PIN_4
#define BARO1_CS_GPIO_Port GPIOC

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

/* STATIC FUNCTION DECLARATIONS */
static bmp390_result_t bmp390_get_raw_data(SPI_HandleTypeDef *hspi, bmp390_raw_data_s *data);
static bmp390_result_t bmp390_read(SPI_HandleTypeDef *hspi, bmp390_reg_t reg, uint8_t *rx_data, uint8_t size);
static bmp390_result_t bmp390_write(SPI_HandleTypeDef *hspi, bmp390_reg_t reg, const uint8_t *tx_data);
static bmp390_result_t bmp390_get_calib_data(SPI_HandleTypeDef *hspi, bmp390_calib_data_s *calib_data);

/* FUNCTION DEFINITIONS */
bmp390_result_t bmp390_init(SPI_HandleTypeDef *hspi)
{
    if (hspi == NULL)
    {
        return BMP390_ERROR;
    }

    /* Read CHIP_ID and store it in `data` */
    uint8_t data;
    BMP390_CHECK(bmp390_read(hspi, BMP390_REG_CHIP_ID, &data, 1));

    /* Check that device id matches register */
    if (data != BMP390_DEVID)
    {
        return BMP390_WRONG_DEVICE;
    }

    /* Perform a software reset and wait 5ms*/
    data = 0xB6;
    BMP390_CHECK(bmp390_write(hspi, BMP390_REG_CMD, &data));
    HAL_Delay(5);

    /* Enable pressure and temp sensor and set power mode to normal */
    bmp390_pwr_ctrl_u pwr_config = {0};
    pwr_config.press_en = 1;
    pwr_config.temp_en = 1;
    pwr_config.mode = 3;
    BMP390_CHECK(bmp390_write(hspi, BMP390_REG_PWR_CTRL, &pwr_config.value));

    /* Configure the interrupt */
    bmp390_int_ctrl_u int_config = {0};
    int_config.int_level = 1;
    int_config.int_latch = 1;
    int_config.drdy_en = 1;
    BMP390_CHECK(bmp390_write(hspi, BMP390_REG_INT_CTRL, &int_config.value));

    /* Configure the FIFO */
    // bmp390_fifo_config_1_u fifo_config_1 = {0};
    // fifo_config_1.fifo_mode = 1;
    // fifo_config_1.fifo_press_en = 1;
    // fifo_config_1.fifo_temp_en = 1;
    // BMP390_CHECK(bmp390_write(hspi, BMP390_REG_FIFO_CONFIG_1, &fifo_config_1.value));

    // bmp390_fifo_config_2_u fifo_config_2 = {0};
    // fifo_config_2.data_select = 1;
    // BMP390_CHECK(bmp390_write(hspi, BMP390_REG_FIFO_CONFIG_2, &fifo_config_2.value));

    /* Gather pressure and temperature calibration coefficients from the sensor.
    We wanna do this the first time in init, so that each subsequent call doesn't take as long. */
    bmp390_calib_data_s calib;
    bmp390_get_calib_data(hspi, &calib);

    return BMP390_SUCCESS;
}

bmp390_result_t bmp390_get_data(SPI_HandleTypeDef *hspi, bmp390_data *data)
{
    if (!bmp390_is_data_ready())
    {
        return BMP390_DATA_NOT_READY;
    }

    /* Set data_ready to false gather the timestamp, and read int status register to clear the interrupt. The order matters. */
    int_data.data_ready = false;
    data->timestamp = int_data.timestamp;
    uint8_t int_buff;
    BMP390_CHECK(bmp390_read(hspi, BMP390_REG_INT_STATUS, &int_buff, 1));

    bmp390_raw_data_s raw_data = {0};
    bmp390_get_raw_data(hspi, &raw_data);

    float raw_temp = raw_data.temp;
    float raw_pressure = raw_data.pressure;
    float raw_pressure_squared = raw_pressure * raw_pressure;
    float raw_pressure_cubed = raw_pressure * raw_pressure * raw_pressure;

    bmp390_calib_data_s calib_data;
    bmp390_get_calib_data(&hspi1, &calib_data);

    /* Temporary variables */
    float partial_data1;
    float partial_data2;
    float partial_data3;
    float partial_data4;
    float partial_out1;
    float partial_out2;

    partial_data1 = (float)(raw_temp - calib_data.par_t1);
    partial_data2 = (float)(partial_data1 * calib_data.par_t2);

    data->temp_c = partial_data2 + (partial_data1 * partial_data1) * calib_data.par_t3;

    /* Temporary and also temperature*/
    float temp = data->temp_c;
    float temp_squared = temp * temp;
    float temp_cubed = temp * temp * temp;

    /* Calibration data */
    partial_data1 = calib_data.par_p6 * temp;
    partial_data2 = calib_data.par_p7 * temp_squared;
    partial_data3 = calib_data.par_p8 * temp_cubed;
    partial_out1 = calib_data.par_p5 + partial_data1 + partial_data2 + partial_data3;

    partial_data1 = calib_data.par_p2 * temp;
    partial_data2 = calib_data.par_p3 * temp_squared;
    partial_data3 = calib_data.par_p4 * temp_cubed;
    partial_out2 = raw_pressure * (calib_data.par_p1 + partial_data1 + partial_data2 + partial_data3);

    partial_data1 = raw_pressure_squared;
    partial_data2 = calib_data.par_p9 + calib_data.par_p10 * temp;
    partial_data3 = partial_data1 * partial_data2;
    partial_data4 = partial_data3 + raw_pressure_cubed * calib_data.par_p11;

    data->pressure_pa = partial_out1 + partial_out2 + partial_data4;

    return BMP390_SUCCESS;
}

void bmp390_data_ready_isr(uint32_t timestamp)
{
    int_data.data_ready = true;
    int_data.timestamp = timestamp;
}

uint8_t bmp390_is_data_ready()
{
    return int_data.data_ready;
}

static bmp390_result_t bmp390_get_raw_data(SPI_HandleTypeDef *hspi, bmp390_raw_data_s *data)
{
    if (hspi == NULL || data == NULL)
    {
        return BMP390_ERROR;
    }

    uint8_t rx_data[6];
    BMP390_CHECK(bmp390_read(hspi, BMP390_REG_DATA_0, &rx_data[0], 6));

    data->pressure = ((uint32_t)rx_data[2] << 16) | ((uint32_t)rx_data[1] << 8) | (uint32_t)rx_data[0];
    data->temp = ((uint32_t)rx_data[5] << 16) | ((uint32_t)rx_data[4] << 8) | (uint32_t)rx_data[3];

    return BMP390_SUCCESS;
}

static bmp390_result_t bmp390_read(SPI_HandleTypeDef *hspi, bmp390_reg_t reg, uint8_t *rx_data, uint8_t size)
{
    uint8_t rx_buf[2 + size]; /* Extra space for garbage data from sending reg addr */
    uint8_t tx_buf[2 + size];

    tx_buf[0] = SPI_READ_BIT | reg;

    /* Ensure that uninitialized data doesn't cause additional writes */
    for (uint8_t i = 0; i < size; ++i)
    {
        tx_buf[1 + i] = 0;
    }

    HAL_GPIO_WritePin(BARO1_CS_GPIO_Port, BARO1_CS_Pin, GPIO_PIN_RESET);
    HAL_StatusTypeDef spi_status = HAL_SPI_TransmitReceive(hspi, &tx_buf[0], &rx_buf[0], size + 2, SPI_TIMEOUT_MS);
    HAL_GPIO_WritePin(BARO1_CS_GPIO_Port, BARO1_CS_Pin, GPIO_PIN_SET);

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

static bmp390_result_t bmp390_write(SPI_HandleTypeDef *hspi, bmp390_reg_t reg, const uint8_t *tx_data)
{
    uint8_t tx_buf[2];

    tx_buf[0] = reg;
    tx_buf[1] = *tx_data;

    HAL_GPIO_WritePin(BARO1_CS_GPIO_Port, BARO1_CS_Pin, GPIO_PIN_RESET);
    HAL_StatusTypeDef spi_status = HAL_SPI_Transmit(hspi, &tx_buf[0], 2, SPI_TIMEOUT_MS);
    HAL_GPIO_WritePin(BARO1_CS_GPIO_Port, BARO1_CS_Pin, GPIO_PIN_SET);

    if (spi_status != HAL_OK)
    {
        return BMP390_SPI_FAIL;
    }

    return BMP390_SUCCESS;
}

static bmp390_result_t bmp390_get_calib_data(SPI_HandleTypeDef *hspi, bmp390_calib_data_s *calib_data)
{
    /* Each barometer has it's own calibration data from the factory, so they need to be stored seperately.
    We'll manually add a calibration after each one gets added */
    static bmp390_calib_data_s calib_1 = {0};

    /* Calibration to configure */
    bmp390_calib_data_s *calib;

    /* Check which spi peripheral is being used to check which sensor is being called. */
    if (hspi == &hspi1 && calib_1.configured)
    {
        *calib_data = calib_1;
        return BMP390_SUCCESS;
    }
    else
    {
        calib = &calib_1;
    }

    bmp390_calib_raw_u raw_data;
    BMP390_CHECK(bmp390_read(hspi, BMP390_REG_NVM_PAR_T1_L, raw_data.bytes, 21));

    calib->par_t1 = raw_data.par_t1 / pow(2.0, -8);
    calib->par_t2 = raw_data.par_t2 / pow(2.0, 30);
    calib->par_t3 = raw_data.par_t3 / pow(2.0, 48);

    calib->par_p1 = (raw_data.par_p1 - pow(2.0, 14)) / pow(2.0, 20);
    calib->par_p2 = (raw_data.par_p2 - pow(2.0, 14)) / pow(2.0, 29);
    calib->par_p3 = raw_data.par_p3 / pow(2.0, 32);
    calib->par_p4 = raw_data.par_p4 / pow(2.0, 37);
    calib->par_p5 = raw_data.par_p5 / pow(2.0, -3);
    calib->par_p6 = raw_data.par_p6 / pow(2.0, 6);
    calib->par_p7 = raw_data.par_p7 / pow(2.0, 8);
    calib->par_p8 = raw_data.par_p8 / pow(2.0, 15);
    calib->par_p9 = raw_data.par_p9 / pow(2.0, 48);
    calib->par_p10 = raw_data.par_p10 / pow(2.0, 48);
    calib->par_p11 = raw_data.par_p11 / pow(2.0, 65);
    calib->configured = 1;
    calib_data = calib;

    return BMP390_SUCCESS;
}
