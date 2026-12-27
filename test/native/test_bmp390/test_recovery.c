#include "test_recovery.h"
#include "test_fixture.h"
#include <stddef.h>

static void newer_interrupt(void)
{
    TEST_ASSERT_TRUE(mock_irq_is_enabled());
    bmp390_data_ready_isr(6000);
}

void test_recovery_retry_without_interrupt(void)
{
    fixture_init();
    bmp390_data_ready_isr(1000);
    bmp390_data data = TEST_SENTINEL;
    fixture_queue_sample(0, PLATFORM_ERROR);
    fixture_queue_sample(0, PLATFORM_TIMEOUT);
    fixture_queue_sample(0, PLATFORM_SUCCESS);
    for (unsigned i = 0; i < 2; ++i)
    {
        TEST_ASSERT_EQUAL(BMP390_SPI_FAIL, bmp390_get_data(&data));
        fixture_assert_unchanged(&data);
        fixture_assert_irq(true);
    }
    TEST_ASSERT_EQUAL(BMP390_SUCCESS, bmp390_get_data(&data));
    fixture_assert_sample(&data, 0, 1000);
    fixture_assert_complete(3);
}

void test_recovery_new_interrupt_during_failure(void)
{
    fixture_init();
    bmp390_data_ready_isr(1000);
    fixture_queue_sample(0, PLATFORM_TIMEOUT);
    TEST_ASSERT_TRUE(mock_spi_set_callback(0, newer_interrupt));
    bmp390_data data = TEST_SENTINEL;
    TEST_ASSERT_EQUAL(BMP390_SPI_FAIL, bmp390_get_data(&data));
    fixture_assert_unchanged(&data);
    fixture_queue_sample(1, PLATFORM_SUCCESS);
    TEST_ASSERT_EQUAL(BMP390_SUCCESS, bmp390_get_data(&data));
    fixture_assert_sample(&data, 1, 6000);
    fixture_assert_complete(2);
    fixture_assert_irq(true);
}

void test_recovery_failed_reinit(void)
{
    fixture_init();
    fixture_queue_byte(0, PLATFORM_ERROR);
    TEST_ASSERT_EQUAL(BMP390_SPI_FAIL, bmp390_init());
    bmp390_data data = TEST_SENTINEL;
    TEST_ASSERT_EQUAL(BMP390_NOT_INITIALIZED, bmp390_get_data(&data));
    fixture_assert_unchanged(&data);
    fixture_assert_complete(1);
    mock_spi_reset();
    fixture_init();
    bmp390_data_ready_isr(1000);
    fixture_queue_sample(2, PLATFORM_SUCCESS);
    TEST_ASSERT_EQUAL(BMP390_SUCCESS, bmp390_get_data(&data));
    fixture_assert_sample(&data, 2, 1000);
    fixture_assert_complete(1);
}

void test_recovery_irq_disabled(void)
{
    fixture_init();
    bmp390_data_ready_isr(1000);
    mock_irq_set_enabled(false);
    fixture_queue_sample(0, PLATFORM_ERROR);
    bmp390_data data = TEST_SENTINEL;
    TEST_ASSERT_EQUAL(BMP390_SPI_FAIL, bmp390_get_data(&data));
    fixture_assert_unchanged(&data);
    fixture_assert_irq(false);
    fixture_assert_complete(1);
}
