#ifndef TASKS_H
#define TASKS_H

#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>

#define MAX_TASKS 10

typedef enum
{
    TASK_READY = 0,
    TASK_RUNNING = 1,
    TASK_BLOCKED = 2,
    NULL_TASK = 3,
    TASK_OFF = 4
} task_state_t;

typedef void (*task_func_t)(void);

typedef struct
{
    uint32_t prev_run_time;
    uint32_t scheduled_run_time;
    task_func_t task_func;
    task_state_t state;
} task_block_s;

extern task_block_s tasks[MAX_TASKS];

void init_tasks(void);

bool add_task(task_func_t task_func, uint32_t scheduled_run_time, uint8_t task_id);

bool remove_task(uint8_t task_id);

bool set_task_state(uint8_t task_id, task_state_t new_state);

task_block_s *get_task(uint8_t task_id);

#endif