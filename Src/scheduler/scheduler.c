#include "scheduler.h"
#include "tim.h"
#include "debug_printf.h"

void do_task(void)
{
    return;
}

void scheduler_init()
{
    init_tasks();
    HAL_TIM_Base_Start(&htim2);
}

void run_scheduler(void)
{
    for (int i = 0; i < MAX_TASKS; i++)
    {
        task_block_s *task = get_task(i);
        if (task != NULL && task->state == TASK_READY)
        {
            uint32_t curr_time = __HAL_TIM_GET_COUNTER(&htim2);
            bool task_runnable = (curr_time - task->prev_run_time) >= task->scheduled_run_time;
            if (task_runnable)
            {
                task->state = TASK_RUNNING;
                task->prev_run_time += task->scheduled_run_time;
                task->task_func();
                // DEBUG_PRINTF("Task %d finished executing at time %ld\n", i, __HAL_TIM_GET_COUNTER(&htim2));
                task->state = TASK_READY;
            }
        }
    }
}