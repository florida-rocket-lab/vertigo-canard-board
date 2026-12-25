#include "bmp390_parsing.h"

static uint32_t read_u24_le(const uint8_t *data);

void bmp390_parse_calib_data(const bmp390_calib_raw_u *raw_data, bmp390_calib_data_s *calib)
{
    /* Temperature calibration coefficients */
    calib->par_t1 = raw_data->par_t1 * 0x1p8f;
    calib->par_t2 = raw_data->par_t2 * 0x1p-30f;
    calib->par_t3 = raw_data->par_t3 * 0x1p-48f;

    /* Pressure calibration coefficients */
    calib->par_p1 = (raw_data->par_p1 - 16384) * 0x1p-20f;
    calib->par_p2 = (raw_data->par_p2 - 16384) * 0x1p-29f;
    calib->par_p3 = raw_data->par_p3 * 0x1p-32f;
    calib->par_p4 = raw_data->par_p4 * 0x1p-37f;
    calib->par_p5 = raw_data->par_p5 * 0x1p3f;
    calib->par_p6 = raw_data->par_p6 * 0x1p-6f;
    calib->par_p7 = raw_data->par_p7 * 0x1p-8f;
    calib->par_p8 = raw_data->par_p8 * 0x1p-15f;
    calib->par_p9 = raw_data->par_p9 * 0x1p-48f;
    calib->par_p10 = raw_data->par_p10 * 0x1p-48f;
    calib->par_p11 = raw_data->par_p11 * 0x1p-65f;
}

void bmp390_parse_raw_data(const uint8_t raw[14], bmp390_raw_data_s *data)
{
    data->pressure = read_u24_le(&raw[0]);
    data->temp = read_u24_le(&raw[3]);
}

static uint32_t read_u24_le(const uint8_t *data)
{
    return (uint32_t)data[0] | ((uint32_t)data[1] << 8) | ((uint32_t)data[2] << 16);
}