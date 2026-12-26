#include <unity.h>
#include "test_bmp390_init.h"
#include "bmp390.h"
#include "stm32h7xx_hal.h"

/* Test the init and reset functions */
void test_bmp390_init_success(void)
{
    TEST_ASSERT_EQUAL(BMP390_SUCCESS, bmp390_init());
}

/* Test 10 repeated initializations, must also read data successfully 10 times per cycle. */
void test_bmp390_init_repeated(void)
{
    TEST_ASSERT_EQUAL(BMP390_SUCCESS, bmp390_reset());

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