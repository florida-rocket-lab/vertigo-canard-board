#include <unity.h>
#include "test_compensation.h"
#include <stdio.h>
#include "bmp390_test_vectors.h"

#define TEMP_TOLERANCE_C 0.0001f
#define PRESS_TOLERANCE_PA 0.1f

void test_temperature_compensation(void)
{
    for (size_t i = 0; i < TEST_VECTOR_COUNT; ++i)
    {
        bmp390_data data = {0};
        char message[64];

        bmp390_compensate(
            &test_vectors[i].raw,
            &calibration,
            &data);

        snprintf(
            message,
            sizeof(message),
            "Temperature compensation failed for vector %zu",
            i);

        TEST_ASSERT_FLOAT_WITHIN_MESSAGE(
            TEMP_TOLERANCE_C,
            test_vectors[i].expected.temp_c,
            data.temp_c,
            message);
    }
}

void test_pressure_compensation(void)
{
    for (size_t i = 0; i < TEST_VECTOR_COUNT; ++i)
    {
        bmp390_data data = {0};
        char message[64];

        bmp390_compensate(
            &test_vectors[i].raw,
            &calibration,
            &data);

        snprintf(
            message,
            sizeof(message),
            "Temperature compensation failed for vector %zu",
            i);

        TEST_ASSERT_FLOAT_WITHIN_MESSAGE(
            PRESS_TOLERANCE_PA,
            test_vectors[i].expected.pressure_pa,
            data.pressure_pa,
            message);
    }
}