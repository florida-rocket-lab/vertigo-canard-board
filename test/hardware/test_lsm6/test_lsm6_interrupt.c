#include "lsm6_hw_fixture.h"
#include "test_lsm6_interrupt.h"

void test_lsm6_interrupt_rate(void)
{
    lsm6_hw_init();
    lsm6_data_s d;
    lsm6_hw_wait(&d);
    uint32_t first = d.timestamp_us, previous = first, gaps = 0;
    for (unsigned i = 0; i < 2000; ++i) {
        lsm6_hw_wait(&d);
        uint32_t dt = d.timestamp_us - previous;
        if (dt < 900u || dt > 1500u) ++gaps;
        previous = d.timestamp_us;
    }
    TEST_ASSERT_UINT32_WITHIN(240000u, 2400960u, previous - first);
    TEST_ASSERT_TRUE(gaps <= 20u);
}
void test_lsm6_interrupt_delayed(void)
{
    lsm6_hw_init();
    lsm6_data_s d;
    lsm6_hw_wait(&d);
    uint32_t first = d.timestamp_us;
    HAL_Delay(20);
    lsm6_hw_wait(&d);
    TEST_ASSERT_UINT32_WITHIN(5000u, 20000u, d.timestamp_us - first);
    lsm6_hw_wait(&d);
    TEST_ASSERT_TRUE((uint32_t)(platform_get_time_us() - d.timestamp_us) < 5000u);
}
