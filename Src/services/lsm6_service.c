#include "lsm6_service.h"
#include "lsm6dsox.h"
#include "main.h"
#include "spi.h"

#include "debug_printf.h"

/* STATIC VARIABLE DEFINITIONS */
static lsm6_device_s IMU1 = {
    .hspi = &hspi1,
    .CS_GPIOx = IMU1_CS_GPIO_Port,
    .CS_GPIO_Pin = IMU1_CS_Pin,
};

// static lsm6_device_s IMU2 = {
//     .hspi = &hspi1,
//     .CS_GPIOx = IMU2_CS_GPIO_Port,
//     .CS_GPIO_Pin = IMU2_CS_Pin,
// };

// static lsm6_device_s IMU3 = {
//     .hspi = &hspi1,
//     .CS_GPIOx = IMU3_CS_GPIO_Port,
//     .CS_GPIO_Pin = IMU3_CS_Pin,
// };

static lsm6_data_s imu_data;

void lsm6_service_init()
{
    lsm6_result_t status = lsm6_init(&IMU1);
    UNUSED(status);
}

void lsm6_service_run()
{
    lsm6_result_t result = lsm6_get_data(&IMU1, &imu_data);

    if (result == LSM6_SUCCESS)
    {
        DEBUG_PRINTF("Accel: %f, Gyro: %f, Time: %lu\n", imu_data.accel_x, imu_data.gyro_x, imu_data.timestamp_us);
    }
}

void lsm6_service_isr_manager(uint8_t imu_num, uint32_t timestamp)
{
    if (imu_num > 2)
    {
        return;
    }

    switch (imu_num)
    {
    case 0:
        lsm6_data_ready_isr(&IMU1, timestamp);
        break;
    case 1:
        // lsm6_data_ready_isr(&IMU2, timestamp);
        break;
    case 2:
        // lsm6_data_ready_isr(&IMU3, timestamp);
        break;
    }
}
