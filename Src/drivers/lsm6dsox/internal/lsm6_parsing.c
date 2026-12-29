#include "lsm6_parsing.h"

/* Change these to match the FSR of the accelerometer and gyro */
#define LSM6_ACCEL_CURRENT_SENSITIVITY LSM6_ACCEL_SENSITIVITY_2G
#define LSM6_GYRO_CURRENT_SENSITIVITY LSM6_GYRO_SENSITIVITY_250DPS

static inline int16_t parse_i16_le(const uint8_t *bytes);
static inline float lsm6_accel_to_g(int16_t raw_data);
static inline float lsm6_gyro_to_dps(int16_t raw_data);

void lsm6_parse_data(const uint8_t rx_data[12], lsm6_data_s *data)
{
    data->gyro_x = lsm6_gyro_to_dps(parse_i16_le(&rx_data[0]));
    data->gyro_y = lsm6_gyro_to_dps(parse_i16_le(&rx_data[2]));
    data->gyro_z = lsm6_gyro_to_dps(parse_i16_le(&rx_data[4]));

    data->accel_x = lsm6_accel_to_g(parse_i16_le(&rx_data[6]));
    data->accel_y = lsm6_accel_to_g(parse_i16_le(&rx_data[8]));
    data->accel_z = lsm6_accel_to_g(parse_i16_le(&rx_data[10]));
}

static inline int16_t parse_i16_le(const uint8_t *bytes)
{
    return (int16_t)((uint16_t)bytes[0] |
                     ((uint16_t)bytes[1] << 8u));
}

static inline float lsm6_accel_to_g(int16_t raw_data)
{
    return raw_data * (LSM6_ACCEL_CURRENT_SENSITIVITY / 1000.f);
}

static inline float lsm6_gyro_to_dps(int16_t raw_data)
{
    return raw_data * (LSM6_GYRO_CURRENT_SENSITIVITY / 1000.f);
}