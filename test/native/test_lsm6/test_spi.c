#include "lsm6_test_helpers.h"
#include "test_spi.h"
#include <string.h>

void test_spi_read_sizes(void)
{
    for (uint8_t n = 1; n <= 12; ++n) {
        uint8_t rx[13] = {0xAA}, out[14];
        memset(out, 0xCC, sizeof out);
        for (uint8_t i = 1; i <= n; ++i) rx[i] = i;
        TEST_ASSERT_TRUE(mock_spi_queue_read(DEV, rx, n+1, PLATFORM_SUCCESS));
        TEST_ASSERT_EQUAL(LSM6_SUCCESS, lsm6_read(DEV, LSM6_REG_OUTX_L_G, out+1, n));
        TEST_ASSERT_EQUAL_HEX8_ARRAY(rx+1, out+1, n);
        TEST_ASSERT_EQUAL_HEX8(0xCC, out[0]);
        TEST_ASSERT_EQUAL_HEX8(0xCC, out[n+1]);
        check_read(n-1, 0x22, n);
    }
    assert_spi_complete(12);
}
void test_spi_invalid_read(void)
{
    uint8_t out[13];
    TEST_ASSERT_EQUAL(LSM6_ERROR, lsm6_read(DEV, LSM6_REG_WHO_AM_I, NULL, 1));
    TEST_ASSERT_EQUAL(LSM6_ERROR, lsm6_read(DEV, LSM6_REG_WHO_AM_I, out, 0));
    TEST_ASSERT_EQUAL(LSM6_ERROR, lsm6_read(DEV, LSM6_REG_WHO_AM_I, out, 13));
    assert_spi_complete(0);
}
void test_spi_write_register(void)
{
    queue_write(PLATFORM_SUCCESS);
    TEST_ASSERT_EQUAL(LSM6_SUCCESS, lsm6_write(DEV, LSM6_REG_CTRL3_C, 0x44));
    check_write(0, 0x12, 0x44);
    assert_spi_complete(1);
}
void test_spi_errors_and_recovery(void)
{
    for (int e = PLATFORM_ERROR; e <= PLATFORM_NOT_INITIALIZED; ++e) {
        uint8_t out = 0xCC;
        mock_spi_reset();
        queue_read(0x6C, (platform_result_t)e);
        queue_write((platform_result_t)e);
        queue_read(0x6C, PLATFORM_SUCCESS);
        TEST_ASSERT_EQUAL(LSM6_SPI_FAIL, lsm6_read(DEV, LSM6_REG_WHO_AM_I, &out, 1));
        TEST_ASSERT_EQUAL_HEX8(0xCC, out);
        TEST_ASSERT_EQUAL(LSM6_SPI_FAIL, lsm6_write(DEV, LSM6_REG_CTRL3_C, 1));
        TEST_ASSERT_EQUAL(LSM6_SUCCESS, lsm6_read(DEV, LSM6_REG_WHO_AM_I, &out, 1));
        TEST_ASSERT_EQUAL_HEX8(0x6C, out);
        check_read(0, 0x0F, 1); check_write(1, 0x12, 1); check_read(2, 0x0F, 1);
        assert_spi_complete(3);
    }
}
