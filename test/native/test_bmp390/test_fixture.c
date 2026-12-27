#include "test_fixture.h"
#include "bmp390_test_vectors.h"
#include <string.h>

void fixture_queue_byte(uint8_t value, platform_result_t result)
{
    const uint8_t rx[] = {0xAA, 0xBB, value};
    TEST_ASSERT_TRUE(mock_spi_queue_read(PLATFORM_SPI_BMP390_1, rx, sizeof(rx), result));
}
static void queue_write(void)
{
    TEST_ASSERT_TRUE(mock_spi_queue_write(PLATFORM_SPI_BMP390_1, 2, PLATFORM_SUCCESS));
}
static void queue_verify(uint8_t value)
{
    queue_write();
    fixture_queue_byte(value, PLATFORM_SUCCESS);
    fixture_queue_byte(0, PLATFORM_SUCCESS);
}
void fixture_queue_reset(void)
{
    fixture_queue_byte(0x60, PLATFORM_SUCCESS);
    queue_write();
    fixture_queue_byte(0x10, PLATFORM_SUCCESS);
}
void fixture_queue_init(void)
{
    fixture_queue_reset();
    queue_verify(0x00); /* OSR */
    queue_verify(0x00); /* ODR */
    queue_verify(0x00); /* CONFIG */
    queue_verify(0x42); /* INT_CTRL */
    uint8_t rx[23] = {0xAA, 0xBB};
    memcpy(rx + 2, raw_calibration.bytes, 21);
    TEST_ASSERT_TRUE(mock_spi_queue_read(PLATFORM_SPI_BMP390_1, rx, sizeof(rx), PLATFORM_SUCCESS));
    queue_verify(0x33); /* PWR_CTRL */
}
void fixture_init(void)
{
    fixture_queue_init();
    TEST_ASSERT_EQUAL(BMP390_SUCCESS, bmp390_init());
    fixture_assert_complete(19);
    mock_spi_reset();
    mock_irq_reset();
    mock_time_reset();
}
void fixture_queue_sample(unsigned index, platform_result_t result)
{
    TEST_ASSERT_TRUE(index < TEST_VECTOR_COUNT);
    uint32_t p = test_vectors[index].raw.pressure;
    uint32_t t = test_vectors[index].raw.temp;
    const uint8_t rx[] = {0xAA, 0xBB, (uint8_t)p, (uint8_t)(p >> 8), (uint8_t)(p >> 16),
                          (uint8_t)t, (uint8_t)(t >> 8), (uint8_t)(t >> 16)};
    TEST_ASSERT_TRUE(mock_spi_queue_read(PLATFORM_SPI_BMP390_1, rx, sizeof(rx), result));
}
void fixture_assert_sample(const bmp390_data *data, unsigned index, uint32_t timestamp)
{
    TEST_ASSERT_TRUE(index < TEST_VECTOR_COUNT);
    TEST_ASSERT_FLOAT_WITHIN(0.0001f, test_vectors[index].expected.temp_c, data->temp_c);
    TEST_ASSERT_FLOAT_WITHIN(0.1f, test_vectors[index].expected.pressure_pa, data->pressure_pa);
    TEST_ASSERT_EQUAL_UINT32(timestamp, data->timestamp);
}
void fixture_assert_tx(uint32_t index, mock_spi_operation_t op, uint8_t reg, uint8_t size, uint8_t value)
{
    const mock_spi_transaction_t *tx = mock_spi_get_transaction(index);
    TEST_ASSERT_NOT_NULL(tx);
    TEST_ASSERT_EQUAL(PLATFORM_SPI_BMP390_1, tx->device);
    TEST_ASSERT_EQUAL(op, tx->operation);
    TEST_ASSERT_EQUAL_UINT8(size, tx->size);
    TEST_ASSERT_EQUAL_HEX8(reg | (op == MOCK_SPI_READ ? 0x80 : 0), tx->tx_data[0]);
    if (op == MOCK_SPI_WRITE) { TEST_ASSERT_EQUAL_HEX8(value, tx->tx_data[1]); }
    else { for (uint8_t i = 1; i < size; ++i) { TEST_ASSERT_EQUAL_HEX8(0, tx->tx_data[i]); } }
}
void fixture_assert_complete(uint32_t count)
{
    TEST_ASSERT_FALSE(mock_spi_has_error());
    TEST_ASSERT_EQUAL_UINT32(0, mock_spi_get_pending_count());
    TEST_ASSERT_EQUAL_UINT32(count, mock_spi_get_call_count());
}
void fixture_assert_irq(bool enabled)
{
    TEST_ASSERT_FALSE(mock_irq_has_error());
    TEST_ASSERT_EQUAL_UINT32(0, mock_irq_get_critical_depth());
    TEST_ASSERT_EQUAL_UINT32(mock_irq_get_enter_count(), mock_irq_get_exit_count());
    TEST_ASSERT_EQUAL(enabled, mock_irq_is_enabled());
}
void fixture_assert_unchanged(const bmp390_data *data)
{
    TEST_ASSERT_EQUAL_FLOAT(-123.0f, data->temp_c);
    TEST_ASSERT_EQUAL_FLOAT(-456.0f, data->pressure_pa);
    TEST_ASSERT_EQUAL_UINT32(99, data->timestamp);
}
