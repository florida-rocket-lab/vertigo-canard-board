#include "test_get_data.h"
#include "test_fixture.h"
#include <stddef.h>

void test_get_data_before_init(void)
{
    fixture_queue_reset();
    TEST_ASSERT_EQUAL(BMP390_SUCCESS, bmp390_reset());
    mock_spi_reset();
    bmp390_data data = TEST_SENTINEL;
    TEST_ASSERT_EQUAL(BMP390_NOT_INITIALIZED, bmp390_get_data(&data));
    fixture_assert_unchanged(&data);
    fixture_assert_complete(0);
}

void test_get_data_null(void)
{
    fixture_init();
    bmp390_data_ready_isr(100);
    TEST_ASSERT_EQUAL(BMP390_ERROR, bmp390_get_data(NULL));
    fixture_assert_complete(0);
    fixture_queue_sample(0, PLATFORM_SUCCESS);
    bmp390_data data;
    TEST_ASSERT_EQUAL(BMP390_SUCCESS, bmp390_get_data(&data));
    fixture_assert_sample(&data, 0, 100);
    fixture_assert_complete(1);
}

void test_get_data_idle(void)
{
    fixture_init();
    bmp390_data data = TEST_SENTINEL;
    TEST_ASSERT_EQUAL(BMP390_DATA_NOT_READY, bmp390_get_data(&data));
    fixture_assert_unchanged(&data);
    fixture_assert_complete(0);
    fixture_assert_irq(true);
}

void test_get_data_consecutive_samples(void)
{
    fixture_init();
    for (unsigned i = 0; i < 5; ++i)
    {
        bmp390_data data = TEST_SENTINEL;
        uint32_t timestamp = 1000 + 5000 * i;
        fixture_queue_sample(i, PLATFORM_SUCCESS);
        bmp390_data_ready_isr(timestamp);
        TEST_ASSERT_EQUAL(BMP390_SUCCESS, bmp390_get_data(&data));
        fixture_assert_sample(&data, i, timestamp);
        fixture_assert_tx(i, MOCK_SPI_READ, 0x04, 8, 0);
        TEST_ASSERT_EQUAL(BMP390_DATA_NOT_READY, bmp390_get_data(&data));
        fixture_assert_sample(&data, i, timestamp);
    }
    fixture_assert_complete(5);
    fixture_assert_irq(true);
}
