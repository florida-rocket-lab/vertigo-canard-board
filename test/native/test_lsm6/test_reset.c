#include "lsm6_test_helpers.h"
#include "test_reset.h"
#include <string.h>

void test_reset_polls_until_ready(void)
{
    lsm6_device_s d = {.spi_device=DEV, .initialized=true};
    queue_read(0x6C, PLATFORM_SUCCESS); queue_write(PLATFORM_SUCCESS);
    queue_read(0x45, PLATFORM_SUCCESS); queue_read(1, PLATFORM_SUCCESS); queue_read(0x44, PLATFORM_SUCCESS);
    TEST_ASSERT_EQUAL(LSM6_SUCCESS, lsm6_reset(&d));
    TEST_ASSERT_FALSE(d.initialized);
    TEST_ASSERT_EQUAL_UINT32(3, mock_time_get_delay_ms_count());
    TEST_ASSERT_EQUAL_UINT32(15000, mock_time_get_total_delay_us());
    check_reset(); check_read(3, 0x12, 1); check_read(4, 0x12, 1);
    assert_spi_complete(5);
}
static void advance_to_boundary(void) { mock_time_advance_ms(995); }
static void timeout_case(uint64_t start)
{
    lsm6_device_s d = {.spi_device=DEV, .initialized=true};
    mock_time_set_us(start);
    queue_read(0x6C, PLATFORM_SUCCESS); queue_write(PLATFORM_SUCCESS);
    queue_read(1, PLATFORM_SUCCESS); queue_read(1, PLATFORM_SUCCESS);
    TEST_ASSERT_TRUE(mock_spi_set_callback(2, advance_to_boundary));
    TEST_ASSERT_EQUAL(LSM6_ERROR, lsm6_reset(&d));
    TEST_ASSERT_FALSE(d.initialized);
    TEST_ASSERT_EQUAL_UINT32(2, mock_time_get_delay_ms_count());
    TEST_ASSERT_EQUAL_UINT32(1005000, mock_time_get_total_us()-start);
    check_reset(); check_read(3, 0x12, 1); assert_spi_complete(4);
}
void test_reset_timeout(void) { timeout_case(0); }
void test_reset_timer_rollover(void) { timeout_case(((uint64_t)UINT32_MAX-10)*1000); }
void test_reset_null(void)
{
    TEST_ASSERT_EQUAL(LSM6_ERROR, lsm6_reset(NULL)); assert_spi_complete(0);
}
