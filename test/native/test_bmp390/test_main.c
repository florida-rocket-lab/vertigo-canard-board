#include <unity.h>
#include "mock_platform_spi.h"
#include "mock_platform_irq.h"
#include "mock_platform_time.h"

#include "test_compensation.h"
#include "test_parsing.h"
#include "test_spi.h"
#include "test_init.h"
#include "test_get_data.h"
#include "test_interrupt.h"
#include "test_recovery.h"

void setUp(void)
{
    mock_spi_reset();
    mock_irq_reset();
    mock_time_reset();
}

void tearDown(void)
{
}

int main(void)
{
    UNITY_BEGIN();

    RUN_TEST(test_temperature_compensation);
    RUN_TEST(test_pressure_compensation);

    RUN_TEST(test_raw_data_byte_order);
    RUN_TEST(test_raw_data_zero);
    RUN_TEST(test_raw_data_maximum);
    RUN_TEST(test_raw_data_unsigned);

    RUN_TEST(test_calibration_temperature_coefficients);
    RUN_TEST(test_calibration_pressure_coefficients);

    RUN_TEST(test_spi_read_single_byte);
    RUN_TEST(test_spi_read_multiple_bytes);
    RUN_TEST(test_spi_read_maximum_size);
    RUN_TEST(test_spi_read_zero_size);
    RUN_TEST(test_spi_read_invalid_size);
    RUN_TEST(test_spi_read_null_pointer);
    RUN_TEST(test_spi_write_register);
    RUN_TEST(test_spi_write_null_pointer);
    RUN_TEST(test_spi_read_failure);
    RUN_TEST(test_spi_write_failure);
    RUN_TEST(test_spi_read_timeout);
    RUN_TEST(test_spi_write_timeout);
    RUN_TEST(test_spi_recovery_after_failure);

    RUN_TEST(test_init_success);
    RUN_TEST(test_init_wrong_device);
    RUN_TEST(test_init_readback_mismatch);
    RUN_TEST(test_init_config_error);
    RUN_TEST(test_init_spi_failure_each_step);
    RUN_TEST(test_reset_polls_until_ready);
    RUN_TEST(test_reset_timeout);
    RUN_TEST(test_reset_timer_rollover);
    RUN_TEST(test_reset_invalidates_driver);

    RUN_TEST(test_get_data_before_init);
    RUN_TEST(test_get_data_null);
    RUN_TEST(test_get_data_idle);
    RUN_TEST(test_get_data_consecutive_samples);

    RUN_TEST(test_interrupt_latest_timestamp);
    RUN_TEST(test_interrupt_overrun);
    RUN_TEST(test_interrupt_reset_clears_stale);
    RUN_TEST(test_interrupt_preserves_disabled_state);
    RUN_TEST(test_interrupt_timestamp_rollover);

    RUN_TEST(test_recovery_retry_without_interrupt);
    RUN_TEST(test_recovery_new_interrupt_during_failure);
    RUN_TEST(test_recovery_failed_reinit);
    RUN_TEST(test_recovery_irq_disabled);

    return UNITY_END();
}
