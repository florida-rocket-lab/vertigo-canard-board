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

void controller_service_init()
{
    canard_init(0);
    canard_set_test(150, 0);
}

void controller_service_task()
{
    double canard_angle = canard_control_step(__HAL_TIM_GET_COUNTER(&htim2));
    canard_out_t *outputs;
    outputs = canard_outputs();

    // DEBUG_PRINTF("Xest: %lf, %lf, %lf, %lf, %lf, %lf, %lf, %lf, %lf, %lf, %lf, %lf\n",
    //              outputs->x_est[0],
    //              outputs->x_est[1],
    //              outputs->x_est[2],
    //              outputs->x_est[3],
    //              outputs->x_est[4],
    //              outputs->x_est[5],
    //              outputs->x_est[6],
    //              outputs->x_est[7],
    //              outputs->x_est[8],
    //              outputs->x_est[9],
    //              outputs->x_est[10],
    //              outputs->x_est[11]);

    // DEBUG_PRINTF("EST Log: %lf, %lf, %lf, %lf, %lf, %lf, %lf, %lf, %lf, %lf, %lf, %lf, %lf, %lf, %lf, %lf, %lf, %lf, %lf, %lf\n",
    //              outputs->est_log[0],
    //              outputs->est_log[1],
    //              outputs->est_log[2],
    //              outputs->est_log[3],
    //              outputs->est_log[4],
    //              outputs->est_log[5],
    //              outputs->est_log[6],
    //              outputs->est_log[7],
    //              outputs->est_log[8],
    //              outputs->est_log[9],
    //              outputs->est_log[10],
    //              outputs->est_log[11],
    //              outputs->est_log[12],
    //              outputs->est_log[13],
    //              outputs->est_log[14],
    //              outputs->est_log[15],
    //              outputs->est_log[16],
    //              outputs->est_log[17],
    //              outputs->est_log[18],
    //              outputs->est_log[19]);

    DEBUG_PRINTF("CTRL Log: %lf, %lf, %lf, %lf, %lf, %lf, %lf, %lf, %lf, %lf\n",
                 outputs->ctrl_log[0],
                 outputs->ctrl_log[1],
                 outputs->ctrl_log[2],
                 outputs->ctrl_log[3],
                 outputs->ctrl_log[4],
                 outputs->ctrl_log[5],
                 outputs->ctrl_log[6],
                 outputs->ctrl_log[7],
                 outputs->ctrl_log[8],
                 outputs->ctrl_log[9]);
    // DEBUG_PRINTF("Canard Angle: %lf\n", canard_angle);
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
