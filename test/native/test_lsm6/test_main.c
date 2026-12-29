#include "lsm6_test_helpers.h"
#include "test_spi.h"
#include "test_parsing.h"
#include "test_reset.h"
#include "test_init.h"
#include "test_get_data.h"
#include "test_interrupt.h"
#include "test_recovery.h"

void setUp(void) { mock_spi_reset(); mock_irq_reset(); mock_time_reset(); }
void tearDown(void) {}
int main(void)
{
    UNITY_BEGIN();
    RUN_TEST(test_spi_read_sizes);
    RUN_TEST(test_spi_invalid_read);
    RUN_TEST(test_spi_write_register);
    RUN_TEST(test_spi_errors_and_recovery);
    RUN_TEST(test_parse_mixed_axes);
    RUN_TEST(test_parse_boundaries);
    RUN_TEST(test_parse_zero);
    RUN_TEST(test_reset_polls_until_ready);
    RUN_TEST(test_reset_timeout);
    RUN_TEST(test_reset_timer_rollover);
    RUN_TEST(test_reset_null);
    RUN_TEST(test_init_success);
    RUN_TEST(test_init_null);
    RUN_TEST(test_init_wrong_device);
    RUN_TEST(test_init_spi_failure_each_step);
    RUN_TEST(test_init_readback_mismatch_each_register);
    RUN_TEST(test_get_data_invalid);
    RUN_TEST(test_get_data_idle);
    RUN_TEST(test_get_data_consecutive_samples);
    RUN_TEST(test_interrupt_latest_timestamp);
    RUN_TEST(test_interrupt_during_read);
    RUN_TEST(test_recovery_requires_new_interrupt);
    RUN_TEST(test_recovery_new_interrupt_during_failure);
    return UNITY_END();
}
