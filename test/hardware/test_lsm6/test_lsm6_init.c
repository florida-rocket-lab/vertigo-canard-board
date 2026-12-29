#include "lsm6_hw_fixture.h"
#include "test_lsm6_init.h"

void test_lsm6_init_config(void)
{
    lsm6_hw_init();
    TEST_ASSERT_TRUE(lsm6_hw_device.initialized);
    const uint8_t regs[] = {0x12, 0x13, 0x0b, 0x0d, 0x10, 0x11};
    const uint8_t expected[] = {0x44, 0x04, 0x80, 0x01, 0x70, 0x70};
    for (unsigned i = 0; i < sizeof regs; ++i) {
        uint8_t value;
        TEST_ASSERT_EQUAL(LSM6_SUCCESS, lsm6_read(HW_SPI, (lsm6_reg_t)regs[i], &value, 1));
        TEST_ASSERT_EQUAL_HEX8(expected[i], value);
    }
}
void test_lsm6_init_reset(void)
{
    lsm6_hw_init();
    TEST_ASSERT_EQUAL(LSM6_SUCCESS, lsm6_reset(&lsm6_hw_device));
    TEST_ASSERT_FALSE(lsm6_hw_device.initialized);
    uint8_t regs[3];
    TEST_ASSERT_EQUAL(LSM6_SUCCESS, lsm6_read(HW_SPI, LSM6_REG_CTRL1_XL, regs, 3));
    TEST_ASSERT_EQUAL_HEX8(0, regs[0] & 0xf0);
    TEST_ASSERT_EQUAL_HEX8(0, regs[1] & 0xf0);
    TEST_ASSERT_EQUAL_HEX8(0, regs[2] & 1);
}
void test_lsm6_init_repeated(void)
{
    for (unsigned i = 0; i < 20; ++i) {
        lsm6_data_s data;
        lsm6_hw_init();
        lsm6_hw_wait(&data);
    }
}
