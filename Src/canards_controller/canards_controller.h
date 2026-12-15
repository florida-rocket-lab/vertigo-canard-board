#ifndef CANARDS_CONTROLLER_H
#define CANARDS_CONTROLLER_H

typedef enum
{
    CONTROLLER_SUCCESSFUL,
    CONTROLLER_FAIL
} controller_result_t;

controller_result_t controller_init();
controller_result_t controller_step();

#endif /* CANARDS_CONTROLLER_H */