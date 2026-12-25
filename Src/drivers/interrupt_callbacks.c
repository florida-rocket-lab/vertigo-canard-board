#include "bmp390.h"
#include "bmp390_spi.h"
#include "spi.h"
#include "gpio.h"
#include "tim.h"

void HAL_GPIO_EXTI_Callback(uint16_t GPIO_Pin)
{
    if (GPIO_Pin == BMP390_1_INT_Pin)
    {
        bmp390_data_ready_isr(__HAL_TIM_GET_COUNTER(&htim2));
    }
}