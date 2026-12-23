#include <unity.h>
#include "bmp390_compensation.h"
// #include "bmp390_test_vectors.h"

static bmp390_calib_data_s calibration = {
    .par_t1 = 7074304,
    .par_t2 = 1.7574057e-05,
    .par_t3 = -2.48689958e-14,
    .par_p1 = -0.00882911682,
    .par_p2 = -2.05338001e-05,
    .par_p3 = 1.39698386e-09,
    .par_p4 = 7.27595761e-12,
    .par_p5 = 154728,
    .par_p6 = 377.90625,
    .par_p7 = 0.01171875,
    .par_p8 = -0.000183105469,
    .par_p9 = 1.40545353e-11,
    .par_p10 = 2.48689958e-14,
    .par_p11 = -2.98155597e-19,
    .configured = 1};

static bmp390_raw_data_s sample_raw_data = {};

static bmp390_data sample_output_data = {};

void setUp(void)
{
}

void tearDown(void)
{
}

void test_temperature_compensation(void)
{
    bmp390_data data;
    bmp390_compensate(&sample_raw_data, &calibration, &data);

    TEST_ASSERT_FLOAT_WITHIN(
        0.01f,
        sample_output_data.temp_c,
        data.temp_c);
}

void test_pressure_compensation(void)
{
    bmp390_data data;
    bmp390_compensate(&sample_raw_data, &calibration, &data);

    TEST_ASSERT_FLOAT_WITHIN(
        0.01f,
        sample_output_data.pressure_pa,
        data.pressure_pa);
}

int main(void)
{
    UNITY_BEGIN();

    RUN_TEST(test_temperature_compensation);
    RUN_TEST(test_pressure_compensation);

    return UNITY_END();
}