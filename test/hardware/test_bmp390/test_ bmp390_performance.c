#include <unity.h>
#include "test_bmp390_performance.h"
#include "test_profiler.h"
#include "stm32h7xx_hal.h"

#include "bmp390.h"
#include "bmp390_spi.h"

#define TEST_TIME_MS 5000u

#define EXPECTED_ODR_HZ 200u

#define EXPECTED_SAMPLE_COUNT \
    ((TEST_TIME_MS * EXPECTED_ODR_HZ) / 1000u)

static void test_spi_read(uint8_t num_reads);

void test_bmp390_performance_read(void)
{
    TEST_ASSERT_EQUAL(BMP390_SUCCESS, bmp390_init());

    test_profiler_t active_profiler;
    test_profiler_t idle_profiler;

    test_profiler_init(&active_profiler, 40u);
    test_profiler_init(&idle_profiler, 5u);

    bmp390_data data;
    uint32_t error_count = 0u;

    uint32_t start_ms = HAL_GetTick();

    while ((HAL_GetTick() - start_ms) < TEST_TIME_MS)
    {
        uint32_t start = DWT->CYCCNT;

        bmp390_result_t result = bmp390_get_data(&data);

        uint32_t elapsed = DWT->CYCCNT - start;

        switch (result)
        {
        case BMP390_SUCCESS:
            test_profiler_record(&active_profiler, elapsed);
            break;

        case BMP390_DATA_NOT_READY:
            test_profiler_record(&idle_profiler, elapsed);
            break;

        default:
            ++error_count;
            break;
        }
    }

    printf("\nActive performance:\n");
    test_profiler_print(&active_profiler);

    printf("\nIdle performance:\n");
    test_profiler_print(&idle_profiler);

    TEST_ASSERT_EQUAL_UINT32(0u, error_count);

    TEST_ASSERT_GREATER_THAN_UINT32(
        0u, active_profiler.sample_count);

    TEST_ASSERT_GREATER_THAN_UINT32(
        0u, idle_profiler.sample_count);

    TEST_ASSERT_EQUAL_UINT32(
        0u, active_profiler.threshold_violations);

    TEST_ASSERT_EQUAL_UINT32(
        0u, idle_profiler.threshold_violations);

    TEST_ASSERT_UINT32_WITHIN(
        EXPECTED_SAMPLE_COUNT / 10u,
        EXPECTED_SAMPLE_COUNT,
        active_profiler.sample_count);
}

void test_bmp390_performance_spi_read(void)
{
    printf("1 byte read:\n");
    test_spi_read(1);

    printf("6 byte read:\n");
    test_spi_read(6);

    printf("11 byte read:\n");
    test_spi_read(11);

    printf("21 byte read:\n");
    test_spi_read(21);
}

static void test_spi_read(uint8_t num_reads)
{
    test_profiler_t profiler;
    test_profiler_init(&profiler, 0u);

    uint8_t rx_data[num_reads];
    uint32_t errors = 0u;

    for (uint32_t i = 0; i < 10000u; ++i)
    {
        test_profiler_start(&profiler);

        bmp390_result_t result =
            bmp390_read(BMP390_REG_DATA_0, rx_data, sizeof(rx_data));

        test_profiler_stop(&profiler);

        if (result != BMP390_SUCCESS)
        {
            ++errors;
        }
    }

    test_profiler_print(&profiler);

    TEST_ASSERT_EQUAL_UINT32(0u, errors);
}