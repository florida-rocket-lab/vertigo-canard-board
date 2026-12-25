#include <unity.h>
#include "test_spi.h"
#include "bmp390_spi.h"

void test_spi_read_chip_id(void)
{
    uint8_t chip_id = 0;

    TEST_ASSERT_EQUAL(
        BMP390_SUCCESS,
        bmp390_read(BMP390_REG_CHIP_ID, &chip_id, 1));

    TEST_ASSERT_EQUAL_HEX8(0x60, chip_id);
}