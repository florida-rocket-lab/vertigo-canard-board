#include "lsm6_hw_fixture.h"
#include "test_lsm6_performance.h"

#include "test_profiler.h"
#include <stdio.h>
#ifndef LSM6_ACTIVE_LIMIT_US
#define LSM6_ACTIVE_LIMIT_US 0u
#endif
#ifndef LSM6_IDLE_LIMIT_US
#define LSM6_IDLE_LIMIT_US 0u
#endif
void test_lsm6_performance_read(void)
{
    lsm6_hw_init();
    test_profiler_t active, idle;
    test_profiler_init(&active, LSM6_ACTIVE_LIMIT_US);
    test_profiler_init(&idle, LSM6_IDLE_LIMIT_US);
    uint32_t start = HAL_GetTick();
    lsm6_data_s d;
    uint32_t errors = 0;
    while ((uint32_t)(HAL_GetTick() - start) < 5000u) {
        test_profiler_start(&active);
        lsm6_result_t result = lsm6_get_data(&lsm6_hw_device, &d);
        if (result == LSM6_SUCCESS) test_profiler_stop(&active);
        else if (result == LSM6_DATA_NOT_READY) {
            idle.start_cycles = active.start_cycles;
            test_profiler_stop(&idle);
        } else ++errors;
    }
    printf("\nActive:\n"); test_profiler_print(&active);
    printf("\nIdle:\n"); test_profiler_print(&idle);
    TEST_ASSERT_EQUAL_UINT32(0, errors);
    TEST_ASSERT_UINT32_WITHIN(417u, 4165u, active.sample_count);
    TEST_ASSERT_TRUE(idle.sample_count > 0);
    TEST_ASSERT_EQUAL_UINT32(0, active.threshold_violations);
    TEST_ASSERT_EQUAL_UINT32(0, idle.threshold_violations);
}
void test_lsm6_performance_spi_read(void)
{
    lsm6_hw_init();
    const uint8_t sizes[] = {1, 6, 12};
    for (unsigned j = 0; j < sizeof sizes; ++j) {
        test_profiler_t profiler;
        test_profiler_init(&profiler, 0);
        uint8_t data[12];
        uint32_t errors = 0;
        for (unsigned i = 0; i < 10000; ++i) {
            test_profiler_start(&profiler);
            lsm6_result_t result = lsm6_read(HW_SPI, LSM6_REG_OUTX_L_G, data, sizes[j]);
            test_profiler_stop(&profiler);
            if (result != LSM6_SUCCESS) ++errors;
        }
        printf("\nSPI %u bytes:\n", (unsigned)sizes[j]);
        test_profiler_print(&profiler);
        TEST_ASSERT_EQUAL_UINT32(0, errors);
    }
}
