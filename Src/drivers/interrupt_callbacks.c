#include "BMP390/bmp390.h"
#include "gpio.h"

void HAL_GPIO_EXTI_Callback(uint16_t GPIO_Pin)
{
    if (GPIO_Pin == BARO_INT_Pin)
    {
        bmp390_data_ready_isr();
    }
}