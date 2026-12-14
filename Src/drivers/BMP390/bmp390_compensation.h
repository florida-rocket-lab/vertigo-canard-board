#ifndef BMP390_COMPENSATION_H
#define BMP390_COMPENSATION_H

#include "bmp390.h"
#include "bmp390_data.h"

void bmp390_compensate(bmp390_raw_data_s *raw_data, bmp390_calib_data_s *calib_data, bmp390_data *data);
#endif /* BMP390_COMPENSATION_H */