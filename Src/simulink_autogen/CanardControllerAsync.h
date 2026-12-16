/*
 * Sponsored License - for use in support of a program or activity
 * sponsored by MathWorks.  Not for government, commercial or other
 * non-sponsored organizational use.
 *
 * File: CanardControllerAsync.h
 *
 * Code generated for Simulink model 'CanardControllerAsync'.
 *
 * Model version                  : 1.1
 * Simulink Coder version         : 25.2 (R2025b) 28-Jul-2025
 * C/C++ source code generated on : Wed Dec 16 00:36:42 2026
 *
 * Target selection: ert.tlc
 * Embedded hardware selection: ARM Compatible->ARM Cortex-M
 * Code generation objectives:
 *    1. Execution efficiency
 *    2. RAM efficiency
 * Validation result: Not run
 */

#ifndef CanardControllerAsync_h_
#define CanardControllerAsync_h_
#ifndef CanardControllerAsync_COMMON_INCLUDES_
#define CanardControllerAsync_COMMON_INCLUDES_
#include "rtwtypes.h"
#include "rtw_continuous.h"
#include "rtw_solver.h"
#include "math.h"
#endif                              /* CanardControllerAsync_COMMON_INCLUDES_ */

#include <stddef.h>

/* Macros for accessing real-time model data structure */
#ifndef rtmGetErrorStatus
#define rtmGetErrorStatus(rtm)         ((rtm)->errorStatus)
#endif

#ifndef rtmSetErrorStatus
#define rtmSetErrorStatus(rtm, val)    ((rtm)->errorStatus = (val))
#endif

/* Forward declaration for rtModel */
typedef struct tag_RTM RT_MODEL;

/* Custom Type definition for MATLAB Function: '<S1>/core' */
#ifndef struct_tag_sQxmf0FPHlFx8sjjJ1n9OC
#define struct_tag_sQxmf0FPHlFx8sjjJ1n9OC

struct tag_sQxmf0FPHlFx8sjjJ1n9OC
{
  char_T name[5];
  real_T t_burnout;
  real_T m_wet;
  real_T m_dry;
  real_T m_dot;
  real_T I_B_wet[9];
  real_T I_B_dry[9];
  real_T d_rock;
  real_T pos_z_CP_body_nose;
  real_T Cla_rock;
  real_T Cda_rock;
  real_T alt_data[87];
  real_T a_data[87];
  real_T P_data[87];
  real_T rho_data[87];
  real_T pos_z_CG_wet_nose;
  real_T pos_z_CG_dry_nose;
  real_T k_N_rock;
  real_T k_N_can;
  real_T k_N_fin;
  real_T ang_B_init[3];
  real_T ang_pos_fin[4];
  real_T align_ang_fin[4];
  real_T n_fin;
  real_T pos_z_CP_fin_nose;
  real_T pos_r_CP_fin_nose;
  real_T A_fin_planform;
  real_T Cla_fin;
  real_T Cda_fin;
  real_T ang_pos_can[2];
  real_T align_ang_can[2];
  real_T n_can;
  real_T sa_can;
  real_T pos_z_CP_can_nose;
  real_T pos_r_CP_can_nose;
  real_T A_can_planform;
  real_T AR_can;
  real_T Cda_can;
  boolean_T controller_state;
  real_T Kp_can;
  real_T Ki_can;
  real_T Ki2_can;
  real_T Ts_controller;
  real_T a_model;
  real_T ba_model;
  real_T cla_mach_band;
  real_T qbar_design;
  real_T Mach_design;
  real_T V_design;
  real_T qbar_min;
  real_T qbar_taper;
  real_T a_min;
  boolean_T aw_on;
  real_T int_mode;
  real_T fade_time;
  real_T tilt_max;
  boolean_T fdir_on;
  boolean_T fdir_flip;
  real_T fdir_block;
  real_T fdir_lambda;
  real_T fdir_prior_weight;
  real_T fdir_du_min;
  real_T fdir_k_rev;
  real_T fdir_confirm;
  real_T fdir_sat_time;
  real_T fdir_sat_dp;
  real_T fdir_sat_gap;
  real_T fdir_stale;
  real_T fdir_probe_k;
  real_T fdir_sat_k;
  real_T fdir_sat_dp_low;
  real_T fdir_u_lag;
  real_T fdir_reprobe;
  real_T estimator;
  real_T g;
  real_T k_baro_z;
  real_T k_baro_v;
  real_T launch_accel;
  real_T kf_Q[11];
  real_T kf_P0[11];
  real_T kf_baro_model_sigma;
  real_T kf_Q_bg;
  real_T kf_P0_bg;
  real_T kf_bg0[3];
  boolean_T kf_pad_updates;
  real_T kf_pad_R_w;
  real_T kf_pad_R_v;
  real_T kf_pad_still_w;
  real_T kf_pad_still_f;
  boolean_T vote_median;
  real_T chk_stale_imu;
  real_T chk_stale_baro;
  real_T chk_max_f;
  real_T chk_max_w;
  real_T chk_P_range[2];
  real_T chk_dev_f;
  real_T chk_dev_w;
  real_T chk_dev_P;
  real_T chk_rejoin[3];
  real_T t_tick_hz;
  real_T chk_missing_imu;
  real_T chk_stuck_imu;
  real_T bm_use[6];
  real_T bm_win;
  real_T bm_v_min;
  real_T bm_sign_db;
  real_T bm_slope;
  real_T bm_rate;
  real_T bm_margin0;
  real_T bm_a_drift;
  real_T bm_v_drift;
  real_T bm_watch;
  real_T bm_watch_scale;
  real_T baro_mach_off;
  boolean_T baro_flight;
  real_T s_sigma_h;
  real_T s_q_a;
  real_T s_P0[2];
  real_T s_bias_tau;
  real_T kf_P0_b;
  real_T kf_q_b;
  real_T ang_max;
  real_T omega_max_can;
  real_T sigma_B1;
  real_T sigma_B2;
  real_T sigma_B3;
  real_T sigma_I1_g;
  real_T sigma_I2_g;
  real_T sigma_I3_g;
};

#endif                                 /* struct_tag_sQxmf0FPHlFx8sjjJ1n9OC */

#ifndef typedef_sQxmf0FPHlFx8sjjJ1n9OC
#define typedef_sQxmf0FPHlFx8sjjJ1n9OC

typedef struct tag_sQxmf0FPHlFx8sjjJ1n9OC sQxmf0FPHlFx8sjjJ1n9OC;

#endif                                 /* typedef_sQxmf0FPHlFx8sjjJ1n9OC */

/* Block signals and states (default storage) for system '<Root>' */
typedef struct {
  sQxmf0FPHlFx8sjjJ1n9OC expl_temp;
  real_T o_x[12];                      /* '<S1>/core' */
  real_T o_el[20];                     /* '<S1>/core' */
  real_T o_cl[10];                     /* '<S1>/core' */
  real_T o_fl[5];                      /* '<S1>/core' */
  real_T a_f[9];                       /* '<S1>/core' */
  real_T a_w[9];                       /* '<S1>/core' */
  real_T a_rx[3];                      /* '<S1>/core' */
  real_T a_same[6];                    /* '<S1>/core' */
  real_T a_pass[6];                    /* '<S1>/core' */
  real_T a_vf[3];                      /* '<S1>/core' */
  real_T a_vw[3];                      /* '<S1>/core' */
  real_T a_q[4];                       /* '<S1>/core' */
  real_T a_vE[3];                      /* '<S1>/core' */
  real_T a_x[3];                       /* '<S1>/core' */
  real_T a_P[9];                       /* '<S1>/core' */
  real_T a_bg[3];                      /* '<S1>/core' */
  real_T delta_prev;                   /* '<S1>/core' */
  real_T h_pad;                        /* '<S1>/core' */
  real_T bench;                        /* '<S1>/core' */
  real_T fdir_en;                      /* '<S1>/core' */
  real_T o_delta;                      /* '<S1>/core' */
  real_T o_scale;                      /* '<S1>/core' */
  real_T a_ref_tick;                   /* '<S1>/core' */
  real_T a_ref_t;                      /* '<S1>/core' */
  real_T a_tp;                         /* '<S1>/core' */
  real_T a_tfl;                        /* '<S1>/core' */
  real_T a_himu;                       /* '<S1>/core' */
  real_T a_vimu;                       /* '<S1>/core' */
  real_T a_T;                          /* '<S1>/core' */
  real_T a_nsamp;                      /* '<S1>/core' */
  real_T a_dtmax;                      /* '<S1>/core' */
  real_T a_nlate;                      /* '<S1>/core' */
  real_T a_newest;                     /* '<S1>/core' */
  real_T n;                            /* '<S1>/core' */
  real_T p_start;                      /* '<S1>/core' */
  real_T u_sum;                        /* '<S1>/core' */
  real_T pdot_prev;                    /* '<S1>/core' */
  real_T u_prev;                       /* '<S1>/core' */
  real_T num;                          /* '<S1>/core' */
  real_T den;                          /* '<S1>/core' */
  real_T k_hat;                        /* '<S1>/core' */
  real_T mode;                         /* '<S1>/core' */
  real_T timer;                        /* '<S1>/core' */
  real_T sat_t;                        /* '<S1>/core' */
  real_T sat_p0;                       /* '<S1>/core' */
  real_T sat_off;                      /* '<S1>/core' */
  real_T t_gap;                        /* '<S1>/core' */
  real_T t_upd;                        /* '<S1>/core' */
  real_T rp_t;                         /* '<S1>/core' */
  real_T I;                            /* '<S1>/core' */
  real_T I2;                           /* '<S1>/core' */
  real_T delta_prev_c;                 /* '<S1>/core' */
  real_T a_scale_prev;                 /* '<S1>/core' */
  real_T fade_from;                    /* '<S1>/core' */
  real_T fade_t;                       /* '<S1>/core' */
  boolean_T a_seen[3];                 /* '<S1>/core' */
  boolean_T a_out[2];                  /* '<S1>/core' */
  boolean_T o_enable;                  /* '<S1>/core' */
  boolean_T a_ref_tick_not_empty;      /* '<S1>/core' */
  boolean_T a_tp_set;                  /* '<S1>/core' */
  boolean_T a_launched;                /* '<S1>/core' */
  boolean_T tilted;                    /* '<S1>/core' */
  boolean_T have_prev;                 /* '<S1>/core' */
  boolean_T probe;                     /* '<S1>/core' */
} DW;

/* External inputs (root inport signals with default storage) */
typedef struct {
  real_T mode;                         /* '<Root>/mode' */
  real_T id;                           /* '<Root>/id' */
  real_T acc[3];                       /* '<Root>/acc' */
  real_T gyro[3];                      /* '<Root>/gyro' */
  uint32_T t_tick;                     /* '<Root>/t_tick' */
  real_T val[2];                       /* '<Root>/val' */
} ExtU;

/* External outputs (root outports fed by signals with default storage) */
typedef struct {
  real_T delta_cmd;                    /* '<Root>/delta_cmd' */
  real_T enable;                       /* '<Root>/enable' */
  real_T a_scale;                      /* '<Root>/a_scale' */
  real_T x_est[12];                    /* '<Root>/x_est' */
  real_T est_log[20];                  /* '<Root>/est_log' */
  real_T ctrl_log[10];                 /* '<Root>/ctrl_log' */
  real_T fdir_log[5];                  /* '<Root>/fdir_log' */
} ExtY;

/* Real-time Model Data Structure */
struct tag_RTM {
  const char_T * volatile errorStatus;
};

/* Block signals and states (default storage) */
extern DW rtDW;

/* External inputs (root inport signals with default storage) */
extern ExtU rtU;

/* External outputs (root outports fed by signals with default storage) */
extern ExtY rtY;

/* Model entry point functions */
extern void CanardControllerAsync_initialize(void);

/* Exported entry point function */
extern void canard_call(void);

/* Real-time Model object */
extern RT_MODEL *const rtM;

/*-
 * The generated code includes comments that allow you to trace directly
 * back to the appropriate location in the model.  The basic format
 * is <system>/block_name, where system is the system number (uniquely
 * assigned by Simulink) and block_name is the name of the block.
 *
 * Use the MATLAB hilite_system command to trace the generated code back
 * to the model.  For example,
 *
 * hilite_system('<S3>')    - opens system 3
 * hilite_system('<S3>/Kp') - opens and selects block Kp which resides in S3
 *
 * Here is the system hierarchy for this model
 *
 * '<Root>' : 'CanardControllerAsync'
 * '<S1>'   : 'CanardControllerAsync/canard_core'
 * '<S2>'   : 'CanardControllerAsync/canard_core/core'
 */
#endif                                 /* CanardControllerAsync_h_ */

/*
 * File trailer for generated code.
 *
 * [EOF]
 */
