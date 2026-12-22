#ifndef BMP390_SERVICE_H
#define BMP390_SERVICE_H

#include <stdint.h>

void bmp390_service_init();
void bmp390_service_run();

// void bmp390_service_isr_manager(uint8_t imu_num, uint32_t timestamp);

#endif /* BMP390_SERVICE_H */