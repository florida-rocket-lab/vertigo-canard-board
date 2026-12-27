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

    RUN_TEST(test_platform_timer_rate);
    RUN_TEST(test_platform_irq_restore);

    RUN_TEST(test_bmp390_spi_read_chip_id);
    RUN_TEST(test_bmp390_spi_read_multiple_bytes);
    RUN_TEST(test_bmp390_spi_repeated_reads);
    RUN_TEST(test_bmp390_spi_write_register);

    RUN_TEST(test_bmp390_init_success);
    RUN_TEST(test_bmp390_init_configuration);
    RUN_TEST(test_bmp390_init_repeated);

    RUN_TEST(test_bmp390_get_data_success);
    RUN_TEST(test_bmp390_get_data_consecutive);
    RUN_TEST(test_bmp390_get_data_timestamp_period);
    RUN_TEST(test_bmp390_get_data_delayed);
    RUN_TEST(test_bmp390_timestamp_freshness);
    RUN_TEST(test_bmp390_get_data_reset_after_acquisition);

    RUN_TEST(test_bmp390_performance_read);
    RUN_TEST(test_bmp390_performance_spi_read);

    UNITY_END();
}
