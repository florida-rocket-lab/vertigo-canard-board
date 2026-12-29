#include "lsm6.h"
#include "lsm6_devices.h"
#include "gpio.h"
#include "tim.h"
#include "platform_spi.h"
#include "platform_time.h"

void HAL_GPIO_EXTI_Callback(uint16_t GPIO_Pin)
{
    if (GPIO_Pin == IMU1_INT_Pin)
    {
        lsm6_data_ready_isr(&IMU1, platform_get_time_us());
    }
}
