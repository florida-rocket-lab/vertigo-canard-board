#include <unity.h>
#include "test_parsing.h"
#include "bmp390_parsing.h"
#include "bmp390_test_vectors.h"

void test_raw_data_byte_order(void)
{
    const uint8_t raw[6] = {
        0x12, 0x34, 0x56, // Pressure
        0x78, 0x9A, 0xBC  // Temperature
    };

    bmp390_raw_data_s output = {0};

    bmp390_parse_raw_data(raw, &output);

    TEST_ASSERT_EQUAL_UINT32(
        0x563412u,
        output.pressure);

    TEST_ASSERT_EQUAL_UINT32(
        0xBC9A78u,
        output.temp);
}

void test_raw_data_zero(void)
{
    const uint8_t raw[6] = {0};

    bmp390_raw_data_s output = {
        .pressure = UINT32_MAX,
        .temp = UINT32_MAX};

    bmp390_parse_raw_data(raw, &output);

    TEST_ASSERT_EQUAL_UINT32(0, output.pressure);
    TEST_ASSERT_EQUAL_UINT32(0, output.temp);
}

void test_raw_data_maximum(void)
{
    const uint8_t raw[6] = {
        0xFF, 0xFF, 0xFF,
        0xFF, 0xFF, 0xFF};

    bmp390_raw_data_s output = {0};

    bmp390_parse_raw_data(raw, &output);

    TEST_ASSERT_EQUAL_UINT32(
        0xFFFFFFu,
        output.pressure);

    TEST_ASSERT_EQUAL_UINT32(
        0xFFFFFFu,
        output.temp);
}

void test_raw_data_unsigned(void)
{
    const uint8_t raw[6] = {
        0x00, 0x00, 0x80,
        0xFF, 0xFF, 0x7F};

    bmp390_raw_data_s output = {0};

    bmp390_parse_raw_data(raw, &output);

    TEST_ASSERT_EQUAL_UINT32(
        0x800000u,
        output.pressure);

    TEST_ASSERT_EQUAL_UINT32(
        0x7FFFFFu,
        output.temp);
}

void test_calibration_temperature_coefficients(void)
{
    bmp390_calib_data_s test_calibration = {0};

    bmp390_parse_calib_data(&raw_calibration, &test_calibration);

    TEST_ASSERT_EQUAL_FLOAT(
        calibration.par_t1, test_calibration.par_t1);

    TEST_ASSERT_EQUAL_FLOAT(
        calibration.par_t2, test_calibration.par_t2);

    TEST_ASSERT_EQUAL_FLOAT(
        calibration.par_t3, test_calibration.par_t3);
}

void test_calibration_pressure_coefficients(void)
{
    bmp390_calib_data_s test_calibration = {0};

    bmp390_parse_calib_data(&raw_calibration, &test_calibration);

    TEST_ASSERT_EQUAL_FLOAT(
        calibration.par_p1, test_calibration.par_p1);

    TEST_ASSERT_EQUAL_FLOAT(
        calibration.par_p2, test_calibration.par_p2);

    TEST_ASSERT_EQUAL_FLOAT(
        calibration.par_p3, test_calibration.par_p3);

    TEST_ASSERT_EQUAL_FLOAT(
        calibration.par_p4, test_calibration.par_p4);

    TEST_ASSERT_EQUAL_FLOAT(
        calibration.par_p5, test_calibration.par_p5);

    TEST_ASSERT_EQUAL_FLOAT(
        calibration.par_p6, test_calibration.par_p6);

    TEST_ASSERT_EQUAL_FLOAT(
        calibration.par_p7, test_calibration.par_p7);

    TEST_ASSERT_EQUAL_FLOAT(
        calibration.par_p8, test_calibration.par_p8);

    TEST_ASSERT_EQUAL_FLOAT(
        calibration.par_p9, test_calibration.par_p9);

    TEST_ASSERT_EQUAL_FLOAT(
        calibration.par_p10, test_calibration.par_p10);

    TEST_ASSERT_EQUAL_FLOAT(
        calibration.par_p11, test_calibration.par_p11);
}

void test_calibration_configured(void)
{
    bmp390_calib_data_s cal = {0};

    bmp390_parse_calib_data(&raw_calibration, &cal);

    TEST_ASSERT_TRUE(cal.configured);
}