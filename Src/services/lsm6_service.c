#include "lsm6_service.h"
#include "lsm6.h"
#include "lsm6_devices.h"
#include "main.h"
#include "spi.h"

#include "debug_printf.h"
#include "platform_spi.h"
#include "platform_time.h"

static lsm6_data_s imu_data;

void lsm6_service_init()
{
    lsm6_init(&IMU1);

    // platform_delay_ms(50);

    lsm6_reset(&IMU1);

    // platform_delay_ms(50);

    lsm6_init(&IMU1);
}

void lsm6_service_run()
{
    lsm6_result_t result = lsm6_get_data(&IMU1, &imu_data);

    if (result == LSM6_SUCCESS)
    {
        DEBUG_PRINTF("Accel: %f, Gyro: %f, Time: %lu\n", imu_data.accel_x, imu_data.gyro_x, imu_data.timestamp_us);
    }
}