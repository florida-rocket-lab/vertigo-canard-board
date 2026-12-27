#include <unity.h>
#include "stm32h7xx_hal.h"

#include "hardware_test.h"
#include "test_platform.h"
#include "test_bmp390_spi.h"
#include "test_bmp390_init.h"
#include "test_bmp390_get_data.h"
#include "test_bmp390_performance.h"

void setUp(void)
{
}

void tearDown(void)
{
}

void hardware_test_run(void)
{
    HAL_Delay(5000);
    UNITY_BEGIN();

    UNITY_END();
}
