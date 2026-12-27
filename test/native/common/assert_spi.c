#include "assert_spi.h"
#include <unity.h>

void assert_spi_transaction(uint32_t index, platform_spi_device_t device,
                            mock_spi_operation_t operation,
                               const uint8_t *expected_tx, uint8_t size)
{
    const mock_spi_transaction_t *transaction = mock_spi_get_transaction(index);
    TEST_ASSERT_NOT_NULL(transaction);
    TEST_ASSERT_EQUAL(device, transaction->device);
    TEST_ASSERT_EQUAL(operation, transaction->operation);
    TEST_ASSERT_EQUAL_UINT8(size, transaction->size);
    TEST_ASSERT_EQUAL_HEX8_ARRAY(expected_tx, transaction->tx_data, size);
}

void assert_spi_complete(uint32_t count)
{
    TEST_ASSERT_FALSE(mock_spi_has_error());
    TEST_ASSERT_EQUAL_UINT32(0u, mock_spi_get_pending_count());
    TEST_ASSERT_EQUAL_UINT32(count, mock_spi_get_call_count());
}

