#include <unity.h>
#include <stddef.h>
#include "test_spi.h"
#include "bmp390_spi.h"
#include "mock_platform_spi.h"

/* Check both the recorded transaction and the mock's expectations. */
static void assert_transaction(uint32_t index, mock_spi_operation_t operation,
                               const uint8_t *expected_tx, uint8_t size)
{
    const mock_spi_transaction_t *transaction = mock_spi_get_transaction(index);
    TEST_ASSERT_NOT_NULL(transaction);
    TEST_ASSERT_EQUAL(PLATFORM_SPI_BMP390_1, transaction->device);
    TEST_ASSERT_EQUAL(operation, transaction->operation);
    TEST_ASSERT_EQUAL_UINT8(size, transaction->size);
    TEST_ASSERT_EQUAL_HEX8_ARRAY(expected_tx, transaction->tx_data, size);
}

static void assert_mock_complete(uint32_t count)
{
    TEST_ASSERT_FALSE(mock_spi_has_error());
    TEST_ASSERT_EQUAL_UINT32(0u, mock_spi_get_pending_count());
    TEST_ASSERT_EQUAL_UINT32(count, mock_spi_get_call_count());
}

void test_spi_read_single_byte(void)
{
    const uint8_t response[] = {0xAA, 0xBB, 0x60};
    const uint8_t expected_tx[] = {0x80, 0x00, 0x00};
    uint8_t output = 0;

    TEST_ASSERT_TRUE(mock_spi_queue_read(PLATFORM_SPI_BMP390_1,
        response, sizeof(response), PLATFORM_SUCCESS));
    TEST_ASSERT_EQUAL(BMP390_SUCCESS, bmp390_read(0x00, &output, 1));
    TEST_ASSERT_EQUAL_HEX8(0x60, output);
    assert_transaction(0, MOCK_SPI_READ, expected_tx, sizeof(expected_tx));
    assert_mock_complete(1);
}

void test_spi_read_multiple_bytes(void)
{
    const uint8_t response[] = {0xAA, 0xBB, 0x12, 0x34, 0x56, 0x78, 0x9A, 0xBC};
    const uint8_t expected_tx[8] = {0x84};
    uint8_t output[8] = {0xCC, 0, 0, 0, 0, 0, 0, 0xDD};

    TEST_ASSERT_TRUE(mock_spi_queue_read(PLATFORM_SPI_BMP390_1,
        response, sizeof(response), PLATFORM_SUCCESS));
    TEST_ASSERT_EQUAL(BMP390_SUCCESS, bmp390_read(0x04, &output[1], 6));
    TEST_ASSERT_EQUAL_HEX8_ARRAY(&response[2], &output[1], 6);
    TEST_ASSERT_EQUAL_HEX8(0xCC, output[0]);
    TEST_ASSERT_EQUAL_HEX8(0xDD, output[7]);
    assert_transaction(0, MOCK_SPI_READ, expected_tx, sizeof(expected_tx));
    assert_mock_complete(1);
}

void test_spi_read_maximum_size(void)
{
    uint8_t response[23] = {0xAA, 0xBB};
    const uint8_t expected_tx[23] = {0xB1};
    uint8_t output[21] = {0};
    for (uint8_t i = 0; i < sizeof(output); ++i)
    {
        response[i + 2u] = (uint8_t)(i + 1u);
    }

    TEST_ASSERT_TRUE(mock_spi_queue_read(PLATFORM_SPI_BMP390_1,
        response, sizeof(response), PLATFORM_SUCCESS));
    TEST_ASSERT_EQUAL(BMP390_SUCCESS, bmp390_read(0x31, output, sizeof(output)));
    TEST_ASSERT_EQUAL_HEX8_ARRAY(&response[2], output, sizeof(output));
    assert_transaction(0, MOCK_SPI_READ, expected_tx, sizeof(expected_tx));
    assert_mock_complete(1);
}

void test_spi_read_zero_size(void)
{
    uint8_t output = 0xCC;
    TEST_ASSERT_EQUAL(BMP390_ERROR, bmp390_read(0x04, &output, 0));
    TEST_ASSERT_EQUAL_HEX8(0xCC, output);
    assert_mock_complete(0);
}

void test_spi_read_invalid_size(void)
{
    uint8_t output[22] = {0};
    const uint8_t expected[22] = {0};
    TEST_ASSERT_EQUAL(BMP390_ERROR, bmp390_read(0x31, output, sizeof(output)));
    TEST_ASSERT_EQUAL_HEX8_ARRAY(expected, output, sizeof(output));
    assert_mock_complete(0);
}

void test_spi_read_null_pointer(void)
{
    TEST_ASSERT_EQUAL(BMP390_ERROR, bmp390_read(0x04, NULL, 1));
    assert_mock_complete(0);
}

void test_spi_write_register(void)
{
    const uint8_t value = 0x33;
    const uint8_t expected_tx[] = {0x1B, 0x33};
    TEST_ASSERT_TRUE(mock_spi_queue_write(PLATFORM_SPI_BMP390_1,
        sizeof(expected_tx), PLATFORM_SUCCESS));
    TEST_ASSERT_EQUAL(BMP390_SUCCESS, bmp390_write(0x1B, &value));
    assert_transaction(0, MOCK_SPI_WRITE, expected_tx, sizeof(expected_tx));
    assert_mock_complete(1);
}

void test_spi_write_null_pointer(void)
{
    TEST_ASSERT_EQUAL(BMP390_ERROR, bmp390_write(0x1B, NULL));
    assert_mock_complete(0);
}

static void assert_read_failure(platform_result_t result)
{
    const uint8_t expected_tx[8] = {0x84};
    const uint8_t expected_output[] = {1, 2, 3, 4, 5, 6};
    uint8_t output[] = {1, 2, 3, 4, 5, 6};
    TEST_ASSERT_TRUE(mock_spi_queue_read(PLATFORM_SPI_BMP390_1,
        NULL, sizeof(expected_tx), result));
    TEST_ASSERT_EQUAL(BMP390_SPI_FAIL, bmp390_read(0x04, output, sizeof(output)));
    TEST_ASSERT_EQUAL_HEX8_ARRAY(expected_output, output, sizeof(output));
    assert_transaction(0, MOCK_SPI_READ, expected_tx, sizeof(expected_tx));
    assert_mock_complete(1);
}

static void assert_write_failure(platform_result_t result)
{
    const uint8_t value = 0x33;
    const uint8_t expected_tx[] = {0x1B, 0x33};
    TEST_ASSERT_TRUE(mock_spi_queue_write(PLATFORM_SPI_BMP390_1,
        sizeof(expected_tx), result));
    TEST_ASSERT_EQUAL(BMP390_SPI_FAIL, bmp390_write(0x1B, &value));
    assert_transaction(0, MOCK_SPI_WRITE, expected_tx, sizeof(expected_tx));
    assert_mock_complete(1);
}

void test_spi_read_failure(void)
{
    assert_read_failure(PLATFORM_ERROR);
}

void test_spi_write_failure(void)
{
    assert_write_failure(PLATFORM_ERROR);
}

void test_spi_read_timeout(void)
{
    assert_read_failure(PLATFORM_TIMEOUT);
}

void test_spi_write_timeout(void)
{
    assert_write_failure(PLATFORM_TIMEOUT);
}

void test_spi_recovery_after_failure(void)
{
    const uint8_t response[] = {0xAA, 0xBB, 0x60};
    const uint8_t expected_tx[] = {0x80, 0, 0};
    uint8_t output = 0xCC;
    TEST_ASSERT_TRUE(mock_spi_queue_read(PLATFORM_SPI_BMP390_1,
        NULL, sizeof(response), PLATFORM_ERROR));
    TEST_ASSERT_TRUE(mock_spi_queue_read(PLATFORM_SPI_BMP390_1,
        response, sizeof(response), PLATFORM_SUCCESS));
    TEST_ASSERT_EQUAL(BMP390_SPI_FAIL, bmp390_read(0x00, &output, 1));
    TEST_ASSERT_EQUAL_HEX8(0xCC, output);
    TEST_ASSERT_EQUAL(BMP390_SUCCESS, bmp390_read(0x00, &output, 1));
    TEST_ASSERT_EQUAL_HEX8(0x60, output);
    assert_transaction(0, MOCK_SPI_READ, expected_tx, sizeof(expected_tx));
    assert_transaction(1, MOCK_SPI_READ, expected_tx, sizeof(expected_tx));
    assert_mock_complete(2);
}
