#ifndef MOCK_PLATFORM_TIME_H
#define MOCK_PLATFORM_TIME_H

#include <stdint.h>

#include "platform_time.h"

/* Reset mock state */
void mock_time_reset(void);

/* Configure virtual time */
void mock_time_set_us(uint64_t us);

void mock_time_advance_us(uint64_t us);
void mock_time_advance_ms(uint32_t ms);

/* Inspect virtual time */
uint64_t mock_time_get_total_us(void);

/* Inspect delay statistics */
uint32_t mock_time_get_delay_us_count(void);
uint32_t mock_time_get_delay_ms_count(void);

uint32_t mock_time_get_last_delay_us(void);
uint32_t mock_time_get_last_delay_ms(void);

uint64_t mock_time_get_total_delay_us(void);

#endif /* MOCK_PLATFORM_TIME_H */