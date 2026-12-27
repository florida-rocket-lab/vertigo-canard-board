#ifndef TEST_SPI_H
#define TEST_SPI_H

void test_spi_read_single_byte(void);
void test_spi_read_multiple_bytes(void);
void test_spi_read_maximum_size(void);
void test_spi_read_zero_size(void);
void test_spi_read_invalid_size(void);
void test_spi_read_null_pointer(void);
void test_spi_write_register(void);
void test_spi_write_null_pointer(void);
void test_spi_read_failure(void);
void test_spi_write_failure(void);
void test_spi_read_timeout(void);
void test_spi_write_timeout(void);
void test_spi_recovery_after_failure(void);

#endif /* TEST_SPI_H */
