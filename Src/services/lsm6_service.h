#ifndef LSM6_SERVICE_H
#define LSM6_SERVICE_H

#include <stdint.h>

void lsm6_service_init();
void lsm6_service_run();

void lsm6_service_isr_manager(uint8_t imu_num, uint32_t timestamp);

#endif /* LSM6_SERVICE_H */