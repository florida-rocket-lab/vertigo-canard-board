#include "controller_service.h"
#include "canard_api.h"
#include "tim.h"

void controller_service_task()
{
    canard_control_step(__HAL_TIM_GET_COUNTER(&htim2));
}
