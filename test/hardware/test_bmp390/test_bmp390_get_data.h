#ifndef TEST_BMP390_GET_DATA_H
#define TEST_BMP390_GET_DATA_H

void test_bmp390_get_data_not_initialized(void);
void test_bmp390_get_data_invalid_input(void);
void test_bmp390_get_data_success(void);
void test_bmp390_get_data_consecutive(void);
void test_bmp390_get_data_not_ready(void);
void test_bmp390_get_data_timestamp_period(void);
void test_bmp390_get_data_delayed(void);
void test_bmp390_get_data_reset_after_acquisition(void);

#endif /* TEST_BMP390_GET_DATA_H */