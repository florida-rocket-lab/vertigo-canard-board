#include <unity.h>
#include "stm32h7xx_hal.h"

#include "hardware_test.h"
#include "test_spi.h"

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

    RUN_TEST(test_spi_read_chip_id);

    UNITY_END();
}