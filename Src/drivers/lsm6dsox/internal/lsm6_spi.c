#include "lsm6_spi.h"

#include <string.h>

#include "platform_spi.h"

/* Useful SPI macros */
#define SPI_READ_BIT (1 << 7)

#define LSM6_MAX_READ_SIZE 12u

lsm6_result_t lsm6_read(platform_spi_device_t device, lsm6_reg_t reg, uint8_t *rx_data, uint16_t size)
{
    if (rx_data == NULL ||
        size > LSM6_MAX_READ_SIZE ||
        size == 0u)
    {
        return LSM6_ERROR;
    }

    uint8_t rx_buf[LSM6_MAX_READ_SIZE + 1u]; /* Holds data from LSM6 regs */
    uint8_t tx_buf[LSM6_MAX_READ_SIZE + 1u]; /* Holds register + read bit */

    tx_buf[0] = SPI_READ_BIT | reg; /* Having the read bit tells the IMU that we want to only read */

    /* Ensure remaining tx_buf values don't cause unintended writes */
    memset(&tx_buf[1], 0, size);

    platform_result_t spi_status = platform_spi_read(device, &tx_buf[0], &rx_buf[0], 1 + size);

    if (spi_status != PLATFORM_SUCCESS)
    {

        return LSM6_SPI_FAIL;
    }

    memcpy(rx_data, &rx_buf[1], size);

    return LSM6_SUCCESS;
}

lsm6_result_t lsm6_write(platform_spi_device_t device, lsm6_reg_t reg, const uint8_t tx_data)
{
    uint8_t tx_buf[2];

    tx_buf[0] = reg;
    tx_buf[1] = tx_data;

    platform_result_t spi_status = platform_spi_write(device, &tx_buf[0], 2);

    if (spi_status != PLATFORM_SUCCESS)
    {
        return LSM6_SPI_FAIL;
    }

    return LSM6_SUCCESS;
}