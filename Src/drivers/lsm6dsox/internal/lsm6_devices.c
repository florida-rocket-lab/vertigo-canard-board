#include "lsm6_devices.h"

lsm6_device_s IMU1 = {
    .spi_device = PLATFORM_SPI_LSM6DSOX_1,
    .data_ready = false,
    .timestamp_us = 0u,
    .initialized = false};