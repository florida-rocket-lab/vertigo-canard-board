#ifndef PLATFORM_SPI_H
#define PLATFORM_SPI_H

#include <stdint.h>
#include "platform_types.h"

typedef enum
{
    PLATFORM_SPI_LSM6DSOX_1,

    PLATFORM_SPI_DEVICE_COUNT

} platform_spi_device_t;

platform_result_t platform_spi_read(platform_spi_device_t device_num, uint8_t *tx_data, uint8_t *rx_data, uint8_t size);
platform_result_t platform_spi_write(platform_spi_device_t device_num, const uint8_t *tx_data, uint8_t size);

#endif /* PLATFORM_SPI_H */