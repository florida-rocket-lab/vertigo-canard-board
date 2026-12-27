#include "mock_platform_time.h"

#define US_PER_MS 1000ull

/* Virtual clock */
static uint64_t current_time_us;

/* Delay statistics */
static uint32_t delay_us_count;
static uint32_t delay_ms_count;

static uint32_t last_delay_us;
static uint32_t last_delay_ms;

static uint64_t total_delay_us;

/* Public mock functions */

void mock_time_reset(void)
{
    current_time_us = 0u;

    delay_us_count = 0u;
    delay_ms_count = 0u;

    last_delay_us = 0u;
    last_delay_ms = 0u;

    total_delay_us = 0u;
}

void mock_time_set_us(uint64_t us)
{
    current_time_us = us;
}

void mock_time_advance_us(uint64_t us)
{
    current_time_us += us;
}

void mock_time_advance_ms(uint32_t ms)
{
    current_time_us += (uint64_t)ms * US_PER_MS;
}

uint64_t mock_time_get_total_us(void)
{
    return current_time_us;
}

uint32_t mock_time_get_delay_us_count(void)
{
    return delay_us_count;
}

uint32_t mock_time_get_delay_ms_count(void)
{
    return delay_ms_count;
}

uint32_t mock_time_get_last_delay_us(void)
{
    return last_delay_us;
}

uint32_t mock_time_get_last_delay_ms(void)
{
    return last_delay_ms;
}

uint64_t mock_time_get_total_delay_us(void)
{
    return total_delay_us;
}

/* Platform time implementations */

uint32_t platform_get_time_us(void)
{
    return (uint32_t)current_time_us;
}

uint32_t platform_get_time_ms(void)
{
    return (uint32_t)(current_time_us / US_PER_MS);
}

void platform_delay_us(uint32_t us)
{
    ++delay_us_count;

    last_delay_us = us;
    total_delay_us += us;

    mock_time_advance_us(us);
}

void platform_delay_ms(uint32_t ms)
{
    ++delay_ms_count;

    last_delay_ms = ms;
    total_delay_us += (uint64_t)ms * US_PER_MS;

    mock_time_advance_ms(ms);
}