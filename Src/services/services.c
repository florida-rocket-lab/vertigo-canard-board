#include "services.h"
#include "canard_api.h"
#include "lsm6dsox.h"
#include "spi.h"
#include "tim.h"
#include "debug_printf.h"

lsm6_device_s IMU1 = {
    .hspi = &hspi1,
    .CS_GPIOx = IMU1_CS_GPIO_Port,
    .CS_GPIO_Pin = IMU1_CS_Pin,
};

lsm6_device_s IMU2 = {
    .hspi = &hspi1,
    .CS_GPIOx = IMU2_CS_GPIO_Port,
    .CS_GPIO_Pin = IMU2_CS_Pin,
};

lsm6_device_s IMU3 = {
    .hspi = &hspi1,
    .CS_GPIOx = IMU3_CS_GPIO_Port,
    .CS_GPIO_Pin = IMU3_CS_Pin,
};

void controller_service_task()
{
    double canard_angle = canard_control_step(__HAL_TIM_GET_COUNTER(&htim2));
    canard_out_t *outputs;
    outputs = canard_outputs();

    DEBUG_PRINTF("Canard Enabled: %lf\n", outputs->enable);
}

void lsm6_service_init()
{
    lsm6_init(&IMU1, &htim2);
}

void lsm6_service_task()
{
    lsm6_accel_data_s accel_data;
    lsm6_gyro_data_s gyro_data;
    lsm6_result_t result = lsm6_get_fifo_data(&IMU1, &accel_data, &gyro_data, 16, NULL);

    if (result == LSM6_SUCCESS)
    {
        double accel[3] = {accel_data.accel_x, accel_data.accel_y, accel_data.accel_z};
        double gyro[3] = {gyro_data.gyro_x, gyro_data.gyro_y, gyro_data.gyro_z};

        canard_imu_sample(1, accel, gyro, __HAL_TIM_GET_COUNTER(&htim2));
    }
}
