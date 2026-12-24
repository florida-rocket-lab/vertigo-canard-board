#include <unity.h>
#include "test_parsing.h"
#include "bmp390_parsing.h"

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

static const bmp390_calib_raw_u raw_calibration = {
    .bytes = {0x4B, 0x6B, 0x03, 0x4C, 0xF9,
              0x15, 0x1E, 0x68, 0x17, 0x06,
              0x01, 0x21, 0x48, 0x0D, 0x5A,
              0x03, 0xFA, 0x53, 0x10, 0x08,
              0xF5}};

void test_calibration_temperature_coefficients(void)
{
    bmp390_calib_data_s cal = {0};

    bmp390_parse_calib_data(&raw_calibration, &cal);

    TEST_ASSERT_EQUAL_FLOAT(
        27467.0f * 0x1p8f,
        cal.par_t1);

    TEST_ASSERT_EQUAL_FLOAT(
        19459.0f * 0x1p-30f,
        cal.par_t2);

    TEST_ASSERT_EQUAL_FLOAT(
        -7.0f * 0x1p-48f,
        cal.par_t3);
}

void test_calibration_pressure_coefficients(void)
{
    bmp390_calib_data_s cal = {0};

    bmp390_parse_calib_data(&raw_calibration, &cal);

    TEST_ASSERT_EQUAL_FLOAT(
        -8683.0f * 0x1p-20f, cal.par_p1);

    TEST_ASSERT_EQUAL_FLOAT(
        -10392.0f * 0x1p-29f, cal.par_p2);

    TEST_ASSERT_EQUAL_FLOAT(
        6.0f * 0x1p-32f, cal.par_p3);

    TEST_ASSERT_EQUAL_FLOAT(
        1.0f * 0x1p-37f, cal.par_p4);

    TEST_ASSERT_EQUAL_FLOAT(
        18465.0f * 0x1p3f, cal.par_p5);

    TEST_ASSERT_EQUAL_FLOAT(
        23053.0f * 0x1p-6f, cal.par_p6);

    TEST_ASSERT_EQUAL_FLOAT(
        3.0f * 0x1p-8f, cal.par_p7);

    TEST_ASSERT_EQUAL_FLOAT(
        -6.0f * 0x1p-15f, cal.par_p8);

    TEST_ASSERT_EQUAL_FLOAT(
        4179.0f * 0x1p-48f, cal.par_p9);

    TEST_ASSERT_EQUAL_FLOAT(
        8.0f * 0x1p-48f, cal.par_p10);

    TEST_ASSERT_EQUAL_FLOAT(
        -11.0f * 0x1p-65f, cal.par_p11);
}

void test_calibration_configured(void)
{
    bmp390_calib_data_s cal = {0};

    bmp390_parse_calib_data(&raw_calibration, &cal);

    TEST_ASSERT_TRUE(cal.configured);
}