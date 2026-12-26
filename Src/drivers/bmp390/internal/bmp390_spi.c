#include "bmp390_spi.h"
#include "spi.h"
#include <string.h>

/* MACROS */
#define SPI_PERIPHERAL hspi1
#define SPI_READ_BIT (1 << 7)

/*
 * A 1 ms HAL timeout can expire prematurely when a
 * transaction crosses a HAL tick boundary.
 *
 * A 2 ms timeout passed 100,000 consecutive read tests
 * without failures.
 */
#define SPI_TIMEOUT_MS 2u

#define BMP390_MAX_READ_SIZE 21u

bmp390_result_t bmp390_read(bmp390_reg_t reg, uint8_t *rx_data, uint8_t size)
{
    if ((rx_data == NULL) ||
        (size == 0u) ||
        (size > BMP390_MAX_READ_SIZE))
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

    memcpy(rx_data, &rx_buf[2], size);

    return BMP390_SUCCESS;
}

bmp390_result_t bmp390_write(bmp390_reg_t reg, const uint8_t *tx_data)
{
    if (tx_data == NULL)
    {
        return BMP390_ERROR;
    }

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