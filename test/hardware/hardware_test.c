#include <unity.h>
#include "hardware_test.h"
#include "lsm6_hw_fixture.h"
#include "test_lsm6_spi.h"
#include "test_lsm6_init.h"
#include "test_lsm6_get_data.h"
#include "test_lsm6_interrupt.h"
#include "test_lsm6_performance.h"

void setUp(void) {}
void tearDown(void) {}
void hardware_test_run(void)
{
    HAL_Delay(5000);
    UNITY_BEGIN();
    RUN_TEST(test_lsm6_spi_chip_id);
    RUN_TEST(test_lsm6_spi_burst);
    RUN_TEST(test_lsm6_spi_write);
    RUN_TEST(test_lsm6_spi_repeated);
    RUN_TEST(test_lsm6_init_config);
    RUN_TEST(test_lsm6_init_reset);
    RUN_TEST(test_lsm6_init_repeated);
    RUN_TEST(test_lsm6_get_data_stationary);
    RUN_TEST(test_lsm6_get_data_consecutive);
    RUN_TEST(test_lsm6_interrupt_rate);
    RUN_TEST(test_lsm6_interrupt_delayed);
    RUN_TEST(test_lsm6_performance_read);
    RUN_TEST(test_lsm6_performance_spi_read);
    UNITY_END();
}
