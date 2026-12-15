#include "canards_controller.h"
#include "CanardControllerTest.h"

static RT_MODEL rtM;
static DW rtDW;  /* Observable states */
static ExtU rtU; /* External inputs */
static ExtY rtY; /* External outputs */

controller_result_t controller_init()
{
    /* Pack model data into RTM */
    rtM.dwork = &rtDW;

    /* Initialize model */
    CanardControllerTest_initialize(&rtM, &rtU, &rtY);

    return CONTROLLER_SUCCESSFUL;
}

controller_result_t controller_step()
{
    static boolean_T OverrunFlag = false;

    /* Disable interrupts here */

    /* Check for overrun */
    if (OverrunFlag)
    {
        rtmSetErrorStatus(&rtM, "Overrun");
        return CONTROLLER_FAIL;
    }

    OverrunFlag = true;

    /* Save FPU context here (if necessary) */
    /* Re-enable timer or interrupt here */
    /* Set model inputs here */

    /* Step the model */
    CanardControllerTest_step(&rtM, &rtU, &rtY);

    /* Get model outputs here */

    /* Indicate task complete */
    OverrunFlag = false;

    /* Disable interrupts here */
    /* Restore FPU context here (if necessary) */
    /* Enable interrupts here */

    return CONTROLLER_SUCCESSFUL;
}