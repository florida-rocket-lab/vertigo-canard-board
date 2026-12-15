/*
 * Sponsored License - for use in support of a program or activity
 * sponsored by MathWorks.  Not for government, commercial or other
 * non-sponsored organizational use.
 *
 * File: CanardControllerTest.h
 *
 * Code generated for Simulink model 'CanardControllerTest'.
 *
 * Model version                  : 1.1
 * Simulink Coder version         : 25.2 (R2025b) 28-Jul-2025
 * C/C++ source code generated on : Mon Dec 14 18:27:49 2026
 *
 * Target selection: ert.tlc
 * Embedded hardware selection: ARM Compatible->ARM Cortex-M
 * Code generation objectives:
 *    1. Execution efficiency
 *    2. RAM efficiency
 * Validation result: Not run
 */

#ifndef CanardControllerTest_h_
#define CanardControllerTest_h_
#ifndef CanardControllerTest_COMMON_INCLUDES_
#define CanardControllerTest_COMMON_INCLUDES_
#include "rtwtypes.h"
#include "rtw_continuous.h"
#include "rtw_solver.h"
#include "math.h"
#endif                               /* CanardControllerTest_COMMON_INCLUDES_ */

#include <string.h>

/* Macros for accessing real-time model data structure */
#ifndef rtmGetErrorStatus
#define rtmGetErrorStatus(rtm)         ((rtm)->errorStatus)
#endif

#ifndef rtmSetErrorStatus
#define rtmSetErrorStatus(rtm, val)    ((rtm)->errorStatus = (val))
#endif

/* Forward declaration for rtModel */
typedef struct tag_RTM RT_MODEL;

/* Block signals and states (default storage) for system '<Root>' */
typedef struct {
  real_T y_last[21];                   /* '<Root>/Controller' */
  real_T n_same[9];                    /* '<Root>/Controller' */
  real_T n_pass[9];                    /* '<Root>/Controller' */
  real_T v_hold[7];                    /* '<Root>/Controller' */
  real_T buf_h[200];                   /* '<Root>/Controller' */
  real_T buf_v[200];                   /* '<Root>/Controller' */
  real_T buf_s[200];                   /* '<Root>/Controller' */
  real_T s_q[4];                       /* '<Root>/Controller' */
  real_T s_vE[3];                      /* '<Root>/Controller' */
  real_T s_x[3];                       /* '<Root>/Controller' */
  real_T s_P[9];                       /* '<Root>/Controller' */
  real_T s_bg[3];                      /* '<Root>/Controller' */
  real_T delta_prev;                   /* '<Root>/Controller' */
  real_T ph;                           /* '<Root>/Controller' */
  real_T t_fl;                         /* '<Root>/Controller' */
  real_T mach;                         /* '<Root>/Controller' */
  real_T h_imu;                        /* '<Root>/Controller' */
  real_T v_imu;                        /* '<Root>/Controller' */
  real_T b_watch;                      /* '<Root>/Controller' */
  real_T b_toff;                       /* '<Root>/Controller' */
  real_T b_D;                          /* '<Root>/Controller' */
  real_T b_spk;                        /* '<Root>/Controller' */
  real_T b_res;                        /* '<Root>/Controller' */
  real_T m_h;                          /* '<Root>/Controller' */
  real_T m_v;                          /* '<Root>/Controller' */
  real_T m_spd;                        /* '<Root>/Controller' */
  real_T n;                            /* '<Root>/Controller' */
  real_T p_start;                      /* '<Root>/Controller' */
  real_T u_sum;                        /* '<Root>/Controller' */
  real_T pdot_prev;                    /* '<Root>/Controller' */
  real_T u_prev;                       /* '<Root>/Controller' */
  real_T num;                          /* '<Root>/Controller' */
  real_T den;                          /* '<Root>/Controller' */
  real_T k_hat;                        /* '<Root>/Controller' */
  real_T mode;                         /* '<Root>/Controller' */
  real_T timer;                        /* '<Root>/Controller' */
  real_T sat_t;                        /* '<Root>/Controller' */
  real_T sat_p0;                       /* '<Root>/Controller' */
  real_T sat_off;                      /* '<Root>/Controller' */
  real_T t_gap;                        /* '<Root>/Controller' */
  real_T t_upd;                        /* '<Root>/Controller' */
  real_T I;                            /* '<Root>/Controller' */
  real_T delta_prev_f;                 /* '<Root>/Controller' */
  real_T a_scale_prev;                 /* '<Root>/Controller' */
  real_T fade_from;                    /* '<Root>/Controller' */
  real_T fade_t;                       /* '<Root>/Controller' */
  boolean_T out[3];                    /* '<Root>/Controller' */
  boolean_T y_last_not_empty;          /* '<Root>/Controller' */
  boolean_T launched;                  /* '<Root>/Controller' */
  boolean_T h_init;                    /* '<Root>/Controller' */
  boolean_T b_on;                      /* '<Root>/Controller' */
  boolean_T s_x_not_empty;             /* '<Root>/Controller' */
  boolean_T have_prev;                 /* '<Root>/Controller' */
  boolean_T probe;                     /* '<Root>/Controller' */
} DW;

/* External inputs (root inport signals with default storage) */
typedef struct {
  real_T f_B[3];                       /* '<Root>/f_B' */
  real_T w_B[3];                       /* '<Root>/w_B' */
  real_T fdir_enable;                  /* '<Root>/fdir_enable' */
  real_T h_pad;                        /* '<Root>/h_pad' */
  real_T bench_speed;                  /* '<Root>/bench_speed' */
} ExtU;

/* External outputs (root outports fed by signals with default storage) */
typedef struct {
  real_T delta_cmd;                    /* '<Root>/delta_cmd' */
  real_T x_est[12];                    /* '<Root>/x_est' */
  boolean_T enable;                    /* '<Root>/enable' */
  real_T a_scale;                      /* '<Root>/a_scale' */
  real_T est_log[20];                  /* '<Root>/est_log' */
  real_T ctrl_log[10];                 /* '<Root>/ctrl_log' */
  real_T fdir_log[5];                  /* '<Root>/fdir_log' */
} ExtY;

/* Real-time Model Data Structure */
struct tag_RTM {
  const char_T * volatile errorStatus;
  DW *dwork;
};

/* Model entry point functions */
extern void CanardControllerTest_initialize(RT_MODEL *const rtM, ExtU *rtU, ExtY
  *rtY);
extern void CanardControllerTest_step(RT_MODEL *const rtM, ExtU *rtU, ExtY *rtY);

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
 * '<Root>' : 'CanardControllerTest'
 * '<S1>'   : 'CanardControllerTest/Controller'
 */
#endif                                 /* CanardControllerTest_h_ */

/*
 * File trailer for generated code.
 *
 * [EOF]
 */
