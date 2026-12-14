#ifndef BMP390_H
#define BMP390_H

#include "stm32h7xx_hal.h"
#include "bmp390_data.h"
#include <stdbool.h>

/* ENUMS AND STRUCT DEFINITIONS */
typedef enum
{
    BMP390_SUCCESS,
    BMP390_ERROR,
    /* Barometer is working but data has not been sent yet */
    BMP390_DATA_NOT_READY,
    BMP390_SPI_FAIL,
    BMP390_WRONG_DEVICE,
} bmp390_result_t;

typedef struct
{
    float temp_c;
    float pressure_pa;
    uint32_t timestamp;
} bmp390_data;

/**
 * @brief Initialize BMP390 to output pressure data.
 *
 * @param hspi Pointer to a `SPI_HandleTypeDef` used in SPI read/write operations.
 *
 * @retval 0 (BMP390_SUCCESS) - Successfully initialized.
 * @retval 1 (BMP390_ERROR) - `NULL` value on one or more parameters.
 * @retval 2 (BMP390_SPI_FAIL) - Failed at one of the SPI read/write operations.
 * @retval 3 (BMP390_WRONG_DEVICE) - Failed to read or verify the `CHIP_ID` matches the BMP390 DEVID.
 */
bmp390_result_t bmp390_init(SPI_HandleTypeDef *hspi);

bmp390_result_t bmp390_get_data(SPI_HandleTypeDef *hspi, bmp390_data *data);

void bmp390_data_ready_isr(uint32_t timestamp);

uint8_t bmp390_is_data_ready();

#endif /* BMP390_H */
