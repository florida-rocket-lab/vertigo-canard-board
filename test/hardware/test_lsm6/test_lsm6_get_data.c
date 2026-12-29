#include "lsm6_hw_fixture.h"
#include "test_lsm6_get_data.h"

#include <math.h>
void test_lsm6_get_data_stationary(void)
{
    lsm6_hw_init();
    HAL_Delay(500);
    float accel = 0, gyro = 0;
    for (unsigned i = 0; i < 256; ++i) {
        lsm6_data_s d;
        lsm6_hw_wait(&d);
        accel += sqrtf(d.accel_x*d.accel_x + d.accel_y*d.accel_y + d.accel_z*d.accel_z);
        gyro += sqrtf(d.gyro_x*d.gyro_x + d.gyro_y*d.gyro_y + d.gyro_z*d.gyro_z);
    }
    TEST_ASSERT_FLOAT_WITHIN(0.15f, 1.0f, accel / 256.0f);
    TEST_ASSERT_TRUE(gyro / 256.0f < 10.0f);
}
void test_lsm6_get_data_consecutive(void)
{
    lsm6_hw_init();
    lsm6_data_s d;
    lsm6_hw_wait(&d);
    uint32_t previous = d.timestamp_us;
    for (unsigned i = 0; i < 1000; ++i) {
        lsm6_hw_wait(&d);
        uint32_t dt = d.timestamp_us - previous;
        TEST_ASSERT_TRUE(dt > 0 && dt < 100000u);
        previous = d.timestamp_us;
    }
}
