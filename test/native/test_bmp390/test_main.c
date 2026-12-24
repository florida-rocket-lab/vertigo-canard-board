#include <unity.h>
#include "test_compensation.h"
#include "test_parsing.h"

void setUp(void)
{
}

void tearDown(void)
{
}

int main(void)
{
    UNITY_BEGIN();

    RUN_TEST(test_temperature_compensation);
    RUN_TEST(test_pressure_compensation);

    RUN_TEST(test_raw_data_byte_order);
    RUN_TEST(test_raw_data_zero);
    RUN_TEST(test_raw_data_maximum);
    RUN_TEST(test_raw_data_unsigned);

    RUN_TEST(test_calibration_temperature_coefficients);
    RUN_TEST(test_calibration_pressure_coefficients);
    RUN_TEST(test_calibration_configured);

    return UNITY_END();
}