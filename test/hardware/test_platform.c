#include <unity.h>
#include "stm32h7xx_hal.h"
#include "platform_time.h"
#include "platform_irq.h"
#include "test_platform.h"

void test_platform_timer_rate(void)
{
    uint32_t ms = HAL_GetTick();
    uint32_t us = platform_get_time_us();
    while ((HAL_GetTick() - ms) < 200u) {}
    uint32_t elapsed = platform_get_time_us() - us;
    TEST_ASSERT_UINT32_WITHIN(3000u, 200000u, elapsed);
}

void test_platform_irq_restore(void)
{
    uint32_t original = __get_PRIMASK();
    uint32_t outer = platform_enter_critical();
    uint32_t masked = __get_PRIMASK();
    uint32_t inner = platform_enter_critical();
    platform_exit_critical(inner);
    uint32_t nested = __get_PRIMASK();
    platform_exit_critical(outer);
    uint32_t restored = __get_PRIMASK();
    __set_PRIMASK(original);
    /* Never assert while interrupts are deliberately disabled. */
    TEST_ASSERT_EQUAL_UINT32(original, outer);
    TEST_ASSERT_EQUAL_UINT32(1u, masked);
    TEST_ASSERT_EQUAL_UINT32(1u, inner);
    TEST_ASSERT_EQUAL_UINT32(1u, nested);
    TEST_ASSERT_EQUAL_UINT32(original, restored);
}
