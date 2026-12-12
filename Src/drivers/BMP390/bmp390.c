#include "stm32h7xx_hal.h"
#include "bmp390_data.h"
#include "bmp390.h"
#include "spi.h"
#include <math.h>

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

/* STATIC FUNCTION DECLARATIONS */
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

    /* Enable pressure sensor and set power mode to normal */
    bmp390_pwr_ctrl_u pwr_config = {0};
    pwr_config.press_en = 1;
    pwr_config.temp_en = 1;
    pwr_config.mode = 0b11;
    BMP390_CHECK(bmp390_write(hspi, BMP390_REG_PWR_CTRL, &pwr_config.value));

    /* Gather pressure and temperature calibration coefficients from the sensor */
    bmp390_calib_data_s calib;
    bmp390_get_calib_data(hspi, &calib);

    return BMP390_SUCCESS;
}

bmp390_result_t bmp390_get_compensated_pressure(SPI_HandleTypeDef *hspi, float *data)
{
    if (hspi == NULL || data == NULL)
    {
        return BMP390_ERROR;
    }

    uint32_t raw_pressure;
    bmp390_get_raw_pressure(hspi, &raw_pressure);

    float temp;
    bmp390_get_compensated_temperature(hspi, &temp);

    bmp390_calib_data_s calib_data;
    bmp390_get_calib_data(hspi, &calib_data);

    /* Temporary variables */
    float partial_data1;
    float partial_data2;
    float partial_data3;
    float partial_data4;
    float partial_out1;
    float partial_out2;

    /* Calibration data */
    partial_data1 = calib_data.par_p6 * temp;
    partial_data2 = calib_data.par_p7 * (temp * temp);
    partial_data3 = calib_data.par_p8 * (temp * temp * temp);
    partial_out1 = calib_data.par_p5 + partial_data1 + partial_data2 + partial_data3;

    partial_data1 = calib_data.par_p2 * temp;
    partial_data2 = calib_data.par_p3 * (temp * temp);
    partial_data3 = calib_data.par_p4 * (temp * temp * temp);
    partial_out2 = (float)raw_pressure * (calib_data.par_p1 + partial_data1 + partial_data2 + partial_data3);

    partial_data1 = (float)raw_pressure * (float)raw_pressure;
    partial_data2 = calib_data.par_p9 + calib_data.par_p10 * temp;
    partial_data3 = partial_data1 * partial_data2;
    partial_data4 = partial_data3 + ((float)raw_pressure * (float)raw_pressure * (float)raw_pressure) * calib_data.par_p11;

    *data = partial_out1 + partial_out2 + partial_data4;

    return BMP390_SUCCESS;
}

bmp390_result_t bmp390_get_compensated_temperature(SPI_HandleTypeDef *hspi, float *data)
{
    uint32_t raw_temp;
    bmp390_calib_data_s calib_data;

    bmp390_get_calib_data(&hspi1, &calib_data);
    bmp390_get_raw_temperature(hspi, &raw_temp);

    float partial_data1;
    float partial_data2;

    partial_data1 = (float)(raw_temp - calib_data.par_t1);
    partial_data2 = (float)(partial_data1 * calib_data.par_t2);

    *data = partial_data2 + (partial_data1 * partial_data1) * calib_data.par_t3;

    return BMP390_SUCCESS;
}

bmp390_result_t bmp390_get_raw_pressure(SPI_HandleTypeDef *hspi, uint32_t *data)
{
    if (hspi == NULL || data == NULL)
    {
        return BMP390_ERROR;
    }

    uint8_t rx_data[3];
    BMP390_CHECK(bmp390_read(hspi, BMP390_REG_DATA_0, &rx_data[0], 3));

    *data = ((uint32_t)rx_data[2] << 16) | ((uint32_t)rx_data[1] << 8) | (uint32_t)rx_data[0];

    return BMP390_SUCCESS;
}

bmp390_result_t bmp390_get_raw_temperature(SPI_HandleTypeDef *hspi, uint32_t *data)
{
    if (hspi == NULL || data == NULL)
    {
        return BMP390_ERROR;
    }

    uint8_t rx_data[3];
    BMP390_CHECK(bmp390_read(hspi, BMP390_REG_DATA_3, &rx_data[0], 3));

    *data = ((uint32_t)rx_data[2] << 16) | ((uint32_t)rx_data[1] << 8) | (uint32_t)rx_data[0];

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
