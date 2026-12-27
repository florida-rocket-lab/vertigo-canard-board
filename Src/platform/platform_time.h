#ifndef PLATFORM_TIME_H
#define PLATFORM_TIME_H

#include <stdint.h>

uint32_t platform_get_time_us(void);
uint32_t platform_get_time_ms(void);

void platform_delay_us(uint32_t us);
void platform_delay_ms(uint32_t ms);

#endif