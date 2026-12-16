/* Dizzy roll controller: firmware interface (export_controller_test.m, omega-testing).
   Thin wrapper around the generated export function (one call of canardAsync.m: mode 0 init,
   1 IMU sample, 2 control step, 3 test settings; inputs and outputs in the root I/O structures). */
#include <string.h>
#include "canard_api.h"
#include "CanardControllerAsync.h"

static canard_out_t out;
static const double zero3[3] = {0.0, 0.0, 0.0};

static void invoke(double mode, double id, const double acc[3], const double gyro[3], uint32_t t, double v0, double v1)
{
    int i;
    rtU.mode = mode;
    rtU.id = id;
    for (i = 0; i < 3; i++)
    {
        rtU.acc[i] = acc[i];
        rtU.gyro[i] = gyro[i];
    }
    rtU.t_tick = t;
    rtU.val[0] = v0;
    rtU.val[1] = v1;
    canard_call();
    out.delta_cmd = rtY.delta_cmd;
    out.enable = rtY.enable;
    out.a_scale = rtY.a_scale;
    memcpy(out.x_est, rtY.x_est, sizeof out.x_est);
    memcpy(out.est_log, rtY.est_log, sizeof out.est_log);
    memcpy(out.ctrl_log, rtY.ctrl_log, sizeof out.ctrl_log);
    memcpy(out.fdir_log, rtY.fdir_log, sizeof out.fdir_log);
}

void canard_init(double h_pad)
{
    /* the generated initialize sets only the non-zero start values: clear every state first,
       so a second canard_init is a full restart */
    memset(&rtDW, 0, sizeof rtDW);
    CanardControllerAsync_initialize();
    invoke(0.0, 0.0, zero3, zero3, 0u, h_pad, 0.0);
    invoke(3.0, 0.0, zero3, zero3, 0u, 0.0, 0.0);
}

void canard_imu_sample(int id, const double acc[3], const double gyro[3], uint32_t t_us)
{
    if (id < 1 || id > 3)
    {
        return;
    }
    invoke(1.0, (double)id, acc, gyro, t_us, 0.0, 0.0);
}

double canard_control_step(uint32_t t_us)
{
    invoke(2.0, 0.0, zero3, zero3, t_us, 0.0, 0.0);
    return out.delta_cmd;
}

void canard_set_test(double bench_speed, double fdir_enable)
{
    invoke(3.0, 0.0, zero3, zero3, 0u, bench_speed, fdir_enable);
}

const canard_out_t *canard_outputs(void)
{
    return &out;
}
