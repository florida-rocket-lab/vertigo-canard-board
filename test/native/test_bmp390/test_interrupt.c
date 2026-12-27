#include "test_interrupt.h"
#include "test_fixture.h"
#include <stddef.h>

static void newer_interrupt(void)
{
    TEST_ASSERT_TRUE(mock_irq_is_enabled());
    bmp390_data_ready_isr(6000);
}

void test_interrupt_latest_timestamp(void)
{
    fixture_init();
    bmp390_data_ready_isr(1000);
    bmp390_data_ready_isr(6000);
    fixture_queue_sample(1, PLATFORM_SUCCESS);
    bmp390_data data;
    TEST_ASSERT_EQUAL(BMP390_SUCCESS, bmp390_get_data(&data));
    fixture_assert_sample(&data, 1, 6000);
    fixture_assert_complete(1);
}

void test_interrupt_overrun(void)
{
    fixture_init();
    bmp390_data_ready_isr(1000);
    fixture_queue_sample(0, PLATFORM_SUCCESS);
    TEST_ASSERT_TRUE(mock_spi_set_callback(0, newer_interrupt));
    bmp390_data data = TEST_SENTINEL;
    TEST_ASSERT_EQUAL(BMP390_DATA_NOT_READY, bmp390_get_data(&data));
    fixture_assert_unchanged(&data);
    fixture_queue_sample(1, PLATFORM_SUCCESS);
    TEST_ASSERT_EQUAL(BMP390_SUCCESS, bmp390_get_data(&data));
    fixture_assert_sample(&data, 1, 6000);
    fixture_assert_complete(2);
    fixture_assert_irq(true);
}

void test_interrupt_reset_clears_stale(void)
{
    fixture_init();
    bmp390_data_ready_isr(1000);
    fixture_queue_init();
    TEST_ASSERT_EQUAL(BMP390_SUCCESS, bmp390_init());
    bmp390_data data = TEST_SENTINEL;
    TEST_ASSERT_EQUAL(BMP390_DATA_NOT_READY, bmp390_get_data(&data));
    fixture_assert_unchanged(&data);
    fixture_assert_complete(19);
}

void test_interrupt_preserves_disabled_state(void)
{
    fixture_init();
    mock_irq_set_enabled(false);
    bmp390_data data = TEST_SENTINEL;
    TEST_ASSERT_EQUAL(BMP390_DATA_NOT_READY, bmp390_get_data(&data));
    fixture_assert_irq(false);
    mock_irq_set_enabled(true);
    bmp390_data_ready_isr(1000);
    mock_irq_set_enabled(false);
    fixture_queue_sample(0, PLATFORM_SUCCESS);
    TEST_ASSERT_EQUAL(BMP390_SUCCESS, bmp390_get_data(&data));
    fixture_assert_irq(false);
    fixture_assert_complete(1);
}

void test_interrupt_timestamp_rollover(void)
{
    fixture_init();
    bmp390_data data;
    fixture_queue_sample(0, PLATFORM_SUCCESS);
    bmp390_data_ready_isr(UINT32_MAX - 1u);
    TEST_ASSERT_EQUAL(BMP390_SUCCESS, bmp390_get_data(&data));
    fixture_assert_sample(&data, 0, UINT32_MAX - 1u);
    fixture_queue_sample(1, PLATFORM_SUCCESS);
    bmp390_data_ready_isr(3);
    TEST_ASSERT_EQUAL(BMP390_SUCCESS, bmp390_get_data(&data));
    fixture_assert_sample(&data, 1, 3);
    fixture_assert_complete(2);
}
