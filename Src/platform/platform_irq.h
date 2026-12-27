#ifndef PLATFORM_IRQ_H
#define PLATFORM_IRQ_H

#include <stdint.h>

uint32_t platform_enter_critical(void);
void platform_exit_critical(uint32_t state);

#endif /* PLATFORM_IRQ_H */