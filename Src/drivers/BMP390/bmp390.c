#include "stm32h7xx_hal.h"
#include "bmp390_data.h"
#include "bmp390.h"

/* SPI MACROS */
#define SPI_READ_BIT (1<<7)
#define SPI_TIMEOUT_MS 10u

/* GPIO MACROS */
#define BARO1_CS_Pin GPIO_PIN_4
#define BARO1_CS_GPIO_Port GPIOC

#define BMP390_CHECK(CALL)                                      \
    do {                                                        \
        bmp390_result_t status = (CALL);                        \
        if (status != BMP390_SUCCESS) { return status; }        \
    } while (0)

/* STATIC FUNCTION DECLARATIONS */
static bmp390_result_t bmp390_read(SPI_HandleTypeDef *hspi, bmp390_reg_t reg, uint8_t *rx_data, uint8_t size);
static bmp390_result_t bmp390_write(SPI_HandleTypeDef *hspi, bmp390_reg_t reg, const uint8_t *tx_data);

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

    /* Perform a software reset */
    data = 0xB6;
    BMP390_CHECK(bmp390_write(hspi, BMP390_REG_CMD, &data));

    /* Enable pressure sensor and set power mode to normal */
    data = 0x31;
    BMP390_CHECK(bmp390_write(hspi, BMP390_REG_PWR_CTRL, &data));

    return BMP390_SUCCESS;
}

bmp390_result_t bmp390_get_raw_data(SPI_HandleTypeDef *hspi, uint32_t *data)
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
