/* Dizzy roll controller: firmware interface (export_controller_test.m, omega-testing). */
#ifndef CANARD_API_H
#define CANARD_API_H
#include <stdint.h>

typedef struct {
    double delta_cmd;    /* canard deflection command (rad) */
    double enable;       /* 1 controller on, 0 off (command fading to 0) */
    double a_scale;      /* FDIR authority sign: 1 nominal, -1 reversal flown through, 0 canards off */
    double x_est[12];    /* zE (m, down), vB[3] (m/s), q[4] earth-to-body (scalar first), omega_B[3] (rad/s), ok */
    double est_log[20];  /* estimator debug, see README.txt */
    double ctrl_log[10]; /* controller debug, see README.txt */
    double fdir_log[5];  /* FDIR debug, see README.txt */
} canard_out_t;

/* Once at start-up (and again to restart: every state back to its start value).
   h_pad = pad altitude above sea level (m). Sets bench_speed 0, fdir_enable 0. */
void canard_init(double h_pad);

/* One new IMU sample. id = 1, 2 or 3; acc = specific force (m/s^2), gyro = body rate (rad/s),
   both already in the controller body frame; t_us = TIM2 count at data-ready (1 MHz, wraps).
   Call once per sample, oldest first. */
void canard_imu_sample(int id, const double acc[3], const double gyro[3], uint32_t t_us);

/* Every 1 ms (1 kHz timer flag). t_us = TIM2 count now. Returns the canard command (rad). */
double canard_control_step(uint32_t t_us);

/* Bench mode airspeed (m/s, 0 = flight logic) and roll-reversal FDIR (0 off, 1 on). */
void canard_set_test(double bench_speed, double fdir_enable);

/* Outputs of the last control step. */
const canard_out_t *canard_outputs(void);

#endif
