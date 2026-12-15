#include "LSM6DSOX/lsm6dsox.h"
#include "gpio.h"
#include "tim.h"

void HAL_GPIO_EXTI_Callback(uint16_t GPIO_Pin)
{
    if (GPIO_Pin == IMU1_INT_Pin)
    {
        lsm6_data_ready_isr(__HAL_TIM_GET_COUNTER(&htim2));
    }
}
