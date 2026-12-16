/*
 * Sponsored License - for use in support of a program or activity
 * sponsored by MathWorks.  Not for government, commercial or other
 * non-sponsored organizational use.
 *
 * File: CanardControllerAsync.c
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

#include "CanardControllerAsync.h"
#include "rtwtypes.h"
#include <string.h>
#include <math.h>
#include "math.h"

/* Block signals and states (default storage) */
DW rtDW;

/* External inputs (root inport signals with default storage) */
ExtU rtU;

/* External outputs (root outports fed by signals with default storage) */
ExtY rtY;

/* Real-time model */
static RT_MODEL rtM_;
RT_MODEL *const rtM = &rtM_;
extern real_T rt_powd_snf(real_T u0, real_T u1);
extern real_T rt_roundd_snf(real_T u);

/* Forward declaration for local functions */
static real_T norm(const real_T x[3]);
static int32_T combineVectorElements(const boolean_T x[3]);
static real_T norm_a(const real_T x[4]);
static int32_T bsearch(const real_T x[87], real_T xi);
static real_T interp1(real_T varargin_3);
static real_T sum(const real_T x[3]);
static real_T sum_m(const real_T x[6]);
static void stateEstimator_c(uint32_T t_tick, real_T h_pad, real_T x_est[12],
  real_T est_log[20]);
static real_T interp1_f(real_T varargin_3);
static void rollFDIR(const real_T x[12], real_T delta_prev, boolean_T enable,
                     real_T *a_scale, real_T fdir_log[5]);
static void quatTools(const real_T a[3], real_T out[4]);
static void diag(const real_T v[3], real_T d[9]);
static boolean_T all(const boolean_T x[3]);
static void median(const real_T x[9], real_T y[3]);
static real_T maximum(const real_T x[3]);
static void quatTools_i(const real_T a[4], const real_T b[3], real_T out[4]);
static void stateEstimator(const real_T y[21], const sQxmf0FPHlFx8sjjJ1n9OC *b_c,
  real_T id, uint32_T t_tick, real_T h_pad);
static real_T rtGetInf(void);
static real32_T rtGetInfF(void);
static real_T rtGetMinusInf(void);
static real32_T rtGetMinusInfF(void);
static real_T rtGetNaN(void);
static real32_T rtGetNaNF(void);
extern real_T rtInf;
extern real_T rtMinusInf;
extern real_T rtNaN;
extern real32_T rtInfF;
extern real32_T rtMinusInfF;
extern real32_T rtNaNF;
static boolean_T rtIsInf(real_T value);
static boolean_T rtIsInfF(real32_T value);
static boolean_T rtIsNaN(real_T value);
static boolean_T rtIsNaNF(real32_T value);
real_T rtNaN = -(real_T)NAN;
real_T rtInf = (real_T)INFINITY;
real_T rtMinusInf = -(real_T)INFINITY;
real32_T rtNaNF = -(real32_T)NAN;
real32_T rtInfF = (real32_T)INFINITY;
real32_T rtMinusInfF = -(real32_T)INFINITY;

/* Return rtInf needed by the generated code. */
static real_T rtGetInf(void)
{
  return rtInf;
}

/* Get rtInfF needed by the generated code. */
static real32_T rtGetInfF(void)
{
  return rtInfF;
}

/* Return rtMinusInf needed by the generated code. */
static real_T rtGetMinusInf(void)
{
  return rtMinusInf;
}

/* Return rtMinusInfF needed by the generated code. */
static real32_T rtGetMinusInfF(void)
{
  return rtMinusInfF;
}

/* Return rtNaN needed by the generated code. */
static real_T rtGetNaN(void)
{
  return rtNaN;
}

/* Return rtNaNF needed by the generated code. */
static real32_T rtGetNaNF(void)
{
  return rtNaNF;
}

/* Test if value is infinite */
static boolean_T rtIsInf(real_T value)
{
  return (boolean_T)isinf(value);
}

/* Test if single-precision value is infinite */
static boolean_T rtIsInfF(real32_T value)
{
  return (boolean_T)isinf(value);
}

/* Test if value is not a number */
static boolean_T rtIsNaN(real_T value)
{
  return (boolean_T)(isnan(value) != 0);
}

/* Test if single-precision value is not a number */
static boolean_T rtIsNaNF(real32_T value)
{
  return (boolean_T)(isnan(value) != 0);
}

/* Function for MATLAB Function: '<S1>/core' */
static real_T norm(const real_T x[3])
{
  real_T absxk;
  real_T scale;
  real_T t;
  real_T y;
  scale = 3.3121686421112381E-170;
  absxk = fabs(x[0]);
  if (absxk > 3.3121686421112381E-170) {
    y = 1.0;
    scale = absxk;
  } else {
    t = absxk / 3.3121686421112381E-170;
    y = t * t;
  }

  absxk = fabs(x[1]);
  if (absxk > scale) {
    t = scale / absxk;
    y = y * t * t + 1.0;
    scale = absxk;
  } else {
    t = absxk / scale;
    y += t * t;
  }

  absxk = fabs(x[2]);
  if (absxk > scale) {
    t = scale / absxk;
    y = y * t * t + 1.0;
    scale = absxk;
  } else {
    t = absxk / scale;
    y += t * t;
  }

  y = scale * sqrt(y);
  if (rtIsNaN(y)) {
    int32_T k;
    k = 0;
    int32_T exitg1;
    do {
      exitg1 = 0;
      if (k < 3) {
        if (rtIsNaN(x[k])) {
          exitg1 = 1;
        } else {
          k++;
        }
      } else {
        y = (rtInf);
        exitg1 = 1;
      }
    } while (exitg1 == 0);
  }

  return y;
}

/* Function for MATLAB Function: '<S1>/core' */
static int32_T combineVectorElements(const boolean_T x[3])
{
  return (x[0] + x[1]) + x[2];
}

/* Function for MATLAB Function: '<S1>/core' */
static real_T norm_a(const real_T x[4])
{
  real_T absxk;
  real_T scale;
  real_T t;
  real_T y;
  scale = 3.3121686421112381E-170;
  absxk = fabs(x[0]);
  if (absxk > 3.3121686421112381E-170) {
    y = 1.0;
    scale = absxk;
  } else {
    t = absxk / 3.3121686421112381E-170;
    y = t * t;
  }

  absxk = fabs(x[1]);
  if (absxk > scale) {
    t = scale / absxk;
    y = y * t * t + 1.0;
    scale = absxk;
  } else {
    t = absxk / scale;
    y += t * t;
  }

  absxk = fabs(x[2]);
  if (absxk > scale) {
    t = scale / absxk;
    y = y * t * t + 1.0;
    scale = absxk;
  } else {
    t = absxk / scale;
    y += t * t;
  }

  absxk = fabs(x[3]);
  if (absxk > scale) {
    t = scale / absxk;
    y = y * t * t + 1.0;
    scale = absxk;
  } else {
    t = absxk / scale;
    y += t * t;
  }

  y = scale * sqrt(y);
  if (rtIsNaN(y)) {
    int32_T k;
    k = 0;
    int32_T exitg1;
    do {
      exitg1 = 0;
      if (k < 4) {
        if (rtIsNaN(x[k])) {
          exitg1 = 1;
        } else {
          k++;
        }
      } else {
        y = (rtInf);
        exitg1 = 1;
      }
    } while (exitg1 == 0);
  }

  return y;
}

/* Function for MATLAB Function: '<S1>/core' */
static int32_T bsearch(const real_T x[87], real_T xi)
{
  int32_T high_i;
  int32_T low_ip1;
  int32_T n;
  high_i = 87;
  n = 1;
  low_ip1 = 2;
  while (high_i > low_ip1) {
    int32_T mid_i;
    mid_i = (n + high_i) >> 1;
    if (xi >= x[mid_i - 1]) {
      n = mid_i;
      low_ip1 = mid_i + 1;
    } else {
      high_i = mid_i;
    }
  }

  return n;
}

/* Function for MATLAB Function: '<S1>/core' */
static real_T interp1(real_T varargin_3)
{
  real_T tmp[87];
  real_T Vq;
  real_T r;
  int32_T n;
  static const real_T y[87] = { 340.4137981, 336.5524226, 332.646227,
    328.6936134, 324.6928867, 320.6422459, 316.5397748, 312.3834314, 308.1710359,
    303.9002575, 299.5685993, 295.1733811, 295.1733811, 295.1733811, 295.1733811,
    295.1733811, 295.1733811, 295.1733811, 295.1733811, 295.1733811, 295.1733811,
    295.8538185, 296.5326946, 297.2100201, 297.8858054, 298.5600612, 299.2327976,
    299.904025, 300.5737535, 301.241993, 301.9087534, 302.5740445, 303.2378761,
    305.0889202, 306.9288011, 308.7577185, 310.5758658, 312.3834314, 314.1805976,
    315.9675421, 317.7444372, 319.5114507, 321.2687456, 323.0164804, 324.7548096,
    326.4838834, 328.203848, 329.914846, 329.914846, 329.914846, 329.914846,
    329.914846, 328.203848, 326.4838834, 324.7548096, 323.0164804, 321.2687456,
    319.5114507, 317.7444372, 315.9675421, 314.1805976, 312.3834314, 310.5758658,
    308.7577185, 306.9288011, 305.0889202, 303.2378761, 301.3754631, 299.5014691,
    297.6156754, 295.7178563, 293.8077786, 292.4357992, 291.0573527, 289.6723468,
    288.2806868, 286.882276, 285.4770152, 284.0648026, 282.6455342, 281.219103,
    279.7853995, 278.3443114, 276.8957233, 275.4395169, 273.9755708, 272.5037601
  };

  Vq = (rtNaN);
  if ((!rtIsNaN(varargin_3)) && ((!(varargin_3 > 86000.0)) && (!(varargin_3 <
         0.0)))) {
    for (n = 0; n < 87; n++) {
      tmp[n] = 1000.0 * (real_T)n;
    }

    n = bsearch(tmp, varargin_3) - 1;
    r = 1000.0 * (real_T)n;
    r = (varargin_3 - r) / ((real_T)(n + 1) * 1000.0 - r);
    if (r == 0.0) {
      Vq = y[n];
    } else if (r == 1.0) {
      Vq = y[n + 1];
    } else if (y[n + 1] == y[n]) {
      Vq = y[n];
    } else {
      Vq = (1.0 - r) * y[n] + y[n + 1] * r;
    }
  }

  return Vq;
}

/* Function for MATLAB Function: '<S1>/core' */
static real_T sum(const real_T x[3])
{
  return (x[0] + x[1]) + x[2];
}

/* Function for MATLAB Function: '<S1>/core' */
static real_T sum_m(const real_T x[6])
{
  real_T y;
  int32_T k;
  y = x[0];
  for (k = 0; k < 5; k++) {
    y += x[k + 1];
  }

  return y;
}

/* Function for MATLAB Function: '<S1>/core' */
static void stateEstimator_c(uint32_T t_tick, real_T h_pad, real_T x_est[12],
  real_T est_log[20])
{
  real_T V[9];
  real_T V_0[9];
  real_T V_3[9];
  real_T tmp[6];
  real_T V_1[3];
  real_T V_2[3];
  real_T vote[3];
  real_T d;
  real_T q_idx_1;
  real_T q_idx_2;
  real_T q_idx_3;
  real_T q_tmp;
  real_T q_tmp_0;
  real_T q_tmp_1;
  real_T q_tmp_2;
  real_T q_tmp_3;
  real_T q_tmp_4;
  real_T q_tmp_5;
  real_T q_tmp_6;
  real_T t_now;
  int32_T nv[2];
  int32_T V_tmp;
  int32_T V_tmp_0;
  int32_T i;
  int32_T s;
  int8_T S_tmp[3];
  int8_T S_tmp_0[3];
  int8_T o_idx_0;
  int8_T o_idx_1;
  boolean_T avail[3];
  boolean_T start[3];
  boolean_T use[3];
  boolean_T valid[3];
  boolean_T b;
  boolean_T f;
  boolean_T f_idx_0;
  boolean_T f_idx_1;
  boolean_T in_range;
  static const int8_T i_0[3] = { 0, 0, 1 };

  static const real_T a[9] = { 0.0, 0.0, 0.0, 0.0, 0.040000000000000008, 0.0,
    0.0, 0.0, 0.0 };

  static const real_T n[2] = { 10.0, 0.2 };

  boolean_T exitg1;
  boolean_T guard1;
  boolean_T guard2;
  if (!rtDW.a_ref_tick_not_empty) {
    rtDW.a_ref_tick = t_tick;
    rtDW.a_ref_tick_not_empty = true;
    rtDW.a_ref_t = 0.0;
    memset(&rtDW.a_f[0], 0, 9U * sizeof(real_T));
    memset(&rtDW.a_w[0], 0, 9U * sizeof(real_T));
    rtDW.a_rx[0] = 0.0;
    rtDW.a_seen[0] = false;
    rtDW.a_rx[1] = 0.0;
    rtDW.a_seen[1] = false;
    rtDW.a_rx[2] = 0.0;
    rtDW.a_seen[2] = false;
    for (i = 0; i < 6; i++) {
      rtDW.a_same[i] = 0.0;
      rtDW.a_pass[i] = (rtMinusInf);
    }

    rtDW.a_out[0] = false;
    rtDW.a_out[1] = false;
    rtDW.a_vf[0] = 0.0;
    rtDW.a_vw[0] = 0.0;
    rtDW.a_vf[1] = 0.0;
    rtDW.a_vw[1] = 0.0;
    rtDW.a_vf[2] = -9.80665;
    rtDW.a_vw[2] = 0.0;
    rtDW.a_tp = 0.0;
    rtDW.a_tp_set = false;
    rtDW.a_launched = false;
    rtDW.a_tfl = 0.0;
    rtDW.a_q[0] = 1.0;
    rtDW.a_q[1] = 0.0;
    rtDW.a_q[2] = 0.0;
    rtDW.a_q[3] = 0.0;
    rtDW.a_vE[0] = 0.0;
    rtDW.a_vE[1] = 0.0;
    rtDW.a_vE[2] = 0.0;
    rtDW.a_x[0] = h_pad;
    rtDW.a_x[1] = 0.0;
    rtDW.a_x[2] = 0.0;
    memset(&rtDW.a_P[0], 0, 9U * sizeof(real_T));
    rtDW.a_P[0] = 25.0;
    rtDW.a_bg[0] = 0.0;
    rtDW.a_P[4] = 0.01;
    rtDW.a_bg[1] = 0.0;
    rtDW.a_P[8] = 0.0;
    rtDW.a_bg[2] = 0.0;
    rtDW.a_himu = h_pad;
    rtDW.a_vimu = 0.0;
    rtDW.a_T = 0.0;
    rtDW.a_nsamp = 0.0;
    rtDW.a_dtmax = 0.0;
    rtDW.a_nlate = 0.0;
    rtDW.a_newest = (rtMinusInf);
  }

  d = (real_T)t_tick - rtDW.a_ref_tick;
  if (d >= 2.147483648E+9) {
    d -= 4.294967296E+9;
  } else if (d < -2.147483648E+9) {
    d += 4.294967296E+9;
  }

  t_now = d / 1.0E+6 + rtDW.a_ref_t;
  if (d > 0.0) {
    rtDW.a_ref_tick = t_tick;
    rtDW.a_ref_t = t_now;
  }

  in_range = (t_now <= 0.02);
  avail[0] = (rtDW.a_seen[0] && (t_now - rtDW.a_rx[0] <= 0.02));
  f = !rtDW.a_seen[0];
  f_idx_0 = f;
  start[0] = (f && in_range);
  avail[1] = (rtDW.a_seen[1] && (t_now - rtDW.a_rx[1] <= 0.02));
  f = !rtDW.a_seen[1];
  f_idx_1 = f;
  start[1] = (f && in_range);
  avail[2] = (rtDW.a_seen[2] && (t_now - rtDW.a_rx[2] <= 0.02));
  f = !rtDW.a_seen[2];
  start[2] = (f && in_range);
  for (i = 0; i < 2; i++) {
    in_range = (i == 0);
    if (in_range) {
      memcpy(&V[0], &rtDW.a_f[0], 9U * sizeof(real_T));
    } else {
      memcpy(&V[0], &rtDW.a_w[0], 9U * sizeof(real_T));
    }

    if (i == 0) {
      in_range = (norm(&V[0]) <= 300.0);
    } else {
      in_range = (norm(&V[0]) <= 35.0);
    }

    if (avail[0]) {
      use[0] = ((rtDW.a_same[i] < 20.0) && in_range);
    } else {
      use[0] = false;
    }

    if (i == 0) {
      in_range = (norm(&V[3]) <= 300.0);
    } else {
      in_range = (norm(&V[3]) <= 35.0);
    }

    if (avail[1]) {
      use[1] = ((rtDW.a_same[i + 2] < 20.0) && in_range);
    } else {
      use[1] = false;
    }

    if (i == 0) {
      in_range = (norm(&V[6]) <= 300.0);
    } else {
      in_range = (norm(&V[6]) <= 35.0);
    }

    if (avail[2]) {
      use[2] = ((rtDW.a_same[i + 4] < 20.0) && in_range);
    } else {
      use[2] = false;
    }

    for (s = 0; s < 3; s++) {
      if (s == 0) {
        o_idx_0 = 2;
        o_idx_1 = 3;
      } else if (s + 1 == 2) {
        o_idx_0 = 1;
        o_idx_1 = 3;
      } else {
        o_idx_0 = 1;
        o_idx_1 = 2;
      }

      d = 0.0;
      in_range = use[o_idx_0 - 1];
      if (in_range && use[o_idx_1 - 1]) {
        d = V[3 * s];
        V_tmp = (o_idx_0 - 1) * 3;
        V_2[0] = d - V[V_tmp];
        V_tmp_0 = (o_idx_1 - 1) * 3;
        V_1[0] = d - V[V_tmp_0];
        d = V[3 * s + 1];
        V_2[1] = d - V[V_tmp + 1];
        V_1[1] = d - V[V_tmp_0 + 1];
        d = V[3 * s + 2];
        V_2[2] = d - V[V_tmp + 2];
        V_1[2] = d - V[V_tmp_0 + 2];
        d = fmin(norm(V_2), norm(V_1));
      } else if (in_range) {
        V_tmp = (o_idx_0 - 1) * 3;
        V_2[0] = V[3 * s] - V[V_tmp];
        V_2[1] = V[3 * s + 1] - V[V_tmp + 1];
        V_2[2] = V[3 * s + 2] - V[V_tmp + 2];
        d = norm(V_2);
      } else if (use[o_idx_1 - 1]) {
        V_tmp = (o_idx_1 - 1) * 3;
        V_2[0] = V[3 * s] - V[V_tmp];
        V_2[1] = V[3 * s + 1] - V[V_tmp + 1];
        V_2[2] = V[3 * s + 2] - V[V_tmp + 2];
        d = norm(V_2);
      }

      in_range = !start[s];
      if (in_range) {
        if (use[s]) {
          if (d <= n[i]) {
            if (rtDW.a_pass[(s << 1) + i] == (rtInf)) {
              rtDW.a_pass[i + (s << 1)] = t_now;
            }
          } else {
            rtDW.a_pass[i + (s << 1)] = (rtInf);
          }
        } else {
          rtDW.a_pass[i + (s << 1)] = (rtInf);
        }
      }

      if (in_range) {
        valid[s] = (t_now - rtDW.a_pass[(s << 1) + i] >= 0.05);
      } else {
        valid[s] = false;
      }
    }

    V_tmp = combineVectorElements(valid);
    nv[i] = V_tmp;
    guard1 = false;
    guard2 = false;
    if (V_tmp == 0) {
      in_range = true;
      s = 0;
      exitg1 = false;
      while ((!exitg1) && (s < 3)) {
        if (!start[s]) {
          in_range = false;
          exitg1 = true;
        } else {
          s++;
        }
      }

      if (!in_range) {
        rtDW.a_out[i] = true;
      } else {
        guard2 = true;
      }
    } else {
      guard2 = true;
    }

    if (guard2) {
      if (rtDW.a_out[i]) {
        if (nv[i] >= (int32_T)fmin(2.0, combineVectorElements(avail))) {
          rtDW.a_out[i] = false;
          guard1 = true;
        }
      } else {
        guard1 = true;
      }
    }

    if (guard1) {
      V_tmp = nv[i];
      if (V_tmp > 0) {
        vote[0] = 0.0;
        vote[1] = 0.0;
        vote[2] = 0.0;
        for (s = 0; s < 3; s++) {
          if (valid[s]) {
            vote[0] += V[3 * s];
            vote[1] += V[3 * s + 1];
            vote[2] += V[3 * s + 2];
          }
        }

        if (i == 0) {
          rtDW.a_vf[0] = vote[0] / (real_T)V_tmp;
          rtDW.a_vf[1] = vote[1] / (real_T)V_tmp;
          rtDW.a_vf[2] = vote[2] / (real_T)V_tmp;
        } else {
          rtDW.a_vw[0] = vote[0] / (real_T)V_tmp;
          rtDW.a_vw[1] = vote[1] / (real_T)V_tmp;
          rtDW.a_vw[2] = vote[2] / (real_T)V_tmp;
        }
      }
    }
  }

  in_range = ((!rtDW.a_out[0]) && ((!rtDW.a_out[1]) && ((nv[0] > 0) && (nv[1] >
    0))));
  V[0] = 1.0;
  V[3] = rtDW.a_T;
  V[6] = 0.0;
  V[1] = 0.0;
  V[4] = 1.0;
  V[7] = -rtDW.a_T;
  for (s = 0; s < 3; s++) {
    V_tmp = 3 * s + 2;
    V[V_tmp] = i_0[s];
    V_0[3 * s] = 0.0;
    V_0[3 * s + 1] = 0.0;
    V_0[V_tmp] = 0.0;
  }

  for (s = 0; s < 3; s++) {
    d = V_0[3 * s];
    V_tmp = 3 * s + 1;
    q_idx_1 = V_0[V_tmp];
    V_tmp_0 = 3 * s + 2;
    q_idx_2 = V_0[V_tmp_0];
    for (i = 0; i < 3; i++) {
      q_idx_3 = rtDW.a_P[3 * s + i];
      d += V[3 * i] * q_idx_3;
      q_idx_1 += V[3 * i + 1] * q_idx_3;
      q_idx_2 += V[3 * i + 2] * q_idx_3;
    }

    V_0[V_tmp_0] = q_idx_2;
    V_0[V_tmp] = q_idx_1;
    V_0[3 * s] = d;
  }

  for (s = 0; s < 3; s++) {
    d = V_0[s + 3];
    q_idx_1 = V_0[s];
    q_idx_2 = V_0[s + 6];
    for (i = 0; i < 3; i++) {
      V_tmp = 3 * i + s;
      rtDW.a_P[V_tmp] = ((V[i + 3] * d + q_idx_1 * V[i]) + V[i + 6] * q_idx_2) +
        a[V_tmp] * rtDW.a_T;
    }
  }

  rtDW.a_T = 0.0;
  if (!rtDW.a_launched) {
    rtDW.a_x[0] = h_pad;
    rtDW.a_P[3] = 0.0;
    rtDW.a_P[6] = 0.0;
    rtDW.a_himu = h_pad;
    rtDW.a_vimu = 0.0;
    rtDW.a_P[0] = 0.0;
    S_tmp[0] = 0;
    S_tmp_0[0] = 0;
    vote[0] = 0.0;
    rtDW.a_P[1] = 0.0;
    S_tmp[1] = 1;
    S_tmp_0[1] = 1;
    vote[1] = 0.0;
    rtDW.a_P[2] = 0.0;
    S_tmp[2] = 0;
    S_tmp_0[2] = 0;
    vote[2] = 0.0;
    q_idx_1 = 0.0;
    for (s = 0; s < 3; s++) {
      d = ((rtDW.a_P[3 * s] * 0.0 + vote[s]) + rtDW.a_P[3 * s + 1]) + rtDW.a_P[3
        * s + 2] * 0.0;
      vote[s] = d;
      q_idx_1 += d * (real_T)S_tmp[s];
    }

    q_idx_3 = rtDW.a_x[1];
    for (s = 0; s < 3; s++) {
      d = (rtDW.a_P[s + 6] * 0.0 + rtDW.a_P[s + 3]) / (q_idx_1 + 0.0001);
      vote[s] = d;
      rtDW.a_x[s] += (0.0 - q_idx_3) * d;
    }

    memset(&V[0], 0, 9U * sizeof(real_T));
    V[0] = 1.0;
    V[4] = 1.0;
    V[8] = 1.0;
    d = vote[0];
    q_idx_1 = vote[1];
    q_idx_2 = vote[2];
    for (s = 0; s < 3; s++) {
      o_idx_0 = S_tmp_0[s];
      V_0[3 * s] = V[3 * s] - d * (real_T)o_idx_0;
      V_3[3 * s] = 0.0;
      V_tmp = 3 * s + 1;
      V_0[V_tmp] = V[V_tmp] - q_idx_1 * (real_T)o_idx_0;
      V_3[V_tmp] = 0.0;
      V_tmp = 3 * s + 2;
      V_0[V_tmp] = V[V_tmp] - q_idx_2 * (real_T)o_idx_0;
      V_3[V_tmp] = 0.0;
    }

    for (s = 0; s < 3; s++) {
      d = V_3[3 * s];
      V_tmp = 3 * s + 1;
      q_idx_1 = V_3[V_tmp];
      V_tmp_0 = 3 * s + 2;
      q_idx_2 = V_3[V_tmp_0];
      for (i = 0; i < 3; i++) {
        q_idx_3 = rtDW.a_P[3 * s + i];
        d += V_0[3 * i] * q_idx_3;
        q_idx_1 += V_0[3 * i + 1] * q_idx_3;
        q_idx_2 += V_0[3 * i + 2] * q_idx_3;
      }

      V_3[V_tmp_0] = q_idx_2;
      V_3[V_tmp] = q_idx_1;
      V_3[3 * s] = d;
    }

    memcpy(&rtDW.a_P[0], &V_3[0], 9U * sizeof(real_T));
    rtDW.a_vE[2] = -rtDW.a_x[1];
  }

  for (s = 0; s < 3; s++) {
    V[3 * s] = (rtDW.a_P[3 * s] + rtDW.a_P[s]) * 0.5;
    i = 3 * s + 1;
    V[i] = (rtDW.a_P[s + 3] + rtDW.a_P[i]) * 0.5;
    i = 3 * s + 2;
    V[i] = (rtDW.a_P[s + 6] + rtDW.a_P[i]) * 0.5;
  }

  memcpy(&rtDW.a_P[0], &V[0], 9U * sizeof(real_T));
  q_idx_3 = norm_a(rtDW.a_q);
  d = rtDW.a_q[0] / q_idx_3;
  q_idx_1 = rtDW.a_q[1] / q_idx_3;
  q_idx_2 = rtDW.a_q[2] / q_idx_3;
  q_idx_3 = rtDW.a_q[3] / q_idx_3;
  q_tmp_1 = d * d;
  q_tmp_2 = q_idx_1 * q_idx_1;
  q_tmp_3 = q_idx_2 * q_idx_2;
  q_tmp_4 = q_idx_3 * q_idx_3;
  V[0] = ((q_tmp_1 + q_tmp_2) - q_tmp_3) - q_tmp_4;
  q_tmp = q_idx_1 * q_idx_2;
  q_tmp_0 = d * q_idx_3;
  V[3] = (q_tmp + q_tmp_0) * 2.0;
  q_tmp_5 = q_idx_1 * q_idx_3;
  q_tmp_6 = d * q_idx_2;
  V[6] = (q_tmp_5 - q_tmp_6) * 2.0;
  V[1] = (q_tmp - q_tmp_0) * 2.0;
  q_tmp_1 -= q_tmp_2;
  V[4] = (q_tmp_1 + q_tmp_3) - q_tmp_4;
  q_tmp_2 = q_idx_2 * q_idx_3;
  q_tmp = d * q_idx_1;
  V[7] = (q_tmp_2 + q_tmp) * 2.0;
  V[2] = (q_tmp_5 + q_tmp_6) * 2.0;
  V[5] = (q_tmp_2 - q_tmp) * 2.0;
  V[8] = (q_tmp_1 - q_tmp_3) + q_tmp_4;
  d = 0.0;
  q_idx_1 = 0.0;
  q_idx_2 = 0.0;
  for (s = 0; s < 3; s++) {
    q_idx_3 = rtDW.a_vE[s];
    d += V[3 * s] * q_idx_3;
    q_idx_1 += V[3 * s + 1] * q_idx_3;
    q_idx_2 += V[3 * s + 2] * q_idx_3;
  }

  vote[2] = q_idx_2;
  vote[1] = q_idx_1;
  vote[0] = d;
  b = (t_now > 0.02);
  est_log[15] = 0.0;
  if (rtDW.a_tp_set) {
    est_log[15] = t_now - rtDW.a_newest;
  }

  x_est[0] = -rtDW.a_x[0];
  x_est[1] = d;
  x_est[2] = q_idx_1;
  x_est[3] = q_idx_2;
  x_est[4] = rtDW.a_q[0];
  x_est[5] = rtDW.a_q[1];
  x_est[6] = rtDW.a_q[2];
  x_est[7] = rtDW.a_q[3];
  x_est[11] = in_range;
  x_est[8] = rtDW.a_vw[0] - rtDW.a_bg[0];
  V_2[0] = ((rtDW.a_seen[0] && (!avail[0])) || (f_idx_0 && b));
  tmp[0] = (rtDW.a_same[0] >= 20.0);
  tmp[3] = (real_T)(rtDW.a_same[1] >= 20.0) * 8.0;
  x_est[9] = rtDW.a_vw[1] - rtDW.a_bg[1];
  V_2[1] = (real_T)((rtDW.a_seen[1] && (!avail[1])) || (f_idx_1 && b)) * 2.0;
  tmp[1] = (real_T)(rtDW.a_same[2] >= 20.0) * 2.0;
  tmp[4] = (real_T)(rtDW.a_same[3] >= 20.0) * 16.0;
  x_est[10] = rtDW.a_vw[2] - rtDW.a_bg[2];
  V_2[2] = (real_T)((rtDW.a_seen[2] && (!avail[2])) || (f && b)) * 4.0;
  tmp[2] = (real_T)(rtDW.a_same[4] >= 20.0) * 4.0;
  tmp[5] = (real_T)(rtDW.a_same[5] >= 20.0) * 32.0;
  est_log[0] = h_pad;
  est_log[1] = rtDW.a_himu;
  est_log[2] = rtDW.a_x[0];
  est_log[3] = 0.0;
  est_log[4] = 0.0;
  est_log[5] = norm(vote) / interp1(fmin(fmax(rtDW.a_x[0], 0.0), 86000.0));
  est_log[6] = nv[0];
  est_log[7] = nv[1];
  est_log[8] = 0.0;
  est_log[9] = in_range;
  est_log[10] = rtDW.a_launched;
  est_log[11] = rtDW.a_tfl;
  est_log[12] = norm(rtDW.a_bg);
  est_log[13] = rtDW.a_P[4];
  est_log[14] = rtDW.a_nsamp;
  est_log[16] = sum(V_2);
  est_log[17] = sum_m(tmp);
  est_log[18] = rtDW.a_dtmax;
  est_log[19] = rtDW.a_nlate;
  rtDW.a_nsamp = 0.0;
  rtDW.a_dtmax = 0.0;
}

/* Function for MATLAB Function: '<S1>/core' */
static real_T interp1_f(real_T varargin_3)
{
  real_T tmp[87];
  real_T Vq;
  real_T r;
  int32_T n;
  static const real_T y[87] = { 1.225012266, 1.111652282, 1.006497719,
    0.909127603, 0.819133268, 0.736118278, 0.659698353, 0.589501291, 0.525166887,
    0.466346852, 0.412704735, 0.36392225, 0.310831245, 0.265485452, 0.226754955,
    0.19367468, 0.165420339, 0.141287898, 0.120676033, 0.103071141, 0.088035767,
    0.074874305, 0.063727786, 0.054280556, 0.046267527, 0.039465894, 0.033688251,
    0.028776835, 0.024598743, 0.021041922, 0.018011829, 0.015428635, 0.013225161,
    0.011262099, 0.009608969, 0.008213977, 0.00703445, 0.006035151, 0.005186921,
    0.004465574, 0.003851007, 0.003326477, 0.00287801, 0.00249392, 0.002164415,
    0.001881275, 0.001637585, 0.001427595, 0.001258303, 0.001109086, 0.000977564,
    0.000861629, 0.000766886, 0.000681726, 0.000605266, 0.000536696, 0.000475273,
    0.000420319, 0.000371213, 0.000327388, 0.000288325, 0.000253553, 0.000222643,
    0.000195202, 0.000170876, 0.000149343, 0.000130309, 0.00011351, 9.87E-5,
    8.57E-5, 7.42E-5, 6.43E-5, 5.53E-5, 4.75E-5, 4.07E-5, 3.49E-5, 2.98E-5,
    2.55E-5, 2.17E-5, 1.85E-5, 1.57E-5, 1.33E-5, 1.13E-5, 9.55E-6, 8.06E-6,
    6.79E-6, 5.71E-6 };

  Vq = (rtNaN);
  if ((!rtIsNaN(varargin_3)) && ((!(varargin_3 > 86000.0)) && (!(varargin_3 <
         0.0)))) {
    for (n = 0; n < 87; n++) {
      tmp[n] = 1000.0 * (real_T)n;
    }

    n = bsearch(tmp, varargin_3) - 1;
    r = 1000.0 * (real_T)n;
    r = (varargin_3 - r) / ((real_T)(n + 1) * 1000.0 - r);
    if (r == 0.0) {
      Vq = y[n];
    } else if (r == 1.0) {
      Vq = y[n + 1];
    } else if (y[n + 1] == y[n]) {
      Vq = y[n];
    } else {
      Vq = (1.0 - r) * y[n] + y[n + 1] * r;
    }
  }

  return Vq;
}

/* Function for MATLAB Function: '<S1>/core' */
static void rollFDIR(const real_T x[12], real_T delta_prev, boolean_T enable,
                     real_T *a_scale, real_T fdir_log[5])
{
  real_T Cla_c;
  real_T V;
  real_T a_model;
  real_T alt;
  real_T kr;
  boolean_T rearm;
  if (!enable) {
    rtDW.n = 0.0;
    rtDW.u_sum = 0.0;
    rtDW.have_prev = false;
    rtDW.num = 0.05;
    rtDW.den = 0.05;
    rtDW.k_hat = 1.0;
    rtDW.mode = 1.0;
    rtDW.timer = 0.0;
    rtDW.sat_t = 0.0;
    rtDW.sat_off = 0.0;
    rtDW.t_gap = 1.0E+9;
    rtDW.t_upd = 0.0;
    rtDW.probe = false;
    rtDW.rp_t = 0.0;
    *a_scale = 1.0;
    fdir_log[0] = 1.0;
    fdir_log[1] = 1.0;
    fdir_log[2] = 0.0;
    fdir_log[3] = 0.0;
    fdir_log[4] = 0.0;
  } else {
    alt = fmin(fmax(-x[0], 0.0), 86000.0);
    V = fmax(sqrt((x[1] * x[1] + x[2] * x[2]) + x[3] * x[3]), 1.0);
    Cla_c = V / interp1(alt);
    if (Cla_c <= 1.0) {
      Cla_c = 17.575563093622794 / ((sqrt(1.0 - Cla_c * Cla_c) *
        1.310719131614654 + 1.8) * 2.3732919254658382);
    } else if (Cla_c <= 1.7370144450514313) {
      Cla_c = 0.70408234644905543 / (1.0 / tan(acos(1.0 / Cla_c)));
      Cla_c = 13.898028450485839 / (((2.26 * Cla_c + 0.38) - Cla_c * Cla_c *
        0.86) * Cla_c + 3.1415926535897931);
    } else {
      Cla_c = 4.0 / sqrt(Cla_c * Cla_c - 1.0);
    }

    a_model = 0.5 * interp1_f(alt) * (V * V) * (-0.1892 * Cla_c) *
      0.0017798550000000001 / 0.53598035;
    if (fabs(a_model) < 1.0) {
      a_model = -1.0;
    }

    if (rtDW.n == 0.0) {
      rtDW.p_start = x[10];
    }

    rtDW.t_gap += 0.001;
    rtDW.t_upd += 0.001;
    rtDW.rp_t = fmax(rtDW.rp_t - 0.001, 0.0);
    rtDW.u_sum += a_model * delta_prev;
    rtDW.n++;
    alt = 0.0;
    V = rtDW.pdot_prev;
    Cla_c = rtDW.u_prev;
    if (rtDW.n >= 20.0) {
      V = (x[10] - rtDW.p_start) / 0.02;
      Cla_c = rtDW.u_sum / 20.0;
      if (rtDW.have_prev) {
        alt = Cla_c - rtDW.u_prev;
        if (fabs(alt) > 0.05) {
          rtDW.num = (V - rtDW.pdot_prev) * alt + 0.98 * rtDW.num;
          rtDW.den = 0.98 * rtDW.den + alt * alt;
          rtDW.k_hat = rtDW.num / rtDW.den;
          rtDW.t_upd = 0.0;
        }
      }

      rtDW.pdot_prev = V;
      rtDW.u_prev = Cla_c;
      rtDW.have_prev = true;
      rtDW.n = 0.0;
      rtDW.u_sum = 0.0;
    }

    rtDW.probe = (((!rtDW.probe) || (!(rtDW.mode * rtDW.k_hat > 0.15))) &&
                  rtDW.probe);
    kr = -0.2;
    if (rtDW.probe) {
      kr = -0.15;
    }

    if (!(rtDW.mode == 0.0)) {
      if (rtDW.mode == 1.0) {
        if (rtDW.k_hat < kr) {
          rtDW.timer += 0.001;
        } else {
          rtDW.timer = 0.0;
        }

        if (rtDW.timer >= 0.1) {
          rtDW.timer = 0.0;
          rtDW.rp_t = 0.0;
          rtDW.probe = false;
          rtDW.mode = -1.0;
          rtDW.num = rtDW.k_hat * 0.05;
          rtDW.den = 0.05;
        }
      } else {
        if (rtDW.k_hat > -kr) {
          rtDW.timer += 0.001;
        } else {
          rtDW.timer = 0.0;
        }

        if (rtDW.timer >= 0.1) {
          rtDW.rp_t = 0.0;
          rtDW.mode = 1.0;
          rtDW.timer = 0.0;
          rtDW.probe = false;
          rtDW.num = rtDW.k_hat * 0.05;
          rtDW.den = 0.05;
        }
      }
    }

    rearm = (rtDW.rp_t > 0.0);
    if ((rtDW.mode != 0.0) && (fabs(delta_prev) >= 0.17453292419943295) &&
        (rtDW.mode * a_model * delta_prev * x[10] < 0.0) && ((rtDW.t_gap >= 0.5)
         || rearm)) {
      if (rtDW.sat_t == 0.0) {
        rtDW.sat_p0 = fabs(x[10]);
      }

      rtDW.sat_t += 0.001;
      rtDW.sat_off = 0.0;
      a_model = fabs(x[10]) - rtDW.sat_p0;
      if (((rtDW.sat_t >= 0.3) && (a_model > 0.5)) || (((rtDW.mode * rtDW.k_hat <
             0.15) || (rtDW.t_upd >= 0.5) || rearm) && (rtDW.sat_t >= 0.1) &&
           (a_model > 0.05))) {
        rtDW.mode = -rtDW.mode;
        rtDW.timer = 0.0;
        rtDW.sat_t = 0.0;
        rtDW.t_gap = 0.0;
        rtDW.probe = true;
        rtDW.rp_t = 0.0;
        rtDW.num = 0.0;
        rtDW.den = 0.05;
        rtDW.k_hat = 0.0;
      }
    } else if (rtDW.sat_t > 0.0) {
      rtDW.sat_off += 0.001;
      if (rtDW.sat_off >= 0.1) {
        rtDW.sat_t = 0.0;
        rtDW.sat_off = 0.0;
      }
    }

    *a_scale = rtDW.mode;
    fdir_log[0] = rtDW.k_hat;
    fdir_log[1] = rtDW.mode;
    fdir_log[2] = V;
    fdir_log[3] = Cla_c;
    fdir_log[4] = alt;
  }
}

real_T rt_powd_snf(real_T u0, real_T u1)
{
  real_T y;
  if (rtIsNaN(u0) || rtIsNaN(u1)) {
    y = (rtNaN);
  } else {
    real_T tmp;
    real_T tmp_0;
    tmp = fabs(u0);
    tmp_0 = fabs(u1);
    if (rtIsInf(u1)) {
      if (tmp == 1.0) {
        y = 1.0;
      } else if (tmp > 1.0) {
        if (u1 > 0.0) {
          y = (rtInf);
        } else {
          y = 0.0;
        }
      } else if (u1 > 0.0) {
        y = 0.0;
      } else {
        y = (rtInf);
      }
    } else if (tmp_0 == 0.0) {
      y = 1.0;
    } else if (tmp_0 == 1.0) {
      if (u1 > 0.0) {
        y = u0;
      } else {
        y = 1.0 / u0;
      }
    } else if (u1 == 2.0) {
      y = u0 * u0;
    } else if ((u1 == 0.5) && (u0 >= 0.0)) {
      y = sqrt(u0);
    } else if ((u0 < 0.0) && (u1 > floor(u1))) {
      y = (rtNaN);
    } else {
      y = pow(u0, u1);
    }
  }

  return y;
}

real_T rt_roundd_snf(real_T u)
{
  real_T y;
  if (fabs(u) < 4.503599627370496E+15) {
    if (u >= 0.5) {
      y = floor(u + 0.5);
    } else if (u > -0.5) {
      y = u * 0.0;
    } else {
      y = ceil(u - 0.5);
    }
  } else {
    y = u;
  }

  return y;
}

/* Function for MATLAB Function: '<S1>/core' */
static void quatTools(const real_T a[3], real_T out[4])
{
  real_T cphi;
  real_T cth;
  real_T h_idx_0;
  real_T h_idx_1;
  real_T h_idx_2;
  real_T out_tmp;
  real_T out_tmp_0;
  real_T sth;
  h_idx_0 = a[0] / 2.0;
  h_idx_1 = a[1] / 2.0;
  h_idx_2 = a[2] / 2.0;
  cphi = cos(h_idx_0);
  h_idx_0 = sin(h_idx_0);
  cth = cos(h_idx_1);
  sth = sin(h_idx_1);
  h_idx_1 = cos(h_idx_2);
  h_idx_2 = sin(h_idx_2);
  out_tmp = cphi * cth;
  out_tmp_0 = h_idx_0 * sth;
  out[0] = out_tmp * h_idx_1 + out_tmp_0 * h_idx_2;
  cphi *= sth;
  h_idx_0 *= cth;
  out[1] = h_idx_0 * h_idx_1 - cphi * h_idx_2;
  out[2] = cphi * h_idx_1 + h_idx_0 * h_idx_2;
  out[3] = out_tmp * h_idx_2 - out_tmp_0 * h_idx_1;
}

/* Function for MATLAB Function: '<S1>/core' */
static void diag(const real_T v[3], real_T d[9])
{
  memset(&d[0], 0, 9U * sizeof(real_T));
  d[0] = v[0];
  d[4] = v[1];
  d[8] = v[2];
}

/* Function for MATLAB Function: '<S1>/core' */
static boolean_T all(const boolean_T x[3])
{
  int32_T k;
  boolean_T exitg1;
  boolean_T y;
  y = true;
  k = 0;
  exitg1 = false;
  while ((!exitg1) && (k < 3)) {
    if (!x[k]) {
      y = false;
      exitg1 = true;
    } else {
      k++;
    }
  }

  return y;
}

/* Function for MATLAB Function: '<S1>/core' */
static void median(const real_T x[9], real_T y[3])
{
  real_T xv[3];
  int32_T j;
  for (j = 0; j < 3; j++) {
    int32_T k;
    xv[0] = x[j];
    xv[1] = x[j + 3];
    xv[2] = x[j + 6];
    k = 0;
    int32_T exitg1;
    do {
      exitg1 = 0;
      if (k < 3) {
        if (rtIsNaN(xv[k])) {
          y[j] = (rtNaN);
          exitg1 = 1;
        } else {
          k++;
        }
      } else {
        if (xv[0] < xv[1]) {
          if (xv[1] < xv[2]) {
            k = 1;
          } else if (xv[0] < xv[2]) {
            k = 2;
          } else {
            k = 0;
          }
        } else if (xv[0] < xv[2]) {
          k = 0;
        } else if (xv[1] < xv[2]) {
          k = 2;
        } else {
          k = 1;
        }

        y[j] = xv[k];
        exitg1 = 1;
      }
    } while (exitg1 == 0);
  }
}

/* Function for MATLAB Function: '<S1>/core' */
static real_T maximum(const real_T x[3])
{
  real_T ex;
  int32_T idx;
  int32_T k;
  if (!rtIsNaN(x[0])) {
    idx = 1;
  } else {
    boolean_T exitg1;
    idx = 0;
    k = 2;
    exitg1 = false;
    while ((!exitg1) && (k < 4)) {
      if (!rtIsNaN(x[k - 1])) {
        idx = k;
        exitg1 = true;
      } else {
        k++;
      }
    }
  }

  if (idx == 0) {
    ex = x[0];
  } else {
    ex = x[idx - 1];
    for (k = idx + 1; k < 4; k++) {
      real_T x_0;
      x_0 = x[k - 1];
      if (ex < x_0) {
        ex = x_0;
      }
    }
  }

  return ex;
}

/* Function for MATLAB Function: '<S1>/core' */
static void quatTools_i(const real_T a[4], const real_T b[3], real_T out[4])
{
  real_T b_a_0[16];
  real_T n_0[16];
  real_T b_a;
  real_T b_a_tmp;
  real_T n;
  real_T n_tmp;
  real_T n_tmp_0;
  real_T n_tmp_1;
  real_T n_tmp_2;
  real_T n_tmp_3;
  int32_T i;
  int32_T out_tmp;
  static const int8_T b_b[16] = { 1, 0, 0, 0, 0, 1, 0, 0, 0, 0, 1, 0, 0, 0, 0, 1
  };

  n = norm(b);
  if (n < 1.0E-12) {
    n_0[0] = 0.0;
    n = 0.5 * -b[0];
    n_0[4] = n;
    b_a = 0.5 * -b[1];
    n_0[8] = b_a;
    b_a_tmp = 0.5 * -b[2];
    n_0[12] = b_a_tmp;
    n_tmp_3 = 0.5 * b[0];
    n_0[1] = n_tmp_3;
    n_0[5] = 0.0;
    n_tmp = 0.5 * b[2];
    n_0[9] = n_tmp;
    n_0[13] = b_a;
    b_a = 0.5 * b[1];
    n_0[2] = b_a;
    n_0[6] = b_a_tmp;
    n_0[10] = 0.0;
    n_0[14] = n_tmp_3;
    n_0[3] = n_tmp;
    n_0[7] = b_a;
    n_0[11] = n;
    n_0[15] = 0.0;
    for (i = 0; i < 4; i++) {
      out[i] = (((n_0[i + 4] * a[1] + n_0[i] * a[0]) + n_0[i + 8] * a[2]) +
                n_0[i + 12] * a[3]) + a[i];
    }
  } else {
    b_a_tmp = n / 2.0;
    b_a = cos(b_a_tmp);
    n = sin(b_a_tmp) / n;
    b_a_tmp = n * 0.0;
    n_0[0] = b_a_tmp;
    n_tmp_3 = n * -b[0];
    n_0[4] = n_tmp_3;
    n_tmp = n * -b[1];
    n_0[8] = n_tmp;
    n_tmp_0 = n * -b[2];
    n_0[12] = n_tmp_0;
    n_tmp_1 = n * b[0];
    n_0[1] = n_tmp_1;
    n_0[5] = b_a_tmp;
    n_tmp_2 = n * b[2];
    n_0[9] = n_tmp_2;
    n_0[13] = n_tmp;
    n_tmp = n * b[1];
    n_0[2] = n_tmp;
    n_0[6] = n_tmp_0;
    n_0[10] = b_a_tmp;
    n_0[14] = n_tmp_1;
    n_0[3] = n_tmp_2;
    n_0[7] = n_tmp;
    n_0[11] = n_tmp_3;
    n_0[15] = b_a_tmp;
    for (i = 0; i < 16; i++) {
      b_a_0[i] = b_a * (real_T)b_b[i] + n_0[i];
    }

    b_a = 0.0;
    b_a_tmp = 0.0;
    n_tmp_3 = 0.0;
    n_tmp = 0.0;
    for (i = 0; i < 4; i++) {
      n = a[i];
      out_tmp = i << 2;
      b_a += b_a_0[out_tmp] * n;
      b_a_tmp += b_a_0[out_tmp + 1] * n;
      n_tmp_3 += b_a_0[out_tmp + 2] * n;
      n_tmp += b_a_0[out_tmp + 3] * n;
    }

    out[3] = n_tmp;
    out[2] = n_tmp_3;
    out[1] = b_a_tmp;
    out[0] = b_a;
  }

  n = norm_a(out);
  out[0] /= n;
  out[1] /= n;
  out[2] /= n;
  out[3] /= n;
}

/* Function for MATLAB Function: '<S1>/core' */
static void stateEstimator(const real_T y[21], const sQxmf0FPHlFx8sjjJ1n9OC *b_c,
  real_T id, uint32_T t_tick, real_T h_pad)
{
  real_T V[9];
  real_T tmp[4];
  real_T V_0[3];
  real_T b_c_0[3];
  real_T vote[3];
  real_T dev_lim[2];
  real_T d;
  real_T q_idx_0;
  real_T q_idx_1;
  real_T q_idx_3;
  real_T q_tmp;
  real_T q_tmp_0;
  real_T q_tmp_1;
  real_T q_tmp_2;
  real_T q_tmp_3;
  real_T q_tmp_4;
  real_T q_tmp_5;
  real_T q_tmp_6;
  real_T t_now;
  int32_T a_same_tmp;
  int32_T i;
  int32_T y_tmp;
  int32_T y_tmp_0;
  int8_T o_idx_0;
  int8_T o_idx_1;
  boolean_T avail[3];
  boolean_T start[3];
  boolean_T use[3];
  boolean_T valid[3];
  boolean_T guard1;
  boolean_T in_range;
  if (!rtDW.a_ref_tick_not_empty) {
    rtDW.a_ref_tick = t_tick;
    rtDW.a_ref_tick_not_empty = true;
    rtDW.a_ref_t = 0.0;
    memset(&rtDW.a_f[0], 0, 9U * sizeof(real_T));
    memset(&rtDW.a_w[0], 0, 9U * sizeof(real_T));
    rtDW.a_rx[0] = 0.0;
    rtDW.a_seen[0] = false;
    rtDW.a_rx[1] = 0.0;
    rtDW.a_seen[1] = false;
    rtDW.a_rx[2] = 0.0;
    rtDW.a_seen[2] = false;
    for (i = 0; i < 6; i++) {
      rtDW.a_same[i] = 0.0;
      rtDW.a_pass[i] = (rtMinusInf);
    }

    rtDW.a_out[0] = false;
    rtDW.a_out[1] = false;
    rtDW.a_vf[0] = 0.0;
    rtDW.a_vf[1] = 0.0;
    rtDW.a_vf[2] = -b_c->g;
    rtDW.a_tp = 0.0;
    rtDW.a_tp_set = false;
    rtDW.a_launched = false;
    rtDW.a_tfl = 0.0;
    quatTools(b_c->ang_B_init, rtDW.a_q);
    rtDW.a_vw[0] = 0.0;
    rtDW.a_vE[0] = 0.0;
    rtDW.a_vw[1] = 0.0;
    rtDW.a_vE[1] = 0.0;
    rtDW.a_vw[2] = 0.0;
    rtDW.a_vE[2] = 0.0;
    rtDW.a_x[0] = h_pad;
    rtDW.a_x[1] = 0.0;
    rtDW.a_x[2] = 0.0;
    b_c_0[0] = b_c->s_P0[0];
    b_c_0[1] = b_c->s_P0[1];
    b_c_0[2] = 0.0;
    diag(b_c_0, rtDW.a_P);
    if (b_c->estimator == 1.0) {
      rtDW.a_P[8] = b_c->kf_P0_b;
    }

    rtDW.a_bg[0] = 0.0;
    rtDW.a_bg[1] = 0.0;
    rtDW.a_bg[2] = 0.0;
    rtDW.a_himu = h_pad;
    rtDW.a_vimu = 0.0;
    rtDW.a_T = 0.0;
    rtDW.a_nsamp = 0.0;
    rtDW.a_dtmax = 0.0;
    rtDW.a_nlate = 0.0;
    rtDW.a_newest = (rtMinusInf);
  }

  d = (real_T)t_tick - rtDW.a_ref_tick;
  if (d >= 2.147483648E+9) {
    d -= 4.294967296E+9;
  } else if (d < -2.147483648E+9) {
    d += 4.294967296E+9;
  }

  t_now = d / b_c->t_tick_hz + rtDW.a_ref_t;
  if (d > 0.0) {
    rtDW.a_ref_tick = t_tick;
    rtDW.a_ref_t = t_now;
  }

  i = (int32_T)fmin(fmax(rt_roundd_snf(id), 1.0), 3.0) - 1;
  if (rtDW.a_seen[i]) {
    avail[0] = (y[7 * i] == rtDW.a_f[3 * i]);
    y_tmp = 3 * i + 1;
    avail[1] = (y[7 * i + 1] == rtDW.a_f[y_tmp]);
    y_tmp_0 = 3 * i + 2;
    avail[2] = (y[7 * i + 2] == rtDW.a_f[y_tmp_0]);
    if (all(avail)) {
      a_same_tmp = i << 1;
      rtDW.a_same[a_same_tmp]++;
    } else {
      rtDW.a_same[i << 1] = 0.0;
    }

    avail[0] = (y[7 * i + 3] == rtDW.a_w[3 * i]);
    avail[1] = (y[7 * i + 4] == rtDW.a_w[y_tmp]);
    avail[2] = (y[7 * i + 5] == rtDW.a_w[y_tmp_0]);
    if (all(avail)) {
      a_same_tmp = (i << 1) + 1;
      rtDW.a_same[a_same_tmp]++;
    } else {
      rtDW.a_same[(i << 1) + 1] = 0.0;
    }
  }

  rtDW.a_seen[i] = true;
  rtDW.a_rx[i] = t_now;
  rtDW.a_nsamp++;
  in_range = (t_now <= b_c->chk_missing_imu);
  rtDW.a_f[3 * i] = y[7 * i];
  rtDW.a_w[3 * i] = y[7 * i + 3];
  avail[0] = (rtDW.a_seen[0] && (t_now - rtDW.a_rx[0] <= b_c->chk_missing_imu));
  start[0] = ((!rtDW.a_seen[0]) && in_range);
  y_tmp = 3 * i + 1;
  rtDW.a_f[y_tmp] = y[7 * i + 1];
  rtDW.a_w[y_tmp] = y[7 * i + 4];
  avail[1] = (rtDW.a_seen[1] && (t_now - rtDW.a_rx[1] <= b_c->chk_missing_imu));
  start[1] = ((!rtDW.a_seen[1]) && in_range);
  y_tmp = 3 * i + 2;
  rtDW.a_f[y_tmp] = y[7 * i + 2];
  rtDW.a_w[y_tmp] = y[7 * i + 5];
  avail[2] = (rtDW.a_seen[2] && (t_now - rtDW.a_rx[2] <= b_c->chk_missing_imu));
  start[2] = ((!rtDW.a_seen[2]) && in_range);
  dev_lim[0] = b_c->chk_dev_f;
  dev_lim[1] = b_c->chk_dev_w;
  for (i = 0; i < 2; i++) {
    in_range = (i == 0);
    if (in_range) {
      memcpy(&V[0], &rtDW.a_f[0], 9U * sizeof(real_T));
    } else {
      memcpy(&V[0], &rtDW.a_w[0], 9U * sizeof(real_T));
    }

    if (i == 0) {
      in_range = (norm(&V[0]) <= b_c->chk_max_f);
    } else {
      in_range = (norm(&V[0]) <= b_c->chk_max_w);
    }

    if (avail[0]) {
      use[0] = ((rtDW.a_same[i] < b_c->chk_stuck_imu) && in_range);
    } else {
      use[0] = false;
    }

    if (i == 0) {
      in_range = (norm(&V[3]) <= b_c->chk_max_f);
    } else {
      in_range = (norm(&V[3]) <= b_c->chk_max_w);
    }

    if (avail[1]) {
      use[1] = ((rtDW.a_same[i + 2] < b_c->chk_stuck_imu) && in_range);
    } else {
      use[1] = false;
    }

    if (i == 0) {
      in_range = (norm(&V[6]) <= b_c->chk_max_f);
    } else {
      in_range = (norm(&V[6]) <= b_c->chk_max_w);
    }

    if (avail[2]) {
      use[2] = ((rtDW.a_same[i + 4] < b_c->chk_stuck_imu) && in_range);
    } else {
      use[2] = false;
    }

    for (y_tmp = 0; y_tmp < 3; y_tmp++) {
      if (y_tmp == 0) {
        o_idx_0 = 2;
        o_idx_1 = 3;
      } else if (y_tmp + 1 == 2) {
        o_idx_0 = 1;
        o_idx_1 = 3;
      } else {
        o_idx_0 = 1;
        o_idx_1 = 2;
      }

      d = 0.0;
      in_range = use[o_idx_0 - 1];
      if (in_range && use[o_idx_1 - 1]) {
        d = V[3 * y_tmp];
        y_tmp_0 = (o_idx_0 - 1) * 3;
        b_c_0[0] = d - V[y_tmp_0];
        a_same_tmp = (o_idx_1 - 1) * 3;
        V_0[0] = d - V[a_same_tmp];
        d = V[3 * y_tmp + 1];
        b_c_0[1] = d - V[y_tmp_0 + 1];
        V_0[1] = d - V[a_same_tmp + 1];
        d = V[3 * y_tmp + 2];
        b_c_0[2] = d - V[y_tmp_0 + 2];
        V_0[2] = d - V[a_same_tmp + 2];
        d = fmin(norm(b_c_0), norm(V_0));
      } else if (in_range) {
        y_tmp_0 = (o_idx_0 - 1) * 3;
        b_c_0[0] = V[3 * y_tmp] - V[y_tmp_0];
        b_c_0[1] = V[3 * y_tmp + 1] - V[y_tmp_0 + 1];
        b_c_0[2] = V[3 * y_tmp + 2] - V[y_tmp_0 + 2];
        d = norm(b_c_0);
      } else if (use[o_idx_1 - 1]) {
        y_tmp_0 = (o_idx_1 - 1) * 3;
        b_c_0[0] = V[3 * y_tmp] - V[y_tmp_0];
        b_c_0[1] = V[3 * y_tmp + 1] - V[y_tmp_0 + 1];
        b_c_0[2] = V[3 * y_tmp + 2] - V[y_tmp_0 + 2];
        d = norm(b_c_0);
      }

      in_range = !start[y_tmp];
      if (in_range) {
        if (use[y_tmp]) {
          if (d <= dev_lim[i]) {
            if (rtDW.a_pass[(y_tmp << 1) + i] == (rtInf)) {
              rtDW.a_pass[i + (y_tmp << 1)] = t_now;
            }
          } else {
            rtDW.a_pass[i + (y_tmp << 1)] = (rtInf);
          }
        } else {
          rtDW.a_pass[i + (y_tmp << 1)] = (rtInf);
        }
      }

      if (in_range) {
        valid[y_tmp] = (t_now - rtDW.a_pass[(y_tmp << 1) + i] >= b_c->
                        chk_rejoin[i]);
      } else {
        valid[y_tmp] = false;
      }
    }

    y_tmp_0 = combineVectorElements(valid);
    if ((y_tmp_0 == 0) && (!all(start))) {
      rtDW.a_out[i] = true;
    } else {
      guard1 = false;
      if (rtDW.a_out[i]) {
        if (y_tmp_0 >= (int32_T)fmin(2.0, combineVectorElements(avail))) {
          rtDW.a_out[i] = false;
          guard1 = true;
        }
      } else {
        guard1 = true;
      }

      if (guard1) {
        if (y_tmp_0 > 0) {
          if (b_c->vote_median && (y_tmp_0 == 3)) {
            median(V, vote);
          } else {
            vote[0] = 0.0;
            vote[1] = 0.0;
            vote[2] = 0.0;
            for (y_tmp = 0; y_tmp < 3; y_tmp++) {
              if (valid[y_tmp]) {
                vote[0] += V[3 * y_tmp];
                vote[1] += V[3 * y_tmp + 1];
                vote[2] += V[3 * y_tmp + 2];
              }
            }

            vote[0] /= (real_T)y_tmp_0;
            vote[1] /= (real_T)y_tmp_0;
            vote[2] /= (real_T)y_tmp_0;
          }

          if (i == 0) {
            rtDW.a_vf[0] = vote[0];
            rtDW.a_vf[1] = vote[1];
            rtDW.a_vf[2] = vote[2];
          } else {
            rtDW.a_vw[0] = vote[0];
            rtDW.a_vw[1] = vote[1];
            rtDW.a_vw[2] = vote[2];
          }
        }
      }
    }
  }

  vote[0] = fabs(rtDW.a_vw[0]);
  vote[1] = fabs(rtDW.a_vw[1]);
  vote[2] = fabs(rtDW.a_vw[2]);
  if (maximum(vote) < b_c->kf_pad_still_w) {
    in_range = (fabs(norm(rtDW.a_vf) - b_c->g) < b_c->kf_pad_still_f);
  } else {
    in_range = false;
  }

  d = 0.0;
  if (!rtDW.a_tp_set) {
    rtDW.a_tp = t_now;
    rtDW.a_tp_set = true;
  } else if (t_now > rtDW.a_tp) {
    d = t_now - rtDW.a_tp;
    rtDW.a_tp = t_now;
  } else {
    rtDW.a_nlate++;
  }

  rtDW.a_newest = fmax(rtDW.a_newest, t_now);
  rtDW.a_dtmax = fmax(rtDW.a_dtmax, d);
  if (!rtDW.a_launched) {
    rtDW.a_launched = (norm(rtDW.a_vf) > b_c->launch_accel);
  }

  if (d > 0.0) {
    if (rtDW.a_launched) {
      rtDW.a_tfl += d;
    }

    if ((!rtDW.a_launched) && in_range) {
      t_now = fmin(d / b_c->s_bias_tau, 1.0);
      rtDW.a_bg[0] += (rtDW.a_vw[0] - rtDW.a_bg[0]) * t_now;
      rtDW.a_bg[1] += (rtDW.a_vw[1] - rtDW.a_bg[1]) * t_now;
      rtDW.a_bg[2] += (rtDW.a_vw[2] - rtDW.a_bg[2]) * t_now;
    }

    if (rtDW.a_launched) {
      vote[0] = (rtDW.a_vw[0] - rtDW.a_bg[0]) * d;
      vote[1] = (rtDW.a_vw[1] - rtDW.a_bg[1]) * d;
      vote[2] = (rtDW.a_vw[2] - rtDW.a_bg[2]) * d;
      for (i = 0; i < 4; i++) {
        tmp[i] = rtDW.a_q[i];
      }

      quatTools_i(tmp, vote, rtDW.a_q);
    }

    q_idx_3 = norm_a(rtDW.a_q);
    q_idx_0 = rtDW.a_q[0] / q_idx_3;
    q_idx_1 = rtDW.a_q[1] / q_idx_3;
    t_now = rtDW.a_q[2] / q_idx_3;
    q_idx_3 = rtDW.a_q[3] / q_idx_3;
    q_tmp_1 = q_idx_0 * q_idx_0;
    q_tmp_2 = q_idx_1 * q_idx_1;
    q_tmp_3 = t_now * t_now;
    q_tmp_4 = q_idx_3 * q_idx_3;
    V[0] = ((q_tmp_1 + q_tmp_2) - q_tmp_3) - q_tmp_4;
    q_tmp = q_idx_1 * t_now;
    q_tmp_0 = q_idx_0 * q_idx_3;
    V[1] = (q_tmp + q_tmp_0) * 2.0;
    q_tmp_5 = q_idx_1 * q_idx_3;
    q_tmp_6 = q_idx_0 * t_now;
    V[2] = (q_tmp_5 - q_tmp_6) * 2.0;
    V[3] = (q_tmp - q_tmp_0) * 2.0;
    q_tmp_1 -= q_tmp_2;
    V[4] = (q_tmp_1 + q_tmp_3) - q_tmp_4;
    q_tmp_2 = t_now * q_idx_3;
    q_tmp = q_idx_0 * q_idx_1;
    V[5] = (q_tmp_2 + q_tmp) * 2.0;
    V[6] = (q_tmp_5 + q_tmp_6) * 2.0;
    V[7] = (q_tmp_2 - q_tmp) * 2.0;
    V[8] = (q_tmp_1 - q_tmp_3) + q_tmp_4;
    q_idx_0 = 0.0;
    q_idx_1 = 0.0;
    t_now = 0.0;
    for (y_tmp = 0; y_tmp < 3; y_tmp++) {
      q_idx_3 = rtDW.a_vf[y_tmp];
      q_idx_0 += V[3 * y_tmp] * q_idx_3;
      q_idx_1 += V[3 * y_tmp + 1] * q_idx_3;
      t_now += V[3 * y_tmp + 2] * q_idx_3;
    }

    vote[2] = t_now + b_c->g;
    t_now = 0.0;
    if (rtDW.a_launched) {
      rtDW.a_vE[0] += q_idx_0 * d;
      rtDW.a_vE[1] += q_idx_1 * d;
      t_now = -vote[2];
    }

    if (b_c->estimator == 1.0) {
      t_now = -vote[2];
    }

    V[0] = 1.0;
    V[3] = d;
    V[6] = 0.0;
    V[1] = 0.0;
    V[4] = 1.0;
    V[7] = -d;
    V[2] = 0.0;
    q_idx_0 = 0.0;
    V[5] = 0.0;
    q_idx_1 = 0.0;
    V[8] = 1.0;
    q_tmp_1 = 0.0;
    for (y_tmp = 0; y_tmp < 3; y_tmp++) {
      q_idx_3 = rtDW.a_x[y_tmp];
      q_idx_0 += V[3 * y_tmp] * q_idx_3;
      q_idx_1 += V[3 * y_tmp + 1] * q_idx_3;
      q_tmp_1 += V[3 * y_tmp + 2] * q_idx_3;
    }

    rtDW.a_x[0] = q_idx_0;
    rtDW.a_x[1] = t_now * d + q_idx_1;
    rtDW.a_x[2] = q_tmp_1;
    rtDW.a_T += d;
    rtDW.a_vE[2] = -rtDW.a_x[1];
    if (rtDW.a_launched) {
      rtDW.a_vimu -= vote[2] * d;
      rtDW.a_himu += rtDW.a_vimu * d;
    }
  }
}

/* Model step function */
void canard_call(void)
{
  real_T y[21];
  real_T x_ctl[12];
  real_T I2_prev;
  real_T Ki;
  real_T V;
  real_T delta;
  real_T q_idx_1;
  real_T q_idx_2;
  real_T q_idx_3;
  real_T qbar_s;
  real_T s_q;
  real_T s_q_tmp;
  int32_T i;
  boolean_T en;
  static const int8_T p[6] = { 1, 1, 1, 0, 1, 1 };

  static const real_T n[11] = { 25.0, 0.01, 0.01, 0.01, 1.0E-6, 1.0E-6, 1.0E-6,
    1.0E-6, 0.01, 0.01, 0.01 };

  static const real_T l[11] = { 0.01, 0.04, 0.04, 0.04, 1.0E-6, 1.0E-6, 1.0E-6,
    1.0E-6, 25.0, 25.0, 25.0 };

  static const real_T j[87] = { 1.225012266, 1.111652282, 1.006497719,
    0.909127603, 0.819133268, 0.736118278, 0.659698353, 0.589501291, 0.525166887,
    0.466346852, 0.412704735, 0.36392225, 0.310831245, 0.265485452, 0.226754955,
    0.19367468, 0.165420339, 0.141287898, 0.120676033, 0.103071141, 0.088035767,
    0.074874305, 0.063727786, 0.054280556, 0.046267527, 0.039465894, 0.033688251,
    0.028776835, 0.024598743, 0.021041922, 0.018011829, 0.015428635, 0.013225161,
    0.011262099, 0.009608969, 0.008213977, 0.00703445, 0.006035151, 0.005186921,
    0.004465574, 0.003851007, 0.003326477, 0.00287801, 0.00249392, 0.002164415,
    0.001881275, 0.001637585, 0.001427595, 0.001258303, 0.001109086, 0.000977564,
    0.000861629, 0.000766886, 0.000681726, 0.000605266, 0.000536696, 0.000475273,
    0.000420319, 0.000371213, 0.000327388, 0.000288325, 0.000253553, 0.000222643,
    0.000195202, 0.000170876, 0.000149343, 0.000130309, 0.00011351, 9.87E-5,
    8.57E-5, 7.42E-5, 6.43E-5, 5.53E-5, 4.75E-5, 4.07E-5, 3.49E-5, 2.98E-5,
    2.55E-5, 2.17E-5, 1.85E-5, 1.57E-5, 1.33E-5, 1.13E-5, 9.55E-6, 8.06E-6,
    6.79E-6, 5.71E-6 };

  static const real_T i_0[87] = { 101325.0, 89874.45516, 79495.00908,
    70108.26834, 61639.90743, 54019.54847, 47180.64163, 41060.34626, 35599.41291,
    30742.06602, 26435.88746, 22632.1, 19330.4032, 16510.37631, 14101.75066,
    12044.50873, 10287.38871, 8786.607148, 7504.767959, 6409.930609, 5474.89,
    4677.879437, 3999.777754, 3422.417969, 2930.47328, 2511.003016, 2153.072775,
    1847.43635, 1586.269189, 1362.944863, 1171.847451, 1008.213948, 868.02,
    748.2281818, 646.1211613, 558.9217499, 484.3144369, 420.3644849, 365.4519163,
    318.2175199, 277.5185877, 242.3925452, 212.0270011, 185.7350299, 162.9347303,
    143.132283, 125.9078828, 110.91, 97.75762866, 86.1649442, 75.94698962, 66.94,
    58.96307445, 51.86751522, 45.56374111, 39.97046691, 35.01401156, 30.62765755,
    26.75105811, 23.32968929, 20.31434379, 17.66066386, 15.32871065, 13.28256749,
    11.48997481, 9.92199445, 8.552701398, 7.358900883, 6.319869099, 5.417115792,
    4.634167119, 3.96, 3.374808312, 2.871751057, 2.439920653, 2.069774195,
    1.752973398, 1.482242038, 1.251239121, 1.054446167, 0.887067163, 0.744939856,
    0.62445721, 0.522497932, 0.436365113, 0.363732089, 0.302594754 };

  static const real_T h[87] = { 340.4137981, 336.5524226, 332.646227,
    328.6936134, 324.6928867, 320.6422459, 316.5397748, 312.3834314, 308.1710359,
    303.9002575, 299.5685993, 295.1733811, 295.1733811, 295.1733811, 295.1733811,
    295.1733811, 295.1733811, 295.1733811, 295.1733811, 295.1733811, 295.1733811,
    295.8538185, 296.5326946, 297.2100201, 297.8858054, 298.5600612, 299.2327976,
    299.904025, 300.5737535, 301.241993, 301.9087534, 302.5740445, 303.2378761,
    305.0889202, 306.9288011, 308.7577185, 310.5758658, 312.3834314, 314.1805976,
    315.9675421, 317.7444372, 319.5114507, 321.2687456, 323.0164804, 324.7548096,
    326.4838834, 328.203848, 329.914846, 329.914846, 329.914846, 329.914846,
    329.914846, 328.203848, 326.4838834, 324.7548096, 323.0164804, 321.2687456,
    319.5114507, 317.7444372, 315.9675421, 314.1805976, 312.3834314, 310.5758658,
    308.7577185, 306.9288011, 305.0889202, 303.2378761, 301.3754631, 299.5014691,
    297.6156754, 295.7178563, 293.8077786, 292.4357992, 291.0573527, 289.6723468,
    288.2806868, 286.882276, 285.4770152, 284.0648026, 282.6455342, 281.219103,
    279.7853995, 278.3443114, 276.8957233, 275.4395169, 273.9755708, 272.5037601
  };

  static const real_T g[9] = { 6.32942151, 0.0, 0.0, 0.0, 6.32942151, 0.0, 0.0,
    0.0, 0.53598035 };

  static const real_T f[9] = { 8.09015529, 0.0, 0.0, 0.0, 8.09015529, 0.0, 0.0,
    0.0, 0.5456155 };

  static const char_T e[5] = { 'D', 'i', 'z', 'z', 'y' };

  /* RootInportFunctionCallGenerator generated from: '<Root>/canard_call' incorporates:
   *  SubSystem: '<Root>/canard_core'
   */
  /* MATLAB Function: '<S1>/core' incorporates:
   *  Inport: '<Root>/acc'
   *  Inport: '<Root>/gyro'
   *  Inport: '<Root>/id'
   *  Inport: '<Root>/mode'
   *  Inport: '<Root>/t_tick'
   *  Inport: '<Root>/val'
   */
  memset(&y[0], 0, 21U * sizeof(real_T));
  if (rtU.mode == 0.0) {
    rtDW.h_pad = rtU.val[0];
  } else if (rtU.mode == 1.0) {
    i = (int32_T)fmin(fmax(rt_roundd_snf(rtU.id), 1.0), 3.0) - 1;
    y[7 * i] = rtU.acc[0];
    y[7 * i + 3] = rtU.gyro[0];
    y[7 * i + 1] = rtU.acc[1];
    y[7 * i + 4] = rtU.gyro[1];
    y[7 * i + 2] = rtU.acc[2];
    y[7 * i + 5] = rtU.gyro[2];
    rtDW.expl_temp.sigma_I3_g = 0.00118;
    rtDW.expl_temp.sigma_I2_g = 0.00063;
    rtDW.expl_temp.sigma_I1_g = 0.0013;
    rtDW.expl_temp.sigma_B3 = 1.8;
    rtDW.expl_temp.sigma_B2 = 1.14;
    rtDW.expl_temp.sigma_B1 = 1.8;
    rtDW.expl_temp.omega_max_can = 7.8539816339744828;
    rtDW.expl_temp.ang_max = 0.17453292519943295;
    rtDW.expl_temp.kf_q_b = 1.0E-6;
    rtDW.expl_temp.kf_P0_b = 0.010000000000000002;
    rtDW.expl_temp.s_bias_tau = 1.0;
    rtDW.expl_temp.s_P0[0] = 25.0;
    rtDW.expl_temp.s_P0[1] = 0.01;
    rtDW.expl_temp.s_q_a = 0.2;
    rtDW.expl_temp.s_sigma_h = 3.0;
    rtDW.expl_temp.baro_flight = false;
    rtDW.expl_temp.baro_mach_off = 0.8;
    rtDW.expl_temp.bm_watch_scale = 0.6;
    rtDW.expl_temp.bm_watch = 2.0;
    rtDW.expl_temp.bm_v_drift = 3.0;
    rtDW.expl_temp.bm_a_drift = 0.1;
    rtDW.expl_temp.bm_margin0 = 15.0;
    rtDW.expl_temp.bm_rate = 50.0;
    rtDW.expl_temp.bm_slope = 100.0;
    rtDW.expl_temp.bm_sign_db = 5.0;
    rtDW.expl_temp.bm_v_min = 20.0;
    rtDW.expl_temp.bm_win = 0.1;
    for (i = 0; i < 6; i++) {
      rtDW.expl_temp.bm_use[i] = p[i];
    }

    rtDW.expl_temp.chk_stuck_imu = 20.0;
    rtDW.expl_temp.chk_missing_imu = 0.02;
    rtDW.expl_temp.t_tick_hz = 1.0E+6;
    rtDW.expl_temp.chk_rejoin[0] = 0.05;
    rtDW.expl_temp.chk_rejoin[1] = 0.05;
    rtDW.expl_temp.chk_rejoin[2] = 0.5;
    rtDW.expl_temp.chk_dev_P = 300.0;
    rtDW.expl_temp.chk_dev_w = 0.2;
    rtDW.expl_temp.chk_dev_f = 10.0;
    rtDW.expl_temp.chk_P_range[0] = 1000.0;
    rtDW.expl_temp.chk_P_range[1] = 120000.0;
    rtDW.expl_temp.chk_max_w = 35.0;
    rtDW.expl_temp.chk_max_f = 300.0;
    rtDW.expl_temp.chk_stale_baro = 50.0;
    rtDW.expl_temp.chk_stale_imu = 20.0;
    rtDW.expl_temp.vote_median = false;
    rtDW.expl_temp.kf_pad_still_f = 0.5;
    rtDW.expl_temp.kf_pad_still_w = 0.05;
    rtDW.expl_temp.kf_pad_R_v = 0.0001;
    rtDW.expl_temp.kf_pad_R_w = 1.0E-8;
    rtDW.expl_temp.kf_pad_updates = true;
    rtDW.expl_temp.kf_bg0[0] = 0.0;
    rtDW.expl_temp.kf_bg0[1] = 0.0;
    rtDW.expl_temp.kf_bg0[2] = 0.0;
    rtDW.expl_temp.kf_P0_bg = 7.6154354946677142E-5;
    rtDW.expl_temp.kf_Q_bg = 1.0E-10;
    rtDW.expl_temp.kf_baro_model_sigma = 30.0;
    memcpy(&rtDW.expl_temp.kf_P0[0], &n[0], 11U * sizeof(real_T));
    memcpy(&rtDW.expl_temp.kf_Q[0], &l[0], 11U * sizeof(real_T));
    rtDW.expl_temp.launch_accel = 30.0;
    rtDW.expl_temp.k_baro_v = 0.25;
    rtDW.expl_temp.k_baro_z = 1.0;
    rtDW.expl_temp.g = 9.80665;
    rtDW.expl_temp.estimator = 3.0;
    rtDW.expl_temp.fdir_reprobe = 0.0;
    rtDW.expl_temp.fdir_u_lag = 0.0;
    rtDW.expl_temp.fdir_sat_dp_low = 0.05;
    rtDW.expl_temp.fdir_sat_k = 0.15;
    rtDW.expl_temp.fdir_probe_k = 0.15;
    rtDW.expl_temp.fdir_stale = 0.5;
    rtDW.expl_temp.fdir_sat_gap = 0.5;
    rtDW.expl_temp.fdir_sat_dp = 0.5;
    rtDW.expl_temp.fdir_sat_time = 0.3;
    rtDW.expl_temp.fdir_confirm = 0.1;
    rtDW.expl_temp.fdir_k_rev = -0.2;
    rtDW.expl_temp.fdir_du_min = 0.05;
    rtDW.expl_temp.fdir_prior_weight = 0.05;
    rtDW.expl_temp.fdir_lambda = 0.98;
    rtDW.expl_temp.fdir_block = 20.0;
    rtDW.expl_temp.fdir_flip = true;
    rtDW.expl_temp.fdir_on = true;
    rtDW.expl_temp.tilt_max = 0.3490658503988659;
    rtDW.expl_temp.fade_time = 0.5;
    rtDW.expl_temp.int_mode = 2.0;
    rtDW.expl_temp.aw_on = true;
    rtDW.expl_temp.a_min = 1.0;
    rtDW.expl_temp.qbar_taper = 5000.0;
    rtDW.expl_temp.qbar_min = 1000.0;
    rtDW.expl_temp.V_design = 170.0;
    rtDW.expl_temp.Mach_design = 0.5;
    rtDW.expl_temp.qbar_design = 20000.0;
    rtDW.expl_temp.cla_mach_band = 0.0;
    rtDW.expl_temp.ba_model = 0.0;
    rtDW.expl_temp.a_model = 2.0;
    rtDW.expl_temp.Ts_controller = 0.001;
    rtDW.expl_temp.Ki2_can = 0.0;
    rtDW.expl_temp.Ki_can = 337.0;
    rtDW.expl_temp.Kp_can = 36.7;
    rtDW.expl_temp.controller_state = true;
    rtDW.expl_temp.Cda_can = 0.1;
    rtDW.expl_temp.AR_can = 1.310719131614654;
    rtDW.expl_temp.A_can_planform = 0.0017798550000000001;
    rtDW.expl_temp.pos_r_CP_can_nose = 0.0946;
    rtDW.expl_temp.pos_z_CP_can_nose = 1.223733;
    rtDW.expl_temp.sa_can = 0.95733578399916563;
    rtDW.expl_temp.n_can = 2.0;
    rtDW.expl_temp.align_ang_can[0] = 0.0;
    rtDW.expl_temp.ang_pos_can[0] = 0.0;
    rtDW.expl_temp.align_ang_can[1] = 0.0;
    rtDW.expl_temp.ang_pos_can[1] = 3.1415926535897931;
    rtDW.expl_temp.Cda_fin = 0.067;
    rtDW.expl_temp.Cla_fin = 1.1687307206608364;
    rtDW.expl_temp.A_fin_planform = 0.0229863;
    rtDW.expl_temp.pos_r_CP_fin_nose = 0.175367;
    rtDW.expl_temp.pos_z_CP_fin_nose = 2.280637;
    rtDW.expl_temp.n_fin = 4.0;
    rtDW.expl_temp.align_ang_fin[0] = 0.0;
    rtDW.expl_temp.ang_pos_fin[0] = 0.0;
    rtDW.expl_temp.align_ang_fin[1] = 0.0;
    rtDW.expl_temp.ang_pos_fin[1] = 1.5707963267948966;
    rtDW.expl_temp.align_ang_fin[2] = 0.0;
    rtDW.expl_temp.ang_pos_fin[2] = 3.1415926535897931;
    rtDW.expl_temp.align_ang_fin[3] = 0.0;
    rtDW.expl_temp.ang_pos_fin[3] = 4.71238898038469;
    rtDW.expl_temp.ang_B_init[0] = 0.0;
    rtDW.expl_temp.ang_B_init[1] = 0.0;
    rtDW.expl_temp.ang_B_init[2] = 0.0;
    rtDW.expl_temp.k_N_fin = 1.0;
    rtDW.expl_temp.k_N_can = 1.0;
    rtDW.expl_temp.k_N_rock = 1.0;
    rtDW.expl_temp.pos_z_CG_dry_nose = 1.32;
    rtDW.expl_temp.pos_z_CG_wet_nose = 1.33;
    for (i = 0; i < 87; i++) {
      rtDW.expl_temp.rho_data[i] = j[i];
      rtDW.expl_temp.P_data[i] = i_0[i];
      rtDW.expl_temp.a_data[i] = h[i];
      rtDW.expl_temp.alt_data[i] = 1000.0 * (real_T)i;
    }

    rtDW.expl_temp.Cda_rock = 0.421;
    rtDW.expl_temp.Cla_rock = 0.1;
    rtDW.expl_temp.pos_z_CP_body_nose = 0.34714285714285714;
    rtDW.expl_temp.d_rock = 0.157;
    memcpy(&rtDW.expl_temp.I_B_dry[0], &g[0], 9U * sizeof(real_T));
    memcpy(&rtDW.expl_temp.I_B_wet[0], &f[0], 9U * sizeof(real_T));
    rtDW.expl_temp.m_dot = -1.8017589731400052;
    rtDW.expl_temp.m_dry = 21.68;
    rtDW.expl_temp.m_wet = 29.26;
    rtDW.expl_temp.t_burnout = 4.207;
    for (i = 0; i < 5; i++) {
      rtDW.expl_temp.name[i] = e[i];
    }

    stateEstimator(y, &rtDW.expl_temp, rtU.id, rtU.t_tick, rtDW.h_pad);
  } else if (rtU.mode == 2.0) {
    stateEstimator_c(rtU.t_tick, rtDW.h_pad, rtDW.o_x, rtDW.o_el);
    memcpy(&x_ctl[0], &rtDW.o_x[0], 12U * sizeof(real_T));
    if (rtDW.bench > 0.0) {
      x_ctl[0] = -rtDW.h_pad;
      x_ctl[1] = 0.0;
      x_ctl[2] = 0.0;
      x_ctl[3] = -rtDW.bench;
    }

    if (x_ctl[11] < 0.5) {
      en = false;
    } else if (x_ctl[3] > -10.0) {
      en = false;
    } else {
      V = fmax(sqrt((x_ctl[1] * x_ctl[1] + x_ctl[2] * x_ctl[2]) + x_ctl[3] *
                    x_ctl[3]), 1.0);
      if (0.5 * interp1_f(fmin(fmax(-x_ctl[0], 0.0), 86000.0)) * (V * V) <
          1000.0) {
        en = false;
      } else {
        q_idx_3 = norm_a(&x_ctl[4]);
        V = x_ctl[4] / q_idx_3;
        q_idx_1 = x_ctl[5] / q_idx_3;
        q_idx_2 = x_ctl[6] / q_idx_3;
        q_idx_3 = x_ctl[7] / q_idx_3;
        rtDW.tilted = ((acos(fmin(fmax(((V * V - q_idx_1 * q_idx_1) - q_idx_2 *
          q_idx_2) + q_idx_3 * q_idx_3, -1.0), 1.0)) > 0.3490658503988659) ||
                       rtDW.tilted);
        en = !rtDW.tilted;
      }
    }

    rollFDIR(x_ctl, rtDW.delta_prev, (en && (rtDW.fdir_en > 0.5)), &V, rtDW.o_fl);
    if (V != rtDW.a_scale_prev) {
      rtDW.I = 0.0;
      rtDW.I2 = 0.0;
    }

    rtDW.a_scale_prev = V;
    q_idx_1 = fmin(fmax(-x_ctl[0], 0.0), 86000.0);
    q_idx_2 = fmax(sqrt((x_ctl[1] * x_ctl[1] + x_ctl[2] * x_ctl[2]) + x_ctl[3] *
                        x_ctl[3]), 1.0);
    q_idx_3 = q_idx_2 / interp1(q_idx_1);
    q_idx_1 = 0.5 * interp1_f(q_idx_1) * (q_idx_2 * q_idx_2);
    if (q_idx_3 <= 1.0) {
      q_idx_2 = 17.575563093622794 / ((sqrt(1.0 - q_idx_3 * q_idx_3) *
        1.310719131614654 + 1.8) * 2.3732919254658382);
    } else if (q_idx_3 <= 1.7370144450514313) {
      q_idx_2 = 0.70408234644905543 / (1.0 / tan(acos(1.0 / q_idx_3)));
      q_idx_2 = 13.898028450485839 / (((2.26 * q_idx_2 + 0.38) - q_idx_2 *
        q_idx_2 * 0.86) * q_idx_2 + 3.1415926535897931);
    } else {
      q_idx_2 = 4.0 / sqrt(q_idx_3 * q_idx_3 - 1.0);
    }

    q_idx_2 = -0.1892 * q_idx_2 * q_idx_1 * 0.0017798550000000001 / 0.53598035;
    if (fabs(q_idx_2) < 1.0) {
      q_idx_2 = -1.0;
    }

    q_idx_2 *= V;
    if ((!en) || (V == 0.0)) {
      rtDW.I = 0.0;
      rtDW.I2 = 0.0;
      if ((x_ctl[11] < 0.5) || (V == 0.0)) {
        delta = 0.0;
        rtDW.fade_t = 0.5;
      } else {
        if (rtDW.fade_t == 0.0) {
          rtDW.fade_from = rtDW.delta_prev_c;
        }

        rtDW.fade_t = fmin(rtDW.fade_t + 0.001, 0.5);
        delta = (1.0 - rtDW.fade_t / 0.5) * rtDW.fade_from;
      }

      rtDW.delta_prev_c = delta;
      rtDW.o_cl[0] = 0.0;
      rtDW.o_cl[1] = delta;
      rtDW.o_cl[2] = 0.0;
      rtDW.o_cl[3] = q_idx_2;
      rtDW.o_cl[4] = 0.0;
      rtDW.o_cl[5] = q_idx_1;
      rtDW.o_cl[6] = q_idx_3;
      rtDW.o_cl[7] = x_ctl[10];
      rtDW.o_cl[8] = en;
      rtDW.o_cl[9] = V;
    } else {
      s_q = fmin(1.0, q_idx_1 / 5000.0);
      Ki = s_q * s_q * 337.0;
      qbar_s = fmax(q_idx_1, 1.0);
      if (rtDW.fade_t > 0.0) {
        if (rtDW.delta_prev_c != 0.0) {
          rtDW.I = -q_idx_2 * rtDW.delta_prev_c / qbar_s;
        }

        rtDW.fade_t = 0.0;
      }

      I2_prev = rtDW.I2;
      rtDW.I += Ki * x_ctl[10] / qbar_s * 0.001;
      if (Ki > 0.0) {
        rtDW.I2 += 0.0 * rt_powd_snf(s_q, 3.0) / Ki * rtDW.I * 0.001;
      }

      s_q_tmp = 36.7 * s_q * x_ctl[10];
      s_q = -((rtDW.I + rtDW.I2) * qbar_s + s_q_tmp) / q_idx_2;
      delta = fmin(fmax(fmin(fmax(s_q, rtDW.delta_prev_c - 0.0078539816339744835),
        rtDW.delta_prev_c + 0.0078539816339744835), -0.17453292519943295),
                   0.17453292519943295);
      if ((delta != s_q) && (Ki > 0.0)) {
        rtDW.I2 = I2_prev;
        rtDW.I = -(q_idx_2 * delta + s_q_tmp) / qbar_s - rtDW.I2;
      }

      rtDW.delta_prev_c = delta;
      rtDW.o_cl[0] = s_q;
      rtDW.o_cl[1] = delta;
      rtDW.o_cl[2] = rtDW.I + rtDW.I2;
      rtDW.o_cl[3] = q_idx_2;
      rtDW.o_cl[4] = 0.0;
      rtDW.o_cl[5] = q_idx_1;
      rtDW.o_cl[6] = q_idx_3;
      rtDW.o_cl[7] = x_ctl[10];
      rtDW.o_cl[8] = 1.0;
      rtDW.o_cl[9] = V;
    }

    rtDW.delta_prev = delta;
    rtDW.o_delta = delta;
    rtDW.o_enable = en;
    rtDW.o_scale = V;
  } else if (rtU.mode == 3.0) {
    rtDW.bench = rtU.val[0];
    rtDW.fdir_en = rtU.val[1];
  }

  /* Outport: '<Root>/delta_cmd' incorporates:
   *  MATLAB Function: '<S1>/core'
   */
  rtY.delta_cmd = rtDW.o_delta;

  /* Outport: '<Root>/a_scale' incorporates:
   *  MATLAB Function: '<S1>/core'
   */
  rtY.a_scale = rtDW.o_scale;

  /* Outport: '<Root>/x_est' incorporates:
   *  MATLAB Function: '<S1>/core'
   */
  memcpy(&rtY.x_est[0], &rtDW.o_x[0], 12U * sizeof(real_T));

  /* Outport: '<Root>/est_log' incorporates:
   *  MATLAB Function: '<S1>/core'
   */
  memcpy(&rtY.est_log[0], &rtDW.o_el[0], 20U * sizeof(real_T));

  /* Outport: '<Root>/ctrl_log' incorporates:
   *  MATLAB Function: '<S1>/core'
   */
  memcpy(&rtY.ctrl_log[0], &rtDW.o_cl[0], 10U * sizeof(real_T));
  for (i = 0; i < 5; i++) {
    /* Outport: '<Root>/fdir_log' incorporates:
     *  MATLAB Function: '<S1>/core'
     */
    rtY.fdir_log[i] = rtDW.o_fl[i];
  }

  /* Outport: '<Root>/enable' incorporates:
   *  MATLAB Function: '<S1>/core'
   */
  rtY.enable = rtDW.o_enable;

  /* End of Outputs for RootInportFunctionCallGenerator generated from: '<Root>/canard_call' */
}

/* Model initialize function */
void CanardControllerAsync_initialize(void)
{
  /* SystemInitialize for RootInportFunctionCallGenerator generated from: '<Root>/canard_call' incorporates:
   *  SubSystem: '<Root>/canard_core'
   */
  /* SystemInitialize for MATLAB Function: '<S1>/core' */
  rtDW.fdir_en = 1.0;
  rtDW.o_scale = 1.0;
  rtDW.num = 0.05;
  rtDW.den = 0.05;
  rtDW.k_hat = 1.0;
  rtDW.mode = 1.0;
  rtDW.t_gap = 1.0E+9;
  rtDW.a_scale_prev = 1.0;

  /* End of SystemInitialize for RootInportFunctionCallGenerator generated from: '<Root>/canard_call' */
}

/*
 * File trailer for generated code.
 *
 * [EOF]
 */
