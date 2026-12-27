#ifndef MOCK_PLATFORM_SPI_H
#define MOCK_PLATFORM_SPI_H

#include <stdint.h>
#include <stdbool.h>
#include "platform_spi.h"

#define MOCK_SPI_MAX_TRANSACTIONS 64u
#define MOCK_SPI_MAX_TRANSFER_SIZE 64u

typedef enum
{
    MOCK_SPI_READ,
    MOCK_SPI_WRITE

} mock_spi_operation_t;

typedef void (*mock_spi_callback_t)(void);

typedef struct
{
    platform_spi_device_t device;
    mock_spi_operation_t operation;

    uint8_t tx_data[MOCK_SPI_MAX_TRANSFER_SIZE];
    uint8_t size;

} mock_spi_transaction_t;

/* Reset mock state */

void mock_spi_reset(void);

/* Queue expected transactions */

bool mock_spi_queue_read(
    platform_spi_device_t device,
    const uint8_t *rx_data,
    uint8_t size,
    platform_result_t result);

bool mock_spi_queue_write(
    platform_spi_device_t device,
    uint8_t size,
    platform_result_t result);

/* Configure transaction callbacks */

bool mock_spi_set_callback(
    uint32_t index,
    mock_spi_callback_t callback);

/* Inspect mock state */

uint32_t mock_spi_get_call_count(void);

uint32_t mock_spi_get_pending_count(void);

bool mock_spi_has_error(void);

const mock_spi_transaction_t *mock_spi_get_transaction(
    uint32_t index);

#endif /* MOCK_PLATFORM_SPI_H */