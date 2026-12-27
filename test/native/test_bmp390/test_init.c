#include "test_init.h"
#include "test_fixture.h"
#include <stddef.h>

static void assert_uninitialized(void)
{
    bmp390_data data = TEST_SENTINEL;
    TEST_ASSERT_EQUAL(BMP390_NOT_INITIALIZED, bmp390_get_data(&data));
    fixture_assert_unchanged(&data);
}
static void advance_timeout(void) { mock_time_advance_ms(1000); }

void test_init_success(void)
{
    fixture_queue_init();
    TEST_ASSERT_EQUAL(BMP390_SUCCESS, bmp390_init());
    fixture_assert_complete(19);
    fixture_assert_tx(0, MOCK_SPI_READ, 0x00, 3, 0);
    fixture_assert_tx(1, MOCK_SPI_WRITE, 0x7E, 2, 0xB6);
    fixture_assert_tx(2, MOCK_SPI_READ, 0x03, 3, 0);
    const uint8_t regs[] = {0x1C, 0x1D, 0x1F, 0x19, 0x1B};
    const uint8_t values[] = {0, 0, 0, 0x42, 0x33};
    for (unsigned i = 0; i < 5; ++i)
    {
        uint32_t j = 3 + 3*i + (i == 4 ? 1 : 0);
        fixture_assert_tx(j, MOCK_SPI_WRITE, regs[i], 2, values[i]);
        fixture_assert_tx(j+1, MOCK_SPI_READ, regs[i], 3, 0);
        fixture_assert_tx(j+2, MOCK_SPI_READ, 0x02, 3, 0);
    }
    fixture_assert_tx(15, MOCK_SPI_READ, 0x31, 23, 0);
    TEST_ASSERT_EQUAL_UINT32(1, mock_time_get_delay_ms_count());
    TEST_ASSERT_EQUAL_UINT32(5, mock_time_get_last_delay_ms());
    fixture_assert_irq(true);
}

void test_init_wrong_device(void)
{
    fixture_queue_byte(0xFF, PLATFORM_SUCCESS);
    TEST_ASSERT_EQUAL(BMP390_WRONG_DEVICE, bmp390_init());
    fixture_assert_complete(1);
    assert_uninitialized();
}

void test_init_readback_mismatch(void)
{
    fixture_queue_reset();
    TEST_ASSERT_TRUE(mock_spi_queue_write(PLATFORM_SPI_BMP390_1, 2, PLATFORM_SUCCESS));
    fixture_queue_byte(0x01, PLATFORM_SUCCESS);
    TEST_ASSERT_EQUAL(BMP390_ERROR, bmp390_init());
    fixture_assert_complete(5);
    assert_uninitialized();
}

void test_init_config_error(void)
{
    fixture_queue_reset();
    TEST_ASSERT_TRUE(mock_spi_queue_write(PLATFORM_SPI_BMP390_1, 2, PLATFORM_SUCCESS));
    fixture_queue_byte(0, PLATFORM_SUCCESS);
    fixture_queue_byte(0x04, PLATFORM_SUCCESS);
    TEST_ASSERT_EQUAL(BMP390_SPI_FAIL, bmp390_init());
    fixture_assert_complete(6);
    assert_uninitialized();
}

void test_init_spi_failure_each_step(void)
{
    /* Inject failure at every transaction in the successful init sequence. */
    for (unsigned fail = 0; fail < 19; ++fail)
    {
        mock_spi_reset();
        mock_time_reset();
        for (unsigned i = 0; i <= fail; ++i)
        {
            platform_result_t result = i == fail ? PLATFORM_ERROR : PLATFORM_SUCCESS;
            if (i == 1 || i == 3 || i == 6 || i == 9 || i == 12 || i == 16)
                TEST_ASSERT_TRUE(mock_spi_queue_write(PLATFORM_SPI_BMP390_1, 2, result));
            else if (i == 15)
                TEST_ASSERT_TRUE(mock_spi_queue_read(PLATFORM_SPI_BMP390_1, NULL, 23, result));
            else
                fixture_queue_byte(i == 0 ? 0x60 : i == 2 ? 0x10 : i == 13 ? 0x42 : i == 17 ? 0x33 : 0, result);
        }
        TEST_ASSERT_EQUAL(BMP390_SPI_FAIL, bmp390_init());
        fixture_assert_complete(fail + 1);
        assert_uninitialized();
    }
}

void test_reset_polls_until_ready(void)
{
    fixture_queue_byte(0x60, PLATFORM_SUCCESS);
    TEST_ASSERT_TRUE(mock_spi_queue_write(PLATFORM_SPI_BMP390_1, 2, PLATFORM_SUCCESS));
    fixture_queue_byte(0, PLATFORM_SUCCESS);
    fixture_queue_byte(0x10, PLATFORM_SUCCESS);
    TEST_ASSERT_EQUAL(BMP390_SUCCESS, bmp390_reset());
    fixture_assert_complete(4);
    TEST_ASSERT_EQUAL_UINT32(2, mock_time_get_delay_ms_count());
    TEST_ASSERT_EQUAL_UINT64(10000, mock_time_get_total_delay_us());
}

void test_reset_timeout(void)
{
    fixture_queue_byte(0x60, PLATFORM_SUCCESS);
    TEST_ASSERT_TRUE(mock_spi_queue_write(PLATFORM_SPI_BMP390_1, 2, PLATFORM_SUCCESS));
    fixture_queue_byte(0, PLATFORM_SUCCESS);
    TEST_ASSERT_TRUE(mock_spi_set_callback(2, advance_timeout));
    TEST_ASSERT_EQUAL(BMP390_ERROR, bmp390_reset());
    fixture_assert_complete(3);
    assert_uninitialized();
}

void test_reset_timer_rollover(void)
{
    mock_time_set_us((uint64_t)(UINT32_MAX - 2u) * 1000u);
    fixture_queue_byte(0x60, PLATFORM_SUCCESS);
    TEST_ASSERT_TRUE(mock_spi_queue_write(PLATFORM_SPI_BMP390_1, 2, PLATFORM_SUCCESS));
    fixture_queue_byte(0, PLATFORM_SUCCESS);
    fixture_queue_byte(0x10, PLATFORM_SUCCESS);
    TEST_ASSERT_EQUAL(BMP390_SUCCESS, bmp390_reset());
    fixture_assert_complete(4);
}

void test_reset_invalidates_driver(void)
{
    fixture_init();
    fixture_queue_reset();
    TEST_ASSERT_EQUAL(BMP390_SUCCESS, bmp390_reset());
    fixture_assert_complete(3);
    assert_uninitialized();
}
