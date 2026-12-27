#include "assert_irq.h"
#include "mock_platform_irq.h"
#include <unity.h>

void assert_irq_complete(bool enabled)
{
    TEST_ASSERT_FALSE(mock_irq_has_error());
    TEST_ASSERT_EQUAL_UINT32(0, mock_irq_get_critical_depth());
    TEST_ASSERT_EQUAL_UINT32(mock_irq_get_enter_count(), mock_irq_get_exit_count());
    TEST_ASSERT_EQUAL(enabled, mock_irq_is_enabled());
}
