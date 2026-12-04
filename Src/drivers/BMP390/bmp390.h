#ifndef BMP390_H
#define BMP390_H

#include "stm32h7xx_hal.h"

/* ENUMS AND STRUCT DEFINITIONS */
typedef enum
{
    BMP390_SUCCESS,
    BMP390_ERROR,
    BMP390_SPI_FAIL,
    BMP390_WRONG_DEVICE,
} bmp390_result_t;

/**
 * @brief UNFINISHED
 */
bmp390_result_t bmp390_init(SPI_HandleTypeDef *hspi);

/**
 * @brief UNFINISHED
 */
bmp390_result_t bmp390_get_pressure(SPI_HandleTypeDef *hspi, uint32_t *data);

#endif /* BMP390_H */
