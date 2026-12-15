/*
 * Sponsored License - for use in support of a program or activity
 * sponsored by MathWorks.  Not for government, commercial or other
 * non-sponsored organizational use.
 *
 * File: CanardControllerTest.c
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

#include "CanardControllerTest.h"
#include "rtwtypes.h"
#include <math.h>
#include <string.h>
#include "math.h"

/* Forward declaration for local functions */
static int32_T bsearch(const real_T x[87], real_T xi);
static void median(const real_T x[21], real_T y[7]);
static boolean_T any(const boolean_T x[3]);
static real_T norm(const real_T x[3]);
static int32_T combineVectorElements(const boolean_T x[3]);
static real_T interp1(real_T varargin_3);
static real_T maximum(const real_T x[3]);
static real_T sum(const real_T x[100]);
static real_T mean(const real_T x[100]);
static real_T norm_o(const real_T x[4]);
static void quatTools(const real_T a[4], const real_T b[3], real_T out[4]);
static void quatTools_b(const real_T a[4], real_T out[9]);
static void eye(real_T b_I[9]);
static real_T interp1_f(real_T varargin_3);
static real_T sum_k(const real_T x[6]);
static void stateEstimator(const real_T y[21], real_T x_est[12], real_T est_log
  [20], DW *rtDW);
static real_T interp1_fg(real_T varargin_3);
static void rollFDIR(const real_T x[12], real_T delta_prev, boolean_T enable,
                     real_T *a_scale, real_T fdir_log[5], DW *rtDW);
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

/* Function for MATLAB Function: '<Root>/Controller' */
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

/* Function for MATLAB Function: '<Root>/Controller' */
static void median(const real_T x[21], real_T y[7])
{
  real_T xv[3];
  int32_T j;
  for (j = 0; j < 7; j++) {
    int32_T k;
    xv[0] = x[j];
    xv[1] = x[j + 7];
    xv[2] = x[j + 14];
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

/* Function for MATLAB Function: '<Root>/Controller' */
static boolean_T any(const boolean_T x[3])
{
  int32_T k;
  boolean_T exitg1;
  boolean_T y;
  y = false;
  k = 0;
  exitg1 = false;
  while ((!exitg1) && (k < 3)) {
    if (x[k]) {
      y = true;
      exitg1 = true;
    } else {
      k++;
    }
  }

  return y;
}

/* Function for MATLAB Function: '<Root>/Controller' */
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

/* Function for MATLAB Function: '<Root>/Controller' */
static int32_T combineVectorElements(const boolean_T x[3])
{
  return (x[0] + x[1]) + x[2];
}

/* Function for MATLAB Function: '<Root>/Controller' */
static real_T interp1(real_T varargin_3)
{
  real_T Vq;
  real_T r;
  real_T y2;
  int32_T n;
  static const real_T varargin_1[87] = { -101325.0, -89874.45516, -79495.00908,
    -70108.26834, -61639.90743, -54019.54847, -47180.64163, -41060.34626,
    -35599.41291, -30742.06602, -26435.88746, -22632.1, -19330.4032,
    -16510.37631, -14101.75066, -12044.50873, -10287.38871, -8786.607148,
    -7504.767959, -6409.930609, -5474.89, -4677.879437, -3999.777754,
    -3422.417969, -2930.47328, -2511.003016, -2153.072775, -1847.43635,
    -1586.269189, -1362.944863, -1171.847451, -1008.213948, -868.02,
    -748.2281818, -646.1211613, -558.9217499, -484.3144369, -420.3644849,
    -365.4519163, -318.2175199, -277.5185877, -242.3925452, -212.0270011,
    -185.7350299, -162.9347303, -143.132283, -125.9078828, -110.91, -97.75762866,
    -86.1649442, -75.94698962, -66.94, -58.96307445, -51.86751522, -45.56374111,
    -39.97046691, -35.01401156, -30.62765755, -26.75105811, -23.32968929,
    -20.31434379, -17.66066386, -15.32871065, -13.28256749, -11.48997481,
    -9.92199445, -8.552701398, -7.358900883, -6.319869099, -5.417115792,
    -4.634167119, -3.96, -3.374808312, -2.871751057, -2.439920653, -2.069774195,
    -1.752973398, -1.482242038, -1.251239121, -1.054446167, -0.887067163,
    -0.744939856, -0.62445721, -0.522497932, -0.436365113, -0.363732089,
    -0.302594754 };

  if (rtIsNaN(varargin_3)) {
    Vq = (rtNaN);
  } else if (varargin_3 > -0.302594754) {
    Vq = (varargin_3 - -0.302594754) / 0.061137334999999959 * 1000.0 + 86000.0;
  } else if (varargin_3 < -101325.0) {
    Vq = (varargin_3 - -101325.0) / 11450.544840000002 * 1000.0;
  } else {
    n = bsearch(varargin_1, varargin_3);
    r = varargin_1[n - 1];
    r = (varargin_3 - r) / (varargin_1[n] - r);
    if (r == 0.0) {
      Vq = (real_T)(n - 1) * 1000.0;
    } else if (r == 1.0) {
      Vq = 1000.0 * (real_T)n;
    } else {
      Vq = (real_T)(n - 1) * 1000.0;
      y2 = 1000.0 * (real_T)n;
      if (!(Vq == y2)) {
        Vq = (1.0 - r) * Vq + r * y2;
      }
    }
  }

  return Vq;
}

/* Function for MATLAB Function: '<Root>/Controller' */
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

/* Function for MATLAB Function: '<Root>/Controller' */
static real_T sum(const real_T x[100])
{
  real_T y;
  int32_T k;
  y = x[0];
  for (k = 0; k < 99; k++) {
    y += x[k + 1];
  }

  return y;
}

/* Function for MATLAB Function: '<Root>/Controller' */
static real_T mean(const real_T x[100])
{
  real_T accumulatedData;
  int32_T k;
  accumulatedData = x[0];
  for (k = 0; k < 99; k++) {
    accumulatedData += x[k + 1];
  }

  return accumulatedData / 100.0;
}

/* Function for MATLAB Function: '<Root>/Controller' */
static real_T norm_o(const real_T x[4])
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

/* Function for MATLAB Function: '<Root>/Controller' */
static void quatTools(const real_T a[4], const real_T b[3], real_T out[4])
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

  n = norm_o(out);
  out[0] /= n;
  out[1] /= n;
  out[2] /= n;
  out[3] /= n;
}

/* Function for MATLAB Function: '<Root>/Controller' */
static void quatTools_b(const real_T a[4], real_T out[9])
{
  real_T out_tmp;
  real_T out_tmp_0;
  real_T out_tmp_1;
  real_T out_tmp_2;
  real_T out_tmp_3;
  real_T out_tmp_4;
  real_T out_tmp_5;
  real_T out_tmp_6;
  real_T q_idx_0;
  real_T q_idx_1;
  real_T q_idx_2;
  real_T q_idx_3;
  q_idx_3 = norm_o(a);
  q_idx_0 = a[0] / q_idx_3;
  q_idx_1 = a[1] / q_idx_3;
  q_idx_2 = a[2] / q_idx_3;
  q_idx_3 = a[3] / q_idx_3;
  out_tmp_1 = q_idx_0 * q_idx_0;
  out_tmp_2 = q_idx_1 * q_idx_1;
  out_tmp_3 = q_idx_2 * q_idx_2;
  out_tmp_4 = q_idx_3 * q_idx_3;
  out[0] = ((out_tmp_1 + out_tmp_2) - out_tmp_3) - out_tmp_4;
  out_tmp = q_idx_1 * q_idx_2;
  out_tmp_0 = q_idx_0 * q_idx_3;
  out[3] = (out_tmp + out_tmp_0) * 2.0;
  out_tmp_5 = q_idx_1 * q_idx_3;
  out_tmp_6 = q_idx_0 * q_idx_2;
  out[6] = (out_tmp_5 - out_tmp_6) * 2.0;
  out[1] = (out_tmp - out_tmp_0) * 2.0;
  out_tmp_1 -= out_tmp_2;
  out[4] = (out_tmp_1 + out_tmp_3) - out_tmp_4;
  out_tmp_2 = q_idx_2 * q_idx_3;
  out_tmp = q_idx_0 * q_idx_1;
  out[7] = (out_tmp_2 + out_tmp) * 2.0;
  out[2] = (out_tmp_5 + out_tmp_6) * 2.0;
  out[5] = (out_tmp_2 - out_tmp) * 2.0;
  out[8] = (out_tmp_1 - out_tmp_3) + out_tmp_4;
}

/* Function for MATLAB Function: '<Root>/Controller' */
static void eye(real_T b_I[9])
{
  memset(&b_I[0], 0, 9U * sizeof(real_T));
  b_I[0] = 1.0;
  b_I[4] = 1.0;
  b_I[8] = 1.0;
}

/* Function for MATLAB Function: '<Root>/Controller' */
static real_T interp1_f(real_T varargin_3)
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

/* Function for MATLAB Function: '<Root>/Controller' */
static real_T sum_k(const real_T x[6])
{
  real_T y;
  int32_T k;
  y = x[0];
  for (k = 0; k < 5; k++) {
    y += x[k + 1];
  }

  return y;
}

/* Function for MATLAB Function: '<Root>/Controller' */
static void stateEstimator(const real_T y[21], real_T x_est[12], real_T est_log
  [20], DW *rtDW)
{
  real_T tmp[100];
  real_T M[27];
  real_T V[9];
  real_T b_a[9];
  real_T tmp_0[9];
  real_T tmp_1[9];
  real_T vote_tmp_tmp[9];
  real_T fl_0[6];
  real_T M_0[3];
  real_T M_1[3];
  real_T vote[3];
  real_T S_tmp_1;
  real_T a_up;
  real_T b_a_0;
  real_T hdot_b;
  real_T mag;
  real_T margin;
  real_T sc;
  real_T v_win;
  real_T vote_0;
  real_T vote_1;
  real_T vote_tmp;
  real_T w_idx_0;
  real_T w_idx_1;
  real_T w_idx_2;
  int32_T M_tmp;
  int32_T M_tmp_0;
  int32_T i;
  int32_T nz;
  int32_T y_tmp;
  int32_T y_tmp_0;
  int8_T S_tmp[3];
  int8_T S_tmp_0[3];
  int8_T o_idx_0;
  int8_T o_idx_1;
  boolean_T new[9];
  boolean_T valid[9];
  boolean_T fl[6];
  boolean_T use[3];
  boolean_T y_0[3];
  boolean_T y_1[3];
  boolean_T baro_new;
  boolean_T first_baro;
  boolean_T in_range;
  boolean_T still;
  boolean_T tmp_2;
  boolean_T valid_0;
  static const int16_T d[9] = { 50, 50, 500, 50, 50, 500, 50, 50, 500 };

  static const int8_T e[3] = { 20, 20, 50 };

  static const real_T f[3] = { 10.0, 0.2, 300.0 };

  static const int16_T a[3] = { 50, 50, 500 };

  static const real_T b_a_1[9] = { 1.0, 0.0, 0.0, 0.001, 1.0, 0.0, 0.0, -0.001,
    1.0 };

  static const real_T h[9] = { 1.0, 0.001, 0.0, 0.0, 1.0, -0.001, 0.0, 0.0, 1.0
  };

  static const real_T i_0[9] = { 0.0, 0.0, 0.0, 0.0, 4.000000000000001E-5, 0.0,
    0.0, 0.0, 0.0 };

  static const int8_T m[6] = { 1, 2, 4, 8, 16, 32 };

  real_T tmp_3[4];
  boolean_T guard1;
  if (!rtDW->y_last_not_empty) {
    memcpy(&rtDW->y_last[0], &y[0], 21U * sizeof(real_T));
    rtDW->y_last_not_empty = true;
    for (i = 0; i < 9; i++) {
      rtDW->n_pass[i] = d[i];
    }

    median(y, rtDW->v_hold);
  }

  memset(&M[0], 0, 27U * sizeof(real_T));
  for (i = 0; i < 3; i++) {
    nz = 7 * i + 6;
    mag = y[nz];
    M[3 * i + 18] = mag;
    hdot_b = y[7 * i];
    M[3 * i] = hdot_b;
    y_tmp = 7 * i + 3;
    v_win = y[y_tmp];
    M[3 * i + 9] = v_win;
    y_0[0] = (rtDW->y_last[7 * i] != hdot_b);
    y_1[0] = (rtDW->y_last[y_tmp] != v_win);
    y_tmp = 7 * i + 1;
    hdot_b = y[y_tmp];
    M_tmp = 3 * i + 1;
    M[M_tmp] = hdot_b;
    y_tmp_0 = 7 * i + 4;
    v_win = y[y_tmp_0];
    M[3 * i + 10] = v_win;
    y_0[1] = (rtDW->y_last[y_tmp] != hdot_b);
    y_1[1] = (rtDW->y_last[y_tmp_0] != v_win);
    y_tmp = 7 * i + 2;
    hdot_b = y[y_tmp];
    M_tmp_0 = 3 * i + 2;
    M[M_tmp_0] = hdot_b;
    y_tmp_0 = 7 * i + 5;
    v_win = y[y_tmp_0];
    M[3 * i + 11] = v_win;
    y_0[2] = (rtDW->y_last[y_tmp] != hdot_b);
    y_1[2] = (rtDW->y_last[y_tmp_0] != v_win);
    new[3 * i] = any(y_0);
    new[M_tmp] = any(y_1);
    new[M_tmp_0] = (mag != rtDW->y_last[nz]);
  }

  for (i = 0; i < 3; i++) {
    if (new[i]) {
      hdot_b = 0.0;
      rtDW->n_same[i] = 0.0;
    } else {
      hdot_b = rtDW->n_same[i] + 1.0;
      rtDW->n_same[i] = hdot_b;
    }

    mag = norm(&M[9 * i]);
    if (i == 0) {
      valid_0 = (mag <= 300.0);
    } else if (i + 1 == 2) {
      valid_0 = (mag <= 35.0);
    } else {
      valid_0 = ((M[18] >= 1000.0) && (M[18] <= 120000.0));
    }

    o_idx_0 = e[i];
    use[0] = ((hdot_b < o_idx_0) && valid_0);
    if (new[i + 3]) {
      hdot_b = 0.0;
      rtDW->n_same[i + 3] = 0.0;
    } else {
      hdot_b = rtDW->n_same[i + 3] + 1.0;
      rtDW->n_same[i + 3] = hdot_b;
    }

    mag = norm(&M[9 * i + 3]);
    if (i == 0) {
      valid_0 = (mag <= 300.0);
    } else if (i + 1 == 2) {
      valid_0 = (mag <= 35.0);
    } else {
      valid_0 = ((M[21] >= 1000.0) && (M[21] <= 120000.0));
    }

    use[1] = ((hdot_b < o_idx_0) && valid_0);
    if (new[i + 6]) {
      hdot_b = 0.0;
      rtDW->n_same[i + 6] = 0.0;
    } else {
      hdot_b = rtDW->n_same[i + 6] + 1.0;
      rtDW->n_same[i + 6] = hdot_b;
    }

    mag = norm(&M[9 * i + 6]);
    if (i == 0) {
      valid_0 = (mag <= 300.0);
    } else if (i + 1 == 2) {
      valid_0 = (mag <= 35.0);
    } else {
      valid_0 = ((M[24] >= 1000.0) && (M[24] <= 120000.0));
    }

    use[2] = ((hdot_b < o_idx_0) && valid_0);
    for (nz = 0; nz < 3; nz++) {
      if (nz == 0) {
        o_idx_0 = 2;
        o_idx_1 = 3;
      } else if (nz + 1 == 2) {
        o_idx_0 = 1;
        o_idx_1 = 3;
      } else {
        o_idx_0 = 1;
        o_idx_1 = 2;
      }

      mag = 0.0;
      valid_0 = use[o_idx_0 - 1];
      if (valid_0 && use[o_idx_1 - 1]) {
        y_tmp = 3 * nz + 9 * i;
        mag = M[y_tmp];
        M_tmp = (o_idx_0 - 1) * 3 + 9 * i;
        M_1[0] = mag - M[M_tmp];
        M_tmp_0 = (o_idx_1 - 1) * 3 + 9 * i;
        M_0[0] = mag - M[M_tmp_0];
        mag = M[y_tmp + 1];
        M_1[1] = mag - M[M_tmp + 1];
        M_0[1] = mag - M[M_tmp_0 + 1];
        mag = M[y_tmp + 2];
        M_1[2] = mag - M[M_tmp + 2];
        M_0[2] = mag - M[M_tmp_0 + 2];
        mag = fmin(norm(M_1), norm(M_0));
      } else if (valid_0) {
        M_tmp = 3 * nz + 9 * i;
        M_tmp_0 = (o_idx_0 - 1) * 3 + 9 * i;
        M_1[0] = M[M_tmp] - M[M_tmp_0];
        M_1[1] = M[M_tmp + 1] - M[M_tmp_0 + 1];
        M_1[2] = M[M_tmp + 2] - M[M_tmp_0 + 2];
        mag = norm(M_1);
      } else if (use[o_idx_1 - 1]) {
        M_tmp = 3 * nz + 9 * i;
        M_tmp_0 = (o_idx_1 - 1) * 3 + 9 * i;
        M_1[0] = M[M_tmp] - M[M_tmp_0];
        M_1[1] = M[M_tmp + 1] - M[M_tmp_0 + 1];
        M_1[2] = M[M_tmp + 2] - M[M_tmp_0 + 2];
        mag = norm(M_1);
      }

      if (use[nz]) {
        if (mag <= f[i]) {
          M_tmp = 3 * nz + i;
          mag = rtDW->n_pass[M_tmp] + 1.0;
          rtDW->n_pass[M_tmp] = mag;
        } else {
          mag = 0.0;
          rtDW->n_pass[i + 3 * nz] = 0.0;
        }
      } else {
        mag = 0.0;
        rtDW->n_pass[i + 3 * nz] = 0.0;
      }

      valid_0 = (mag >= a[i]);
      valid[i + 3 * nz] = valid_0;
      y_0[nz] = valid_0;
    }

    nz = combineVectorElements(y_0);
    if (nz == 0) {
      rtDW->out[i] = true;
    } else {
      guard1 = false;
      if (rtDW->out[i]) {
        if (nz >= 2) {
          rtDW->out[i] = false;
          guard1 = true;
        }
      } else {
        guard1 = true;
      }

      if (guard1) {
        vote[0] = 0.0;
        vote[1] = 0.0;
        vote[2] = 0.0;
        for (M_tmp = 0; M_tmp < 3; M_tmp++) {
          if (valid[3 * M_tmp + i]) {
            M_tmp_0 = 3 * M_tmp + 9 * i;
            vote[0] += M[M_tmp_0];
            vote[1] += M[M_tmp_0 + 1];
            vote[2] += M[M_tmp_0 + 2];
          }
        }

        a_up = vote[0] / (real_T)nz;
        vote_0 = vote[1] / (real_T)nz;
        vote_1 = vote[2] / (real_T)nz;
        if (i == 0) {
          rtDW->v_hold[0] = a_up;
          rtDW->v_hold[1] = vote_0;
          rtDW->v_hold[2] = vote_1;
        } else if (i + 1 == 2) {
          rtDW->v_hold[3] = a_up;
          rtDW->v_hold[4] = vote_0;
          rtDW->v_hold[5] = vote_1;
        } else {
          rtDW->v_hold[6] = a_up;
        }
      }
    }
  }

  mag = interp1(-rtDW->v_hold[6]);
  in_range = ((!rtDW->out[0]) && (!rtDW->out[1]));
  valid_0 = !rtDW->out[2];
  if (valid_0) {
    y_0[0] = (new[2] && valid[2]);
    y_0[1] = (new[5] && valid[5]);
    y_0[2] = (new[8] && valid[8]);
    baro_new = any(y_0);
  } else {
    baro_new = false;
  }

  vote[0] = fabs(rtDW->v_hold[3]);
  vote[1] = fabs(rtDW->v_hold[4]);
  vote[2] = fabs(rtDW->v_hold[5]);
  if (maximum(vote) < 0.05) {
    still = (fabs(norm(&rtDW->v_hold[0]) - 9.80665) < 0.5);
  } else {
    still = false;
  }

  if (!rtDW->launched) {
    rtDW->launched = (norm(&rtDW->v_hold[0]) > 30.0);
  }

  if (rtDW->launched) {
    rtDW->t_fl += 0.001;
  }

  first_baro = (baro_new && (!rtDW->h_init));
  if (first_baro) {
    rtDW->h_init = true;
    rtDW->m_h = mag;
    for (i = 0; i < 200; i++) {
      rtDW->buf_h[i] = mag;
    }
  }

  for (i = 0; i < 199; i++) {
    rtDW->buf_h[i] = rtDW->buf_h[i + 1];
    rtDW->buf_v[i] = rtDW->buf_v[i + 1];
    rtDW->buf_s[i] = rtDW->buf_s[i + 1];
  }

  rtDW->buf_h[199] = mag;
  rtDW->buf_v[199] = rtDW->m_v;
  rtDW->buf_s[199] = rtDW->m_spd;
  for (i = 0; i < 100; i++) {
    tmp[i] = ((real_T)i - 49.5) * rtDW->buf_h[i + 100];
  }

  hdot_b = sum(tmp) / 83.325;
  v_win = mean(&rtDW->buf_v[100]);
  if (baro_new) {
    rtDW->b_res = mag - (rtDW->m_v * 0.001 + rtDW->m_h);
  }

  sc = 1.0;
  tmp_2 = !rtDW->b_on;
  if (tmp_2 || (rtDW->b_watch > 0.0)) {
    sc = 0.6;
  }

  if (rtDW->b_on && (rtDW->b_watch <= 0.0)) {
    rtDW->b_D = 0.0;
  } else if (tmp_2) {
    rtDW->b_toff += 0.001;
    rtDW->b_D = rtDW->b_toff * rtDW->b_toff * 0.05 + 3.0 * rtDW->b_toff;
  }

  margin = sc * 15.0 + rtDW->b_D;
  for (i = 0; i < 6; i++) {
    fl[i] = false;
  }

  if (rtIsNaN(v_win)) {
    S_tmp_1 = (rtNaN);
  } else if (v_win < 0.0) {
    S_tmp_1 = -1.0;
  } else {
    S_tmp_1 = (v_win > 0.0);
  }

  fl[0] = ((fabs(v_win) > 20.0) && (hdot_b * S_tmp_1 < -5.0));
  fl[1] = (fabs(hdot_b - v_win) > sc * 100.0);
  fl[2] = (fabs(hdot_b) > mean(&rtDW->buf_s[100]) + 50.0);
  fl[4] = (fabs(rtDW->b_res) > margin);
  fl[5] = (rtDW->mach > 0.8);
  tmp_2 = !rtDW->launched;
  if (tmp_2 || (!rtDW->h_init)) {
    rtDW->b_on = true;
    rtDW->b_watch = 0.0;
    rtDW->b_toff = 0.0;
    rtDW->b_D = 0.0;
  } else {
    rtDW->b_on = false;
    rtDW->b_watch = 0.0;
  }

  sc = 0.0;
  if (!rtDW->s_x_not_empty) {
    rtDW->s_x[0] = mag;
    rtDW->s_x[1] = 0.0;
    rtDW->s_x[2] = 0.0;
    rtDW->s_x_not_empty = true;
  }

  if (first_baro) {
    rtDW->s_x[0] = mag;
    rtDW->s_P[3] = 0.0;
    rtDW->s_P[6] = 0.0;
    rtDW->s_P[1] = 0.0;
    rtDW->s_P[2] = 0.0;
    rtDW->s_P[0] = 25.0;
  }

  if (tmp_2 && still) {
    rtDW->s_bg[0] += (rtDW->v_hold[3] - rtDW->s_bg[0]) * 0.001;
    rtDW->s_bg[1] += (rtDW->v_hold[4] - rtDW->s_bg[1]) * 0.001;
    rtDW->s_bg[2] += (rtDW->v_hold[5] - rtDW->s_bg[2]) * 0.001;
  }

  w_idx_0 = rtDW->v_hold[3] - rtDW->s_bg[0];
  w_idx_1 = rtDW->v_hold[4] - rtDW->s_bg[1];
  w_idx_2 = rtDW->v_hold[5] - rtDW->s_bg[2];
  if (rtDW->launched) {
    M_1[0] = w_idx_0 * 0.001;
    M_1[1] = w_idx_1 * 0.001;
    M_1[2] = w_idx_2 * 0.001;
    for (i = 0; i < 4; i++) {
      tmp_3[i] = rtDW->s_q[i];
    }

    quatTools(tmp_3, M_1, rtDW->s_q);
  }

  quatTools_b(rtDW->s_q, V);
  vote_0 = 0.0;
  vote_1 = 0.0;
  vote_tmp = 0.0;
  for (i = 0; i < 3; i++) {
    vote_tmp_tmp[3 * i] = V[i];
    nz = 3 * i + 1;
    vote_tmp_tmp[nz] = V[i + 3];
    y_tmp = 3 * i + 2;
    vote_tmp_tmp[y_tmp] = V[i + 6];
    S_tmp_1 = rtDW->v_hold[i];
    vote_0 += vote_tmp_tmp[3 * i] * S_tmp_1;
    vote_1 += vote_tmp_tmp[nz] * S_tmp_1;
    vote_tmp += vote_tmp_tmp[y_tmp] * S_tmp_1;
  }

  a_up = 0.0;
  if (rtDW->launched) {
    rtDW->s_vE[0] += vote_0 * 0.001;
    rtDW->s_vE[1] += vote_1 * 0.001;
    a_up = -(vote_tmp + 9.80665);
  }

  vote_0 = 0.0;
  vote_1 = 0.0;
  b_a_0 = 0.0;
  for (i = 0; i < 3; i++) {
    S_tmp_1 = rtDW->s_x[i];
    vote_0 += b_a_1[3 * i] * S_tmp_1;
    vote_1 += b_a_1[3 * i + 1] * S_tmp_1;
    b_a_0 += b_a_1[3 * i + 2] * S_tmp_1;
  }

  M_1[2] = b_a_0;
  M_1[1] = vote_1;
  M_1[0] = vote_0;
  M_0[0] = 0.0;
  M_0[1] = a_up * 0.001;
  M_0[2] = 0.0;
  for (i = 0; i < 3; i++) {
    rtDW->s_x[i] = M_1[i] + M_0[i];
    vote_0 = 0.0;
    vote_1 = 0.0;
    b_a_0 = 0.0;
    for (M_tmp = 0; M_tmp < 3; M_tmp++) {
      S_tmp_1 = rtDW->s_P[3 * i + M_tmp];
      vote_0 += b_a_1[3 * M_tmp] * S_tmp_1;
      vote_1 += b_a_1[3 * M_tmp + 1] * S_tmp_1;
      b_a_0 += b_a_1[3 * M_tmp + 2] * S_tmp_1;
    }

    b_a[3 * i + 2] = b_a_0;
    b_a[3 * i + 1] = vote_1;
    b_a[3 * i] = vote_0;
  }

  for (i = 0; i < 3; i++) {
    vote_0 = b_a[i + 3];
    vote_1 = b_a[i];
    b_a_0 = b_a[i + 6];
    for (M_tmp = 0; M_tmp < 3; M_tmp++) {
      M_tmp_0 = 3 * M_tmp + i;
      rtDW->s_P[M_tmp_0] = ((h[3 * M_tmp + 1] * vote_0 + h[3 * M_tmp] * vote_1)
                            + h[3 * M_tmp + 2] * b_a_0) + i_0[M_tmp_0];
    }
  }

  if (tmp_2) {
    S_tmp[0] = 0;
    S_tmp_0[0] = 0;
    M_1[0] = 0.0;
    S_tmp[1] = 1;
    S_tmp_0[1] = 1;
    M_1[1] = 0.0;
    S_tmp[2] = 0;
    S_tmp_0[2] = 0;
    M_1[2] = 0.0;
    vote_0 = 0.0;
    for (i = 0; i < 3; i++) {
      S_tmp_1 = ((rtDW->s_P[3 * i] * 0.0 + M_1[i]) + rtDW->s_P[3 * i + 1]) +
        rtDW->s_P[3 * i + 2] * 0.0;
      M_1[i] = S_tmp_1;
      vote_0 += S_tmp_1 * (real_T)S_tmp[i];
    }

    S_tmp_1 = rtDW->s_x[1];
    for (i = 0; i < 3; i++) {
      a_up = ((rtDW->s_P[i] * 0.0 + rtDW->s_P[i + 3]) + rtDW->s_P[i + 6] * 0.0) /
        (vote_0 + 0.0001);
      vote[i] = a_up;
      rtDW->s_x[i] += (0.0 - S_tmp_1) * a_up;
    }

    eye(b_a);
    a_up = vote[0];
    vote_0 = vote[1];
    vote_1 = vote[2];
    for (i = 0; i < 3; i++) {
      o_idx_0 = S_tmp_0[i];
      tmp_0[3 * i] = b_a[3 * i] - a_up * (real_T)o_idx_0;
      tmp_1[3 * i] = 0.0;
      M_tmp = 3 * i + 1;
      tmp_0[M_tmp] = b_a[M_tmp] - vote_0 * (real_T)o_idx_0;
      tmp_1[M_tmp] = 0.0;
      M_tmp = 3 * i + 2;
      tmp_0[M_tmp] = b_a[M_tmp] - vote_1 * (real_T)o_idx_0;
      tmp_1[M_tmp] = 0.0;
    }

    for (i = 0; i < 3; i++) {
      S_tmp_1 = tmp_1[3 * i];
      M_tmp = 3 * i + 1;
      a_up = tmp_1[M_tmp];
      M_tmp_0 = 3 * i + 2;
      vote_0 = tmp_1[M_tmp_0];
      for (nz = 0; nz < 3; nz++) {
        vote_1 = rtDW->s_P[3 * i + nz];
        S_tmp_1 += tmp_0[3 * nz] * vote_1;
        a_up += tmp_0[3 * nz + 1] * vote_1;
        vote_0 += tmp_0[3 * nz + 2] * vote_1;
      }

      tmp_1[M_tmp_0] = vote_0;
      tmp_1[M_tmp] = a_up;
      tmp_1[3 * i] = S_tmp_1;
    }

    memcpy(&rtDW->s_P[0], &tmp_1[0], 9U * sizeof(real_T));
  }

  if (baro_new) {
    sc = mag - rtDW->s_x[0];
  }

  if (baro_new && rtDW->b_on) {
    S_tmp[0] = 1;
    S_tmp_0[0] = 1;
    M_1[0] = 0.0;
    S_tmp[1] = 0;
    S_tmp_0[1] = 0;
    M_1[1] = 0.0;
    S_tmp[2] = 0;
    S_tmp_0[2] = 0;
    M_1[2] = 0.0;
    vote_0 = 0.0;
    for (i = 0; i < 3; i++) {
      S_tmp_1 = (rtDW->s_P[3 * i + 1] * 0.0 + (rtDW->s_P[3 * i] + M_1[i])) +
        rtDW->s_P[3 * i + 2] * 0.0;
      M_1[i] = S_tmp_1;
      vote_0 += S_tmp_1 * (real_T)S_tmp[i];
    }

    for (i = 0; i < 3; i++) {
      a_up = ((rtDW->s_P[i + 3] * 0.0 + rtDW->s_P[i]) + rtDW->s_P[i + 6] * 0.0) /
        (vote_0 + 9.0);
      vote[i] = a_up;
      rtDW->s_x[i] += a_up * sc;
    }

    eye(b_a);
    a_up = vote[0];
    vote_0 = vote[1];
    vote_1 = vote[2];
    for (i = 0; i < 3; i++) {
      o_idx_0 = S_tmp_0[i];
      tmp_0[3 * i] = b_a[3 * i] - a_up * (real_T)o_idx_0;
      tmp_1[3 * i] = 0.0;
      M_tmp = 3 * i + 1;
      tmp_0[M_tmp] = b_a[M_tmp] - vote_0 * (real_T)o_idx_0;
      tmp_1[M_tmp] = 0.0;
      M_tmp = 3 * i + 2;
      tmp_0[M_tmp] = b_a[M_tmp] - vote_1 * (real_T)o_idx_0;
      tmp_1[M_tmp] = 0.0;
    }

    for (i = 0; i < 3; i++) {
      S_tmp_1 = tmp_1[3 * i];
      M_tmp = 3 * i + 1;
      a_up = tmp_1[M_tmp];
      M_tmp_0 = 3 * i + 2;
      vote_0 = tmp_1[M_tmp_0];
      for (nz = 0; nz < 3; nz++) {
        vote_1 = rtDW->s_P[3 * i + nz];
        S_tmp_1 += tmp_0[3 * nz] * vote_1;
        a_up += tmp_0[3 * nz + 1] * vote_1;
        vote_0 += tmp_0[3 * nz + 2] * vote_1;
      }

      tmp_1[M_tmp_0] = vote_0;
      tmp_1[M_tmp] = a_up;
      tmp_1[3 * i] = S_tmp_1;
    }

    memcpy(&rtDW->s_P[0], &tmp_1[0], 9U * sizeof(real_T));
  }

  for (i = 0; i < 3; i++) {
    b_a[3 * i] = (rtDW->s_P[3 * i] + rtDW->s_P[i]) * 0.5;
    M_tmp = 3 * i + 1;
    b_a[M_tmp] = (rtDW->s_P[i + 3] + rtDW->s_P[M_tmp]) * 0.5;
    M_tmp = 3 * i + 2;
    b_a[M_tmp] = (rtDW->s_P[i + 6] + rtDW->s_P[M_tmp]) * 0.5;
  }

  memcpy(&rtDW->s_P[0], &b_a[0], 9U * sizeof(real_T));
  rtDW->s_vE[2] = -rtDW->s_x[1];
  a_up = 0.0;
  vote_0 = 0.0;
  vote_1 = 0.0;
  for (i = 0; i < 3; i++) {
    S_tmp_1 = rtDW->s_vE[i];
    a_up += V[3 * i] * S_tmp_1;
    vote_0 += V[3 * i + 1] * S_tmp_1;
    vote_1 += V[3 * i + 2] * S_tmp_1;
  }

  vote[2] = vote_1;
  vote[1] = vote_0;
  vote[0] = a_up;
  if (tmp_2 || first_baro) {
    rtDW->h_imu = rtDW->s_x[0];
    if (tmp_2) {
      rtDW->v_imu = 0.0;
    }
  } else {
    rtDW->v_imu -= (vote_tmp + 9.80665) * 0.001;
    rtDW->h_imu += rtDW->v_imu * 0.001;
  }

  vote_tmp = norm(vote);
  rtDW->mach = vote_tmp / interp1_f(fmin(fmax(rtDW->s_x[0], 0.0), 86000.0));
  rtDW->m_h = rtDW->s_x[0];
  S_tmp_1 = 0.0;
  for (i = 0; i < 3; i++) {
    S_tmp_1 += vote_tmp_tmp[3 * i + 2] * vote[i];
  }

  rtDW->m_v = -S_tmp_1;
  rtDW->m_spd = vote_tmp;
  memcpy(&rtDW->y_last[0], &y[0], 21U * sizeof(real_T));
  x_est[0] = -rtDW->s_x[0];
  x_est[1] = a_up;
  x_est[2] = vote_0;
  x_est[3] = vote_1;
  x_est[4] = rtDW->s_q[0];
  x_est[5] = rtDW->s_q[1];
  x_est[6] = rtDW->s_q[2];
  x_est[7] = rtDW->s_q[3];
  x_est[11] = in_range;
  x_est[8] = w_idx_0;
  y_0[0] = valid[0];
  use[0] = valid[1];
  y_1[0] = valid[2];
  x_est[9] = w_idx_1;
  y_0[1] = valid[3];
  use[1] = valid[4];
  y_1[1] = valid[5];
  x_est[10] = w_idx_2;
  y_0[2] = valid[6];
  use[2] = valid[7];
  y_1[2] = valid[8];
  for (i = 0; i < 6; i++) {
    fl_0[i] = fl[i] * m[i];
  }

  est_log[0] = mag;
  est_log[1] = rtDW->h_imu;
  est_log[2] = rtDW->s_x[0];
  est_log[3] = (rtDW->b_on && valid_0);
  est_log[4] = sc;
  est_log[5] = rtDW->mach;
  est_log[6] = combineVectorElements(y_0);
  est_log[7] = combineVectorElements(use);
  est_log[8] = combineVectorElements(y_1);
  est_log[9] = in_range;
  est_log[10] = rtDW->launched;
  est_log[11] = rtDW->t_fl;
  est_log[12] = norm(rtDW->s_bg);
  est_log[13] = rtDW->s_P[4];
  est_log[14] = sum_k(fl_0);
  est_log[15] = rtDW->b_spk;
  est_log[16] = margin;
  est_log[17] = rtDW->b_res;
  est_log[18] = hdot_b;
  est_log[19] = v_win;
}

/* Function for MATLAB Function: '<Root>/Controller' */
static real_T interp1_fg(real_T varargin_3)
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

/* Function for MATLAB Function: '<Root>/Controller' */
static void rollFDIR(const real_T x[12], real_T delta_prev, boolean_T enable,
                     real_T *a_scale, real_T fdir_log[5], DW *rtDW)
{
  real_T Cla_c;
  real_T V;
  real_T a_model;
  real_T alt;
  real_T kr;
  if (!enable) {
    rtDW->n = 0.0;
    rtDW->u_sum = 0.0;
    rtDW->have_prev = false;
    rtDW->num = 0.05;
    rtDW->den = 0.05;
    rtDW->k_hat = 1.0;
    rtDW->mode = 1.0;
    rtDW->timer = 0.0;
    rtDW->sat_t = 0.0;
    rtDW->sat_off = 0.0;
    rtDW->t_gap = 1.0E+9;
    rtDW->t_upd = 0.0;
    rtDW->probe = false;
    *a_scale = 1.0;
    fdir_log[0] = 1.0;
    fdir_log[1] = 1.0;
    fdir_log[2] = 0.0;
    fdir_log[3] = 0.0;
    fdir_log[4] = 0.0;
  } else {
    alt = fmin(fmax(-x[0], 0.0), 86000.0);
    V = fmax(sqrt((x[1] * x[1] + x[2] * x[2]) + x[3] * x[3]), 1.0);
    Cla_c = V / interp1_f(alt);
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

    a_model = 0.5 * interp1_fg(alt) * (V * V) * (-0.1892 * Cla_c) *
      0.0017798550000000001 / 0.53598035;
    if (fabs(a_model) < 1.0) {
      a_model = -1.0;
    }

    if (rtDW->n == 0.0) {
      rtDW->p_start = x[10];
    }

    rtDW->t_gap += 0.001;
    rtDW->t_upd += 0.001;
    rtDW->u_sum += a_model * delta_prev;
    rtDW->n++;
    alt = 0.0;
    V = rtDW->pdot_prev;
    Cla_c = rtDW->u_prev;
    if (rtDW->n >= 20.0) {
      V = (x[10] - rtDW->p_start) / 0.02;
      Cla_c = rtDW->u_sum / 20.0;
      if (rtDW->have_prev) {
        alt = Cla_c - rtDW->u_prev;
        if (fabs(alt) > 0.05) {
          rtDW->num = (V - rtDW->pdot_prev) * alt + 0.98 * rtDW->num;
          rtDW->den = 0.98 * rtDW->den + alt * alt;
          rtDW->k_hat = rtDW->num / rtDW->den;
          rtDW->t_upd = 0.0;
        }
      }

      rtDW->pdot_prev = V;
      rtDW->u_prev = Cla_c;
      rtDW->have_prev = true;
      rtDW->n = 0.0;
      rtDW->u_sum = 0.0;
    }

    rtDW->probe = (((!rtDW->probe) || (!(rtDW->mode * rtDW->k_hat > 0.15))) &&
                   rtDW->probe);
    kr = -0.2;
    if (rtDW->probe) {
      kr = -0.15;
    }

    if (!(rtDW->mode == 0.0)) {
      if (rtDW->mode == 1.0) {
        if (rtDW->k_hat < kr) {
          rtDW->timer += 0.001;
        } else {
          rtDW->timer = 0.0;
        }

        if (rtDW->timer >= 0.1) {
          rtDW->timer = 0.0;
          rtDW->probe = false;
          rtDW->mode = -1.0;
          rtDW->num = rtDW->k_hat * 0.05;
          rtDW->den = 0.05;
        }
      } else {
        if (rtDW->k_hat > -kr) {
          rtDW->timer += 0.001;
        } else {
          rtDW->timer = 0.0;
        }

        if (rtDW->timer >= 0.1) {
          rtDW->mode = 1.0;
          rtDW->timer = 0.0;
          rtDW->probe = false;
          rtDW->num = rtDW->k_hat * 0.05;
          rtDW->den = 0.05;
        }
      }
    }

    if ((rtDW->mode != 0.0) && (fabs(delta_prev) >= 0.17453292419943295) &&
        (rtDW->mode * a_model * delta_prev * x[10] < 0.0) && (rtDW->t_gap >= 0.5))
    {
      if (rtDW->sat_t == 0.0) {
        rtDW->sat_p0 = fabs(x[10]);
      }

      rtDW->sat_t += 0.001;
      rtDW->sat_off = 0.0;
      a_model = fabs(x[10]) - rtDW->sat_p0;
      if (((rtDW->sat_t >= 0.3) && (a_model > 0.5)) || (((rtDW->mode *
             rtDW->k_hat < 0.15) || (rtDW->t_upd >= 0.5)) && (rtDW->sat_t >= 0.1)
           && (a_model > 0.05))) {
        rtDW->mode = -rtDW->mode;
        rtDW->timer = 0.0;
        rtDW->sat_t = 0.0;
        rtDW->t_gap = 0.0;
        rtDW->probe = true;
        rtDW->num = 0.0;
        rtDW->den = 0.05;
        rtDW->k_hat = 0.0;
      }
    } else if (rtDW->sat_t > 0.0) {
      rtDW->sat_off += 0.001;
      if (rtDW->sat_off >= 0.1) {
        rtDW->sat_t = 0.0;
        rtDW->sat_off = 0.0;
      }
    }

    *a_scale = rtDW->mode;
    fdir_log[0] = rtDW->k_hat;
    fdir_log[1] = rtDW->mode;
    fdir_log[2] = V;
    fdir_log[3] = Cla_c;
    fdir_log[4] = alt;
  }
}

/* Model step function */
void CanardControllerTest_step(RT_MODEL *const rtM, ExtU *rtU, ExtY *rtY)
{
  DW *rtDW = rtM->dwork;
  real_T tmp[87];
  real_T y[21];
  real_T x_ctl[12];
  real_T c_a[7];
  real_T Kp;
  real_T alt;
  real_T b_V;
  real_T delta;
  real_T delta_unsat;
  real_T h;
  real_T qbar_s;
  real_T r;
  real_T s_q;
  int32_T ibcol;
  int32_T k;
  int32_T n;
  boolean_T enable;
  static const real_T b_y[87] = { 101325.0, 89874.45516, 79495.00908,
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

  /* MATLAB Function: '<Root>/Controller' incorporates:
   *  Outport: '<Root>/x_est'
   */
  rtDW->ph = -rtDW->ph;
  h = fmin(fmax(rtU->h_pad, 0.0), 86000.0);
  for (n = 0; n < 87; n++) {
    tmp[n] = 1000.0 * (real_T)n;
  }

  n = bsearch(tmp, h) - 1;
  r = 1000.0 * (real_T)n;
  r = (h - r) / ((real_T)(n + 1) * 1000.0 - r);
  if (r == 0.0) {
    r = b_y[n];
  } else if (r == 1.0) {
    r = b_y[n + 1];
  } else if (b_y[n + 1] == b_y[n]) {
    r = b_y[n];
  } else {
    r = (1.0 - r) * b_y[n] + b_y[n + 1] * r;
  }

  c_a[0] = rtU->f_B[0];
  c_a[3] = rtU->w_B[0];
  c_a[1] = rtU->f_B[1];
  c_a[4] = rtU->w_B[1];
  c_a[2] = rtU->f_B[2];
  c_a[5] = rtU->w_B[2];
  c_a[6] = 0.01 * rtDW->ph + r;
  for (n = 0; n < 3; n++) {
    ibcol = n * 7;
    for (k = 0; k < 7; k++) {
      y[ibcol + k] = c_a[k];
    }
  }

  stateEstimator(y, rtY->x_est, rtY->est_log, rtDW);
  memcpy(&x_ctl[0], &rtY->x_est[0], 12U * sizeof(real_T));
  if (rtU->bench_speed > 0.0) {
    x_ctl[0] = -h;
    x_ctl[1] = 0.0;
    x_ctl[2] = 0.0;
    x_ctl[3] = -rtU->bench_speed;
  }

  if (x_ctl[11] < 0.5) {
    enable = false;
  } else if (x_ctl[3] > -10.0) {
    enable = false;
  } else {
    h = fmax(sqrt((x_ctl[1] * x_ctl[1] + x_ctl[2] * x_ctl[2]) + x_ctl[3] *
                  x_ctl[3]), 1.0);
    enable = !(0.5 * interp1_fg(fmin(fmax(-x_ctl[0], 0.0), 86000.0)) * (h * h) <
               1000.0);
  }

  rollFDIR(x_ctl, rtDW->delta_prev, (enable && (rtU->fdir_enable > 0.5)), &h,
           rtY->fdir_log, rtDW);

  /* Outport: '<Root>/a_scale' incorporates:
   *  MATLAB Function: '<Root>/Controller'
   */
  rtY->a_scale = h;

  /* MATLAB Function: '<Root>/Controller' */
  if (h != rtDW->a_scale_prev) {
    rtDW->I = 0.0;
  }

  rtDW->a_scale_prev = h;
  alt = fmin(fmax(-x_ctl[0], 0.0), 86000.0);
  b_V = fmax(sqrt((x_ctl[1] * x_ctl[1] + x_ctl[2] * x_ctl[2]) + x_ctl[3] *
                  x_ctl[3]), 1.0);
  r = b_V / interp1_f(alt);
  alt = 0.5 * interp1_fg(alt) * (b_V * b_V);
  if (r <= 1.0) {
    b_V = 17.575563093622794 / ((sqrt(1.0 - r * r) * 1.310719131614654 + 1.8) *
      2.3732919254658382);
  } else if (r <= 1.7370144450514313) {
    b_V = 0.70408234644905543 / (1.0 / tan(acos(1.0 / r)));
    b_V = 13.898028450485839 / (((2.26 * b_V + 0.38) - b_V * b_V * 0.86) * b_V +
      3.1415926535897931);
  } else {
    b_V = 4.0 / sqrt(r * r - 1.0);
  }

  b_V = -0.1892 * b_V * alt * 0.0017798550000000001 / 0.53598035;
  if (fabs(b_V) < 1.0) {
    b_V = -1.0;
  }

  b_V *= h;
  if ((!enable) || (h == 0.0)) {
    rtDW->I = 0.0;
    if ((x_ctl[11] < 0.5) || (h == 0.0)) {
      delta = 0.0;
      rtDW->fade_t = 0.5;
    } else {
      if (rtDW->fade_t == 0.0) {
        rtDW->fade_from = rtDW->delta_prev_f;
      }

      rtDW->fade_t = fmin(rtDW->fade_t + 0.001, 0.5);
      delta = (1.0 - rtDW->fade_t / 0.5) * rtDW->fade_from;
    }

    rtDW->delta_prev_f = delta;

    /* Outport: '<Root>/ctrl_log' */
    rtY->ctrl_log[0] = 0.0;
    rtY->ctrl_log[1] = delta;
    rtY->ctrl_log[2] = 0.0;
    rtY->ctrl_log[3] = b_V;
    rtY->ctrl_log[4] = 0.0;
    rtY->ctrl_log[5] = alt;
    rtY->ctrl_log[6] = r;
    rtY->ctrl_log[7] = x_ctl[10];
    rtY->ctrl_log[8] = enable;
    rtY->ctrl_log[9] = h;
  } else {
    s_q = fmin(1.0, alt / 5000.0);
    Kp = 36.7 * s_q;
    s_q = s_q * s_q * 337.0;
    qbar_s = fmax(alt, 1.0);
    if (rtDW->fade_t > 0.0) {
      if (rtDW->delta_prev_f != 0.0) {
        rtDW->I = -b_V * rtDW->delta_prev_f / qbar_s;
      }

      rtDW->fade_t = 0.0;
    }

    rtDW->I += s_q * x_ctl[10] / qbar_s * 0.001;
    Kp *= x_ctl[10];
    delta_unsat = -(qbar_s * rtDW->I + Kp) / b_V;
    delta = fmin(fmax(fmin(fmax(delta_unsat, rtDW->delta_prev_f -
      0.0078539816339744835), rtDW->delta_prev_f + 0.0078539816339744835),
                      -0.17453292519943295), 0.17453292519943295);
    if ((delta != delta_unsat) && (s_q > 0.0)) {
      rtDW->I = -(b_V * delta + Kp) / qbar_s;
    }

    rtDW->delta_prev_f = delta;

    /* Outport: '<Root>/ctrl_log' */
    rtY->ctrl_log[0] = delta_unsat;
    rtY->ctrl_log[1] = delta;
    rtY->ctrl_log[2] = rtDW->I;
    rtY->ctrl_log[3] = b_V;
    rtY->ctrl_log[4] = 0.0;
    rtY->ctrl_log[5] = alt;
    rtY->ctrl_log[6] = r;
    rtY->ctrl_log[7] = x_ctl[10];
    rtY->ctrl_log[8] = 1.0;
    rtY->ctrl_log[9] = h;
  }

  /* Outport: '<Root>/delta_cmd' incorporates:
   *  MATLAB Function: '<Root>/Controller'
   */
  rtY->delta_cmd = delta;

  /* MATLAB Function: '<Root>/Controller' */
  rtDW->delta_prev = delta;

  /* Outport: '<Root>/enable' incorporates:
   *  MATLAB Function: '<Root>/Controller'
   */
  rtY->enable = enable;
}

/* Model initialize function */
void CanardControllerTest_initialize(RT_MODEL *const rtM, ExtU *rtU, ExtY *rtY)
{
  DW *rtDW = rtM->dwork;

  /* Registration code */

  /* states (dwork) */
  (void) memset((void *)rtDW, 0,
                sizeof(DW));

  /* external inputs */
  (void)memset(rtU, 0, sizeof(ExtU));

  /* external outputs */
  (void)memset(rtY, 0, sizeof(ExtY));

  /* SystemInitialize for MATLAB Function: '<Root>/Controller' */
  rtDW->s_q[0] = 1.0;
  rtDW->s_q[1] = 0.0;
  rtDW->s_q[2] = 0.0;
  rtDW->s_q[3] = 0.0;
  rtDW->y_last_not_empty = false;
  rtDW->s_x_not_empty = false;
  memset(&rtDW->n_same[0], 0, 9U * sizeof(real_T));
  rtDW->out[0] = false;
  rtDW->out[1] = false;
  rtDW->out[2] = false;
  rtDW->launched = false;
  rtDW->t_fl = 0.0;
  rtDW->mach = 0.0;
  rtDW->h_imu = 0.0;
  rtDW->v_imu = 0.0;
  rtDW->h_init = false;
  rtDW->b_on = true;
  rtDW->b_watch = 0.0;
  rtDW->b_toff = 0.0;
  rtDW->b_D = 0.0;
  rtDW->b_spk = 0.0;
  rtDW->b_res = 0.0;
  rtDW->m_h = 0.0;
  rtDW->m_v = 0.0;
  rtDW->m_spd = 0.0;
  memset(&rtDW->buf_h[0], 0, 200U * sizeof(real_T));
  memset(&rtDW->buf_v[0], 0, 200U * sizeof(real_T));
  memset(&rtDW->buf_s[0], 0, 200U * sizeof(real_T));
  rtDW->s_vE[0] = 0.0;
  rtDW->s_vE[1] = 0.0;
  rtDW->s_vE[2] = 0.0;
  memset(&rtDW->s_P[0], 0, 9U * sizeof(real_T));
  rtDW->s_P[0] = 25.0;
  rtDW->s_bg[0] = 0.0;
  rtDW->s_P[4] = 0.01;
  rtDW->s_bg[1] = 0.0;
  rtDW->s_P[8] = 0.0;
  rtDW->s_bg[2] = 0.0;
  rtDW->n = 0.0;
  rtDW->p_start = 0.0;
  rtDW->u_sum = 0.0;
  rtDW->pdot_prev = 0.0;
  rtDW->u_prev = 0.0;
  rtDW->num = 0.05;
  rtDW->den = 0.05;
  rtDW->k_hat = 1.0;
  rtDW->mode = 1.0;
  rtDW->timer = 0.0;
  rtDW->have_prev = false;
  rtDW->sat_t = 0.0;
  rtDW->sat_p0 = 0.0;
  rtDW->sat_off = 0.0;
  rtDW->t_gap = 1.0E+9;
  rtDW->t_upd = 0.0;
  rtDW->probe = false;
  rtDW->I = 0.0;
  rtDW->delta_prev_f = 0.0;
  rtDW->a_scale_prev = 1.0;
  rtDW->fade_from = 0.0;
  rtDW->fade_t = 0.0;
  rtDW->delta_prev = 0.0;
  rtDW->ph = 1.0;
}

/*
 * File trailer for generated code.
 *
 * [EOF]
 */
