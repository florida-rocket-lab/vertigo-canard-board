#ifndef BMP390_SPI_H
#define BMP390_SPI_H

#include "bmp390_data.h"

bmp390_result_t bmp390_read(bmp390_reg_t reg, uint8_t *rx_data, uint8_t size);

bmp390_result_t bmp390_write(bmp390_reg_t reg, const uint8_t *tx_data);

#endif /* BMP390_SPI_H */