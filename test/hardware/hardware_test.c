#include <unity.h>
#include "stm32h7xx_hal.h"

#include "hardware_test.h"
#include "test_spi.h"
#include "test_performance.h"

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
    RUN_TEST(test_spi_read_multiple_bytes);
    RUN_TEST(test_spi_invalid_read_size);
    RUN_TEST(test_spi_repeated_reads);
    RUN_TEST(test_spi_write_register);

    RUN_TEST(test_performance_read);
    RUN_TEST(test_performance_spi_read);

    UNITY_END();
}