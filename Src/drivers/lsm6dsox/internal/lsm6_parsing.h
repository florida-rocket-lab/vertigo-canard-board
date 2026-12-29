#ifndef LSM6_PARSING_H
#define LSM6_PARSING_H

#include "lsm6_data.h"

void lsm6_parse_data(const uint8_t rx_data[12], lsm6_data_s *data);

#endif /* LSM6_PARSING_H */
