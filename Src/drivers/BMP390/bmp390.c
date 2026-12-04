#include "stm32h7xx_hal.h"
#include "bmp390_data.h"
#include "bmp390.h"

#define SPI_READ_BIT (1<<7)
#define SPI_TIMEOUT_MS 10u

#define SPI_CHECK(CALL)                                         \
    do {                                                        \
        HAL_StatusTypeDef status = (CALL);                      \
        if (status != HAL_OK) { return BMP390_SPI_FAIL; }       \
    } while (0)

#define BMP390_CHECK(CALL)                                      \
    do {                                                        \
        bmp390_result_t status = (CALL);                        \
        if (status != BMP390_SUCCESS) { return status; }        \
    } while (0)

static bmp390_result_t bmp390_read(SPI_HandleTypeDef *hspi, bmp390_reg_t reg, uint8_t *rx_data, uint8_t size);
static bmp390_result_t bmp390_write(SPI_HandleTypeDef *hspi, bmp390_reg_t reg, const uint8_t *tx_data);

bmp390_result_t bmp390_init(SPI_HandleTypeDef *hspi) 
{
    uint8_t data;
    BMP390_CHECK(bmp390_read(hspi, BMP390_REG_CHIP_ID, &data, 1));

    if (data != BMP390_DEVID) 
    {
        return BMP390_WRONG_DEVICE;
    }

    return BMP390_SUCCESS;
}

bmp390_result_t bmp390_get_pressure(SPI_HandleTypeDef *hspi, uint32_t *data)
{
    return BMP390_SUCCESS;
}

static bmp390_result_t bmp390_read(SPI_HandleTypeDef *hspi, bmp390_reg_t reg, uint8_t *rx_data, uint8_t size) 
{
    uint8_t rx_buf[2 + size]; /* Extra space for garbage data from sending reg addr */
    uint8_t tx_buf[2 + size];

    tx_buf[0] = SPI_READ_BIT | reg;

    /* Ensure that uninitialized doesn't cause additional writes */
    for (uint8_t i = 0; i < size; ++i) 
    {
        tx_buf[1 + i] = 0;
    }

    SPI_CHECK(HAL_SPI_TransmitReceive(hspi, &tx_buf[0], &rx_buf[0], size + 2, SPI_TIMEOUT_MS));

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

    SPI_CHECK(HAL_SPI_Transmit(hspi, &tx_buf[0], 2, SPI_TIMEOUT_MS));

    return BMP390_SUCCESS;
}
