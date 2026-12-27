#ifndef PLATFORM_STM32_UTILS_H
#define PLATFORM_STM32_UTILS_H

#include "platform_types.h"
#include "stm32h7xx_hal.h"

platform_result_t translate_hal_status(
    HAL_StatusTypeDef status)
{
    switch (status)
    {
    case HAL_OK:
        return PLATFORM_SUCCESS;

    case HAL_BUSY:
        return PLATFORM_BUSY;

    case HAL_TIMEOUT:
        return PLATFORM_TIMEOUT;

    case HAL_ERROR:
    default:
        return PLATFORM_ERROR;
    }
}

#endif /* PLATFORM_STM32_UTILS_H */