#include "platform_irq.h"
#include "stm32h7xx_hal.h"

uint32_t platform_enter_critical(void)
{
    uint32_t primask = __get_PRIMASK();
    __disable_irq();

    return primask;
}

void platform_exit_critical(uint32_t state)
{
    __set_PRIMASK(state);
}