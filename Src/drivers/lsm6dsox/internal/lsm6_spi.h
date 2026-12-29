#ifndef LSM6_SPI_H
#define LSM6_SPI_H

#include "lsm6_data.h"
#include "platform_spi.h"

lsm6_result_t lsm6_read(platform_spi_device_t device, lsm6_reg_t reg, uint8_t *rx_data, uint16_t size);
lsm6_result_t lsm6_write(platform_spi_device_t device, lsm6_reg_t reg, const uint8_t tx_data);

#endif /* LSM6_SPI_H */