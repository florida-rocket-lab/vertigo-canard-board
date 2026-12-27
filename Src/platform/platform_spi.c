#include "platform_spi.h"

#include "platform_stm32_utils.h"
#include "spi.h"
#include "gpio.h"

typedef struct
{
    SPI_HandleTypeDef *handle;
    GPIO_TypeDef *cs_port;
    uint16_t cs_pin;
    uint32_t timeout_ms;

} platform_spi_config_t;

static const platform_spi_config_t devices[] =
    {
        // [PLATFORM_SPI_BMP390_1] =
        //     {
        //         .handle = &hspi1,
        //         .cs_port = BMP390_1_CS_GPIO_Port,
        //         .cs_pin = BMP390_1_CS_Pin,
        //         .timeout_ms = 2u},

        /* Other devices */
};

platform_result_t platform_spi_read(platform_spi_device_t device_num, uint8_t *tx_data, uint8_t *rx_data, uint8_t size)
{
    HAL_GPIO_WritePin(devices[device_num].cs_port, devices[device_num].cs_pin, GPIO_PIN_RESET);
    HAL_StatusTypeDef spi_status = HAL_SPI_TransmitReceive(devices[device_num].handle, tx_data, rx_data, size, devices[device_num].timeout_ms);
    HAL_GPIO_WritePin(devices[device_num].cs_port, devices[device_num].cs_pin, GPIO_PIN_SET);

    return translate_hal_status(spi_status);
}

platform_result_t platform_spi_write(platform_spi_device_t device_num, const uint8_t *tx_data, uint8_t size)
{
    HAL_GPIO_WritePin(devices[device_num].cs_port, devices[device_num].cs_pin, GPIO_PIN_RESET);
    HAL_StatusTypeDef spi_status = HAL_SPI_Transmit(devices[device_num].handle, tx_data, size, devices[device_num].timeout_ms);
    HAL_GPIO_WritePin(devices[device_num].cs_port, devices[device_num].cs_pin, GPIO_PIN_SET);

    return translate_hal_status(spi_status);
}
