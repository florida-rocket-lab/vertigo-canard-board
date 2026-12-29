#include "lsm6_hw_fixture.h"
#include "test_lsm6_spi.h"

void test_lsm6_spi_chip_id(void)
{
    uint8_t id;
    TEST_ASSERT_EQUAL(LSM6_SUCCESS, lsm6_read(HW_SPI, LSM6_REG_WHO_AM_I, &id, 1));
    TEST_ASSERT_EQUAL_HEX8(0x6c, id);
}
void test_lsm6_spi_burst(void)
{
    lsm6_hw_init();
    uint8_t data[5];
    const uint8_t expected[] = {0x6c, 0x70, 0x70, 0x44, 0x04};
    TEST_ASSERT_EQUAL(LSM6_SUCCESS, lsm6_read(HW_SPI, LSM6_REG_WHO_AM_I, data, sizeof data));
    TEST_ASSERT_EQUAL_HEX8_ARRAY(expected, data, sizeof data);
}
void test_lsm6_spi_write(void)
{
    TEST_ASSERT_EQUAL(LSM6_SUCCESS, lsm6_reset(&lsm6_hw_device));
    uint8_t value;
    TEST_ASSERT_EQUAL(LSM6_SUCCESS, lsm6_write(HW_SPI, LSM6_REG_CTRL3_C, 0x44));
    TEST_ASSERT_EQUAL(LSM6_SUCCESS, lsm6_read(HW_SPI, LSM6_REG_CTRL3_C, &value, 1));
    TEST_ASSERT_EQUAL_HEX8(0x44, value);
}
void test_lsm6_spi_repeated(void)
{
    lsm6_hw_init();
    uint32_t errors = 0;
    for (uint32_t i = 0; i < 100000u; ++i) {
        uint8_t data[5];
        if (lsm6_read(HW_SPI, LSM6_REG_WHO_AM_I, data, sizeof data) != LSM6_SUCCESS ||
            data[0] != 0x6c || data[1] != 0x70 || data[2] != 0x70 || data[3] != 0x44 || data[4] != 0x04) ++errors;
    }
    TEST_ASSERT_EQUAL_UINT32(0, errors);
}
