#ifndef TEST_BMP390_SPI_H
#define TEST_BMP390_SPI_H

void test_bmp390_spi_read_chip_id(void);
void test_bmp390_spi_read_multiple_bytes(void);
void test_bmp390_spi_write_register(void);
void test_bmp390_spi_invalid_read_size(void);
void test_bmp390_spi_repeated_reads(void);

#endif /* TEST_BMP390_SPI_H */