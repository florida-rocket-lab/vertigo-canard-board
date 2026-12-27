#include <unity.h>
#include "test_bmp390_init.h"
#include "bmp390.h"
#include "bmp390_spi.h"
#include "stm32h7xx_hal.h"

/* Test the init and reset functions */
void test_bmp390_init_success(void)
{
    TEST_ASSERT_EQUAL(BMP390_SUCCESS, bmp390_init());
}

/* Test 10 repeated initializations, must also read data successfully 10 times per cycle. */
void test_bmp390_init_repeated(void)
{
    for (uint32_t i = 0; i < 10u; i++)
    {
        TEST_ASSERT_EQUAL(BMP390_SUCCESS, bmp390_init());

        bmp390_data data;
        uint32_t successful_reads = 0u;
        uint32_t start = HAL_GetTick();

        while (successful_reads < 10u)
        {
            bmp390_result_t result = bmp390_get_data(&data);

            if (result == BMP390_SUCCESS)
            {
                successful_reads++;
            }
            else
            {
                TEST_ASSERT_EQUAL(BMP390_DATA_NOT_READY, result);
            }

            TEST_ASSERT_TRUE_MESSAGE(
                (HAL_GetTick() - start) < 1000u,
                "Measurement acquisition timed out");
        }
    }
}

void test_bmp390_init_configuration(void)
{
    TEST_ASSERT_EQUAL(BMP390_SUCCESS, bmp390_init());
    const struct { bmp390_reg_t reg; uint8_t mask, expected; } checks[] = {
        {BMP390_REG_OSR, 0x3f, 0},
        {BMP390_REG_ODR, 0x1f, BMP390_ODR_200Hz},
        {BMP390_REG_CONFIG, 0x0e, BMP390_CONFIG_IIR_FILTER_OFF},
        {BMP390_REG_INT_CTRL, 0x5f, BMP390_INT_CTRL_LEVEL | BMP390_INT_CTRL_DRDY_EN},
        {BMP390_REG_PWR_CTRL, 0x33, BMP390_PWR_CTRL_PRESS_EN | BMP390_PWR_CTRL_TEMP_EN | BMP390_PWR_CTRL_NORMAL_MODE},
        {BMP390_REG_ERR, 0x07, 0}
    };
    for (unsigned i = 0; i < sizeof(checks)/sizeof(checks[0]); ++i) {
        uint8_t value = 0;
        TEST_ASSERT_EQUAL(BMP390_SUCCESS, bmp390_read(checks[i].reg, &value, 1));
        TEST_ASSERT_EQUAL_HEX8(checks[i].expected, value & checks[i].mask);
    }
}
