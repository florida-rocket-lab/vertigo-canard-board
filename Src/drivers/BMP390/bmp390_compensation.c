#include "bmp390_compensation.h"

void bmp390_compensate(const bmp390_raw_data_s *raw_data, const bmp390_calib_data_s *calib_data, bmp390_data *data)
{
    float raw_temp = raw_data->temp;
    float raw_pressure = raw_data->pressure;
    float raw_pressure_squared = raw_pressure * raw_pressure;
    float raw_pressure_cubed = raw_pressure * raw_pressure * raw_pressure;

    /* Temporary variables */
    float partial_data1;
    float partial_data2;
    float partial_data3;
    float partial_data4;
    float partial_out1;
    float partial_out2;

    partial_data1 = (float)(raw_temp - calib_data->par_t1);
    partial_data2 = (float)(partial_data1 * calib_data->par_t2);

    data->temp_c = partial_data2 + (partial_data1 * partial_data1) * calib_data->par_t3;

    /* Temporary and also temperature*/
    float temp = data->temp_c;
    float temp_squared = temp * temp;
    float temp_cubed = temp * temp * temp;

    /* Calibration data */
    partial_data1 = calib_data->par_p6 * temp;
    partial_data2 = calib_data->par_p7 * temp_squared;
    partial_data3 = calib_data->par_p8 * temp_cubed;
    partial_out1 = calib_data->par_p5 + partial_data1 + partial_data2 + partial_data3;

    partial_data1 = calib_data->par_p2 * temp;
    partial_data2 = calib_data->par_p3 * temp_squared;
    partial_data3 = calib_data->par_p4 * temp_cubed;
    partial_out2 = raw_pressure * (calib_data->par_p1 + partial_data1 + partial_data2 + partial_data3);

    partial_data1 = raw_pressure_squared;
    partial_data2 = calib_data->par_p9 + calib_data->par_p10 * temp;
    partial_data3 = partial_data1 * partial_data2;
    partial_data4 = partial_data3 + raw_pressure_cubed * calib_data->par_p11;

    data->pressure_pa = partial_out1 + partial_out2 + partial_data4;
}
