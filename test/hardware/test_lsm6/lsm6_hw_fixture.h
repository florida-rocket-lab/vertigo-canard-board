#ifndef LSM6_HW_FIXTURE_H
#define LSM6_HW_FIXTURE_H
#include <unity.h>
#include "lsm6.h"
#include "lsm6_spi.h"
#include "platform_time.h"
#include "platform_irq.h"
#include "stm32h7xx_hal.h"
extern lsm6_device_s lsm6_hw_device;
#define HW_SPI PLATFORM_SPI_LSM6DSOX_1
void lsm6_hw_init(void);
void lsm6_hw_wait(lsm6_data_s *data);
void lsm6_hw_irq(uint32_t timestamp);
#endif
