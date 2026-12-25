#ifndef BMP390_TEST_VECTORS_H
#define BMP390_TEST_VECTORS_H

#include "bmp390_compensation.h"

typedef struct
{
    bmp390_raw_data_s raw;
    bmp390_data expected;
} bmp390_test_vector_s;

// Comes from https://source.dot.net/#Bmp3xx.Tests/Bmp3xxCalibrationDataTests.cs,5c0f2f4d87e9124d
static const bmp390_calib_raw_u raw_calibration = {
    .bytes = {0x4B, 0x6B, 0x03, 0x4C, 0xF9,
              0x15, 0x1E, 0x68, 0x17, 0x06,
              0x01, 0x21, 0x48, 0x0D, 0x5A,
              0x03, 0xFA, 0x53, 0x10, 0x08,
              0xF5}};

static const bmp390_calib_data_s calibration = {
    .par_t1 = 7031552.0f,
    .par_t2 = 1.81226059794e-05f,
    .par_t3 = -2.48689957516e-14f,
    .par_p1 = -0.00828075408936f,
    .par_p2 = -1.93566083908e-05f,
    .par_p3 = 1.39698386192e-09f,
    .par_p4 = 7.27595761418e-12f,
    .par_p5 = 147720.0f,
    .par_p6 = 360.203125f,
    .par_p7 = 0.01171875f,
    .par_p8 = -0.00018310546875f,
    .par_p9 = 1.48467904637e-11f,
    .par_p10 = 2.84217094304e-14f,
    .par_p11 = -2.98155597434e-19f,
    .configured = 1};

static const bmp390_test_vector_s test_vectors[] = {
    {.raw = {.temp = 8201728, .pressure = 6258176},
     .expected = {
         .temp_c = 21.172585163f,
         .pressure_pa = 101499.057700099f}},
    {.raw = {.temp = 8201472, .pressure = 6257920}, .expected = {.temp_c = 21.167960675f, .pressure_pa = 101500.127897664f}},
    {.raw = {.temp = 8201984, .pressure = 6257664}, .expected = {.temp_c = 21.177209649f, .pressure_pa = 101504.539749819f}},
    {.raw = {.temp = 8201984, .pressure = 6258176}, .expected = {.temp_c = 21.177209649f, .pressure_pa = 101500.171557017f}},
    {.raw = {.temp = 8201728, .pressure = 6257408}, .expected = {.temp_c = 21.172585163f, .pressure_pa = 101505.609924687f}}};

#define TEST_VECTOR_COUNT \
    (sizeof(test_vectors) / sizeof(test_vectors[0]))

#endif /* BMP390_TEST_VECTORS_H */
