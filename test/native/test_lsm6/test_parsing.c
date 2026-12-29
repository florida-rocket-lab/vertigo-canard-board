#include "lsm6_test_helpers.h"
#include "test_parsing.h"
#include <string.h>

void test_parse_mixed_axes(void)
{
    const uint8_t rx[12] = {1,0, 0xFF,0xFF, 0,1, 0,0x80, 0xFF,0x7F, 0,0};
    lsm6_data_s d = {.timestamp_us = 123};
    lsm6_parse_data(rx, &d);
    check_sample(&d);
    TEST_ASSERT_EQUAL_UINT32(123, d.timestamp_us);
}
void test_parse_boundaries(void)
{
    const uint8_t rx[12] = {0,0x80, 0xFF,0x7F, 0,0, 1,0, 0xFF,0xFF, 0x34,0x12};
    lsm6_data_s d = {0};
    lsm6_parse_data(rx, &d);
    TEST_ASSERT_FLOAT_WITHIN(0.0001f, -286.72f, d.gyro_x);
    TEST_ASSERT_FLOAT_WITHIN(0.0001f, 286.71125f, d.gyro_y);
    TEST_ASSERT_FLOAT_WITHIN(0.00001f, 0.f, d.gyro_z);
    TEST_ASSERT_FLOAT_WITHIN(0.0000001f, 0.000061f, d.accel_x);
    TEST_ASSERT_FLOAT_WITHIN(0.0000001f, -0.000061f, d.accel_y);
    TEST_ASSERT_FLOAT_WITHIN(0.00001f, 0.28426f, d.accel_z);
}
void test_parse_zero(void)
{
    const uint8_t rx[12] = {0};
    lsm6_data_s d = {1,2,3,4,5,6,7};
    lsm6_parse_data(rx, &d);
    TEST_ASSERT_EQUAL_FLOAT(0, d.gyro_x); TEST_ASSERT_EQUAL_FLOAT(0, d.gyro_y);
    TEST_ASSERT_EQUAL_FLOAT(0, d.gyro_z); TEST_ASSERT_EQUAL_FLOAT(0, d.accel_x);
    TEST_ASSERT_EQUAL_FLOAT(0, d.accel_y); TEST_ASSERT_EQUAL_FLOAT(0, d.accel_z);
    TEST_ASSERT_EQUAL_UINT32(7, d.timestamp_us);
}
