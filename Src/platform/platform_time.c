#include "platform_time.h"

#include "tim.h"
#include "stm32h7xx_hal.h"

uint32_t platform_get_time_us(void)
{
    return __HAL_TIM_GET_COUNTER(&htim2);
}

uint32_t platform_get_time_ms(void)
{
    return HAL_GetTick();
}

void platform_delay_us(uint32_t us)
{
    uint32_t start = platform_get_time_us();

    while ((uint32_t)(platform_get_time_us() - start) < us)
    {
        /* Busy wait */
    }
}

void platform_delay_ms(uint32_t ms)
{
    HAL_Delay(ms);
}