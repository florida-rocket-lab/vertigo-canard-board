#ifndef BMP390_PARSING_H
#define BMP390_PARSING_H

#include "bmp390_data.h"

/**
 * @brief Parse the raw calibration data into a structured format.
 * @param raw_data Pointer to the raw calibration data.
 * @param calib Pointer to the structured calibration data.
 */
void bmp390_parse_calib_data(const bmp390_calib_raw_u *raw_data, bmp390_calib_data_s *calib);

/**
 * @brief Parse the raw sensor data into a structured format.
 * @param raw Pointer to the raw sensor data.
 * @param data Pointer to the structured sensor data.
 */
void bmp390_parse_raw_data(const uint8_t raw[14], bmp390_raw_data_s *data);

#endif /* BMP390_PARSING_H */