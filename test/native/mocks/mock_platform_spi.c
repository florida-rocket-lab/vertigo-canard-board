#include "mock_platform_spi.h"

#include <string.h>
#include <stddef.h>

typedef struct
{
    platform_spi_device_t device;
    mock_spi_operation_t operation;
    platform_result_t result;

    uint8_t rx_data[MOCK_SPI_MAX_TRANSFER_SIZE];
    uint8_t size;

    mock_spi_callback_t callback;

} mock_spi_response_t;

/* Expected transactions */

static mock_spi_response_t responses[MOCK_SPI_MAX_TRANSACTIONS];

static uint32_t response_count;
static uint32_t response_index;

/* Recorded transactions */

static mock_spi_transaction_t transactions[MOCK_SPI_MAX_TRANSACTIONS];

static uint32_t transaction_count;

/* Mock error state */

static bool mock_error;

/* Internal functions */

static bool mock_spi_queue_response(
    platform_spi_device_t device,
    mock_spi_operation_t operation,
    const uint8_t *rx_data,
    uint8_t size,
    platform_result_t result);

static platform_result_t mock_spi_execute(
    platform_spi_device_t device,
    mock_spi_operation_t operation,
    const uint8_t *tx_data,
    uint8_t *rx_data,
    uint8_t size);

/* Public mock functions */

void mock_spi_reset(void)
{
    response_count = 0u;
    response_index = 0u;
    transaction_count = 0u;
    mock_error = false;

    memset(responses, 0, sizeof(responses));
    memset(transactions, 0, sizeof(transactions));
}

bool mock_spi_queue_read(
    platform_spi_device_t device,
    const uint8_t *rx_data,
    uint8_t size,
    platform_result_t result)
{
    return mock_spi_queue_response(
        device,
        MOCK_SPI_READ,
        rx_data,
        size,
        result);
}

bool mock_spi_queue_write(
    platform_spi_device_t device,
    uint8_t size,
    platform_result_t result)
{
    return mock_spi_queue_response(
        device,
        MOCK_SPI_WRITE,
        NULL,
        size,
        result);
}

bool mock_spi_set_callback(
    uint32_t index,
    mock_spi_callback_t callback)
{
    if (index >= response_count || index < response_index)
    {
        mock_error = true;
        return false;
    }

    responses[index].callback = callback;

    return true;
}

uint32_t mock_spi_get_call_count(void)
{
    return transaction_count;
}

uint32_t mock_spi_get_pending_count(void)
{
    return response_count - response_index;
}

bool mock_spi_has_error(void)
{
    return mock_error;
}

const mock_spi_transaction_t *mock_spi_get_transaction(
    uint32_t index)
{
    if (index >= transaction_count)
    {
        return NULL;
    }

    return &transactions[index];
}

/* Platform SPI implementations */

platform_result_t platform_spi_read(
    platform_spi_device_t device_num,
    uint8_t *tx_data,
    uint8_t *rx_data,
    uint8_t size)
{
    return mock_spi_execute(
        device_num,
        MOCK_SPI_READ,
        tx_data,
        rx_data,
        size);
}

platform_result_t platform_spi_write(
    platform_spi_device_t device_num,
    const uint8_t *tx_data,
    uint8_t size)
{
    return mock_spi_execute(
        device_num,
        MOCK_SPI_WRITE,
        tx_data,
        NULL,
        size);
}

/* Internal functions */

static bool mock_spi_queue_response(
    platform_spi_device_t device,
    mock_spi_operation_t operation,
    const uint8_t *rx_data,
    uint8_t size,
    platform_result_t result)
{
    if (response_count >= MOCK_SPI_MAX_TRANSACTIONS ||
        size > MOCK_SPI_MAX_TRANSFER_SIZE ||
        size == 0u ||
        (unsigned int)device >= PLATFORM_SPI_DEVICE_COUNT)
    {
        mock_error = true;
        return false;
    }

    mock_spi_response_t *response =
        &responses[response_count];

    response->device = device;
    response->operation = operation;
    response->result = result;
    response->size = size;
    response->callback = NULL;

    if (rx_data != NULL)
    {
        memcpy(response->rx_data, rx_data, size);
    }
    else
    {
        memset(response->rx_data, 0, size);
    }

    ++response_count;

    return true;
}

static platform_result_t mock_spi_execute(
    platform_spi_device_t device,
    mock_spi_operation_t operation,
    const uint8_t *tx_data,
    uint8_t *rx_data,
    uint8_t size)
{
    /* Validate transaction */

    if (transaction_count >= MOCK_SPI_MAX_TRANSACTIONS ||
        size > MOCK_SPI_MAX_TRANSFER_SIZE ||
        size == 0u ||
        tx_data == NULL ||
        (unsigned int)device >= PLATFORM_SPI_DEVICE_COUNT ||
        (operation == MOCK_SPI_READ && rx_data == NULL))
    {
        mock_error = true;
        return PLATFORM_ERROR;
    }

    /* Record transaction */

    mock_spi_transaction_t *transaction =
        &transactions[transaction_count];

    transaction->device = device;
    transaction->operation = operation;
    transaction->size = size;

    memcpy(transaction->tx_data, tx_data, size);

    ++transaction_count;

    /* Check for unexpected transactions */

    if (response_index >= response_count)
    {
        mock_error = true;
        return PLATFORM_ERROR;
    }

    /* Retrieve expected response */

    const mock_spi_response_t *response =
        &responses[response_index];

    ++response_index;

    /* Verify transaction */

    if (response->device != device ||
        response->operation != operation ||
        response->size != size)
    {
        mock_error = true;
        return PLATFORM_ERROR;
    }

    /* Simulate an event during the transaction */

    if (response->callback != NULL)
    {
        response->callback();
    }

    /* Simulate communication failure */

    if (response->result != PLATFORM_SUCCESS)
    {
        return response->result;
    }

    /* Copy received data */

    if (operation == MOCK_SPI_READ)
    {
        memcpy(rx_data, response->rx_data, size);
    }

    return PLATFORM_SUCCESS;
}