#ifndef ASSERT_SPI_H
#define ASSERT_SPI_H

#include "mock_platform_spi.h"

void assert_spi_transaction(uint32_t index, platform_spi_device_t device,
                            mock_spi_operation_t operation,
                            const uint8_t *expected_tx, uint8_t size);
void assert_spi_complete(uint32_t count);

#endif /* ASSERT_SPI_H */
