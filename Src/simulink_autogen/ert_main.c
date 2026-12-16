// /*
//  * Sponsored License - for use in support of a program or activity
//  * sponsored by MathWorks.  Not for government, commercial or other
//  * non-sponsored organizational use.
//  *
//  * File: ert_main.c
//  *
//  * Code generated for Simulink model 'CanardControllerAsync'.
//  *
//  * Model version                  : 1.1
//  * Simulink Coder version         : 25.2 (R2025b) 28-Jul-2025
//  * C/C++ source code generated on : Wed Dec 16 00:36:42 2026
//  *
//  * Target selection: ert.tlc
//  * Embedded hardware selection: ARM Compatible->ARM Cortex-M
//  * Code generation objectives:
//  *    1. Execution efficiency
//  *    2. RAM efficiency
//  * Validation result: Not run
//  */

// #include <stdio.h>
// #include "CanardControllerAsync.h"     /* Model header file */

// /* Example use case for call to exported function: canard_call */
// extern void sample_usage_canard_call(void);
// void sample_usage_canard_call(void)
// {
//   /* Set task inputs here */

//   /* Call to exported function */
//   canard_call();

//   /* Read function outputs here */
// }

// /*
//  * The example main function illustrates what is required by your
//  * application code to initialize, execute, and terminate the generated code.
//  * Attaching exported functions to a real-time clock is target specific.
//  */
// int_T main(int_T argc, const char *argv[])
// {
//   /* Unused arguments */
//   (void)(argc);
//   (void)(argv);

//   /* Initialize model */
//   CanardControllerAsync_initialize();
//   while (rtmGetErrorStatus(rtM) == (NULL)) {
//     /*  Perform application tasks here. */
//   }

//   return 0;
// }

// /*
//  * File trailer for generated code.
//  *
//  * [EOF]
//  */
