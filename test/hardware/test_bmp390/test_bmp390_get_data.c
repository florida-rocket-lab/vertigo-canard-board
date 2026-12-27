#include <unity.h>
#include <math.h>

#include "stm32h7xx_hal.h"
#include "test_bmp390_get_data.h"
#include "bmp390.h"

static void test_wait_for_measurement(bmp390_data *data);
static void test_with_delay(uint32_t delay_ms);

void test_bmp390_get_data_not_initialized()
{
    TEST_ASSERT_EQUAL(BMP390_SUCCESS, bmp390_reset());

    bmp390_data data;
    TEST_ASSERT_EQUAL(BMP390_NOT_INITIALIZED, bmp390_get_data(&data));
}

void test_bmp390_get_data_invalid_input()
{
    TEST_ASSERT_EQUAL(BMP390_SUCCESS, bmp390_init());

    TEST_ASSERT_EQUAL(BMP390_ERROR, bmp390_get_data(NULL));
}

void test_bmp390_get_data_success(void)
{
    TEST_ASSERT_EQUAL(BMP390_SUCCESS, bmp390_init());

    bmp390_data data;

    test_wait_for_measurement(&data);

    TEST_ASSERT_TRUE(isfinite(data.pressure_pa));
    TEST_ASSERT_TRUE(isfinite(data.temp_c));

    TEST_ASSERT_TRUE(data.pressure_pa > 80000.0f);
    TEST_ASSERT_TRUE(data.pressure_pa < 110000.0f);

    TEST_ASSERT_TRUE(data.temp_c > 0.0f);
    TEST_ASSERT_TRUE(data.temp_c < 60.0f);
}

void test_bmp390_get_data_consecutive(void)
{
    TEST_ASSERT_EQUAL(BMP390_SUCCESS, bmp390_init());

    bmp390_data data;

    for (uint32_t i = 0; i < 1000u; ++i)
    {
        test_wait_for_measurement(&data);

        TEST_ASSERT_TRUE(isfinite(data.pressure_pa));
        TEST_ASSERT_TRUE(isfinite(data.temp_c));

        TEST_ASSERT_TRUE(data.pressure_pa > 80000.0f);
        TEST_ASSERT_TRUE(data.pressure_pa < 110000.0f);
    }
}

void test_bmp390_get_data_not_ready(void)
{
    TEST_ASSERT_EQUAL(BMP390_SUCCESS, bmp390_init());

    bmp390_data data;

    test_wait_for_measurement(&data);

    bmp390_data previous = data;

    TEST_ASSERT_EQUAL(
        BMP390_DATA_NOT_READY,
        bmp390_get_data(&data));

    TEST_ASSERT_EQUAL_FLOAT(
        previous.pressure_pa, data.pressure_pa);

    TEST_ASSERT_EQUAL_FLOAT(
        previous.temp_c, data.temp_c);

    TEST_ASSERT_EQUAL_UINT32(
        previous.timestamp, data.timestamp);
}

void test_bmp390_get_data_timestamp_period(void)
{
    TEST_ASSERT_EQUAL(BMP390_SUCCESS, bmp390_init());

    bmp390_data data;

    test_wait_for_measurement(&data);

    uint32_t previous_timestamp = data.timestamp;

    for (uint32_t i = 0; i < 1000u; ++i)
    {
        test_wait_for_measurement(&data);

        uint32_t period = data.timestamp - previous_timestamp;
        // printf("Timestamp period: %lu ms\n", period);
        TEST_ASSERT_UINT32_WITHIN(100u, 5000u, period);

        previous_timestamp = data.timestamp;
    }
}

void test_bmp390_get_data_delayed(void)
{
    TEST_ASSERT_EQUAL(BMP390_SUCCESS, bmp390_init());

    test_with_delay(10u);
    test_with_delay(50u);
    test_with_delay(100u);
}

void test_bmp390_get_data_reset_after_acquisition(void)
{
    TEST_ASSERT_EQUAL(BMP390_SUCCESS, bmp390_init());

    bmp390_data data;

    test_wait_for_measurement(&data);

    TEST_ASSERT_EQUAL(BMP390_SUCCESS, bmp390_reset());

    TEST_ASSERT_EQUAL(
        BMP390_NOT_INITIALIZED,
        bmp390_get_data(&data));

    TEST_ASSERT_EQUAL(BMP390_SUCCESS, bmp390_init());

    test_wait_for_measurement(&data);

    TEST_ASSERT_TRUE(isfinite(data.pressure_pa));
    TEST_ASSERT_TRUE(isfinite(data.temp_c));
}

static void test_wait_for_measurement(bmp390_data *data)
{
    uint32_t start = HAL_GetTick();

    while (1)
    {
        bmp390_result_t result = bmp390_get_data(data);

        if (result == BMP390_SUCCESS)
        {
            return;
        }

        TEST_ASSERT_EQUAL(BMP390_DATA_NOT_READY, result);

        TEST_ASSERT_TRUE_MESSAGE(
            (HAL_GetTick() - start) < 1000u,
            "Measurement acquisition timed out");
    }
}

static void test_with_delay(uint32_t delay_ms)
{
    bmp390_data data;

    for (uint32_t i = 0; i < 10u; ++i)
    {
        test_wait_for_measurement(&data);

        uint32_t previous_timestamp = data.timestamp;

        HAL_Delay(delay_ms);

        test_wait_for_measurement(&data);

        TEST_ASSERT_TRUE(isfinite(data.pressure_pa));
        TEST_ASSERT_TRUE(isfinite(data.temp_c));

        TEST_ASSERT_UINT32_WITHIN(5000u, delay_ms * 1000u, data.timestamp - previous_timestamp);
    }
}