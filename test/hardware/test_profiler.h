#ifndef TEST_PROFILER_H
#define TEST_PROFILER_H

#include <stdint.h>
#include "stm32h7xx.h"

typedef struct
{
    uint32_t start_cycles;
    uint32_t min_cycles;
    uint32_t max_cycles;
    uint64_t total_cycles;
    uint32_t sample_count;
    uint32_t threshold_cycles;
    uint32_t threshold_violations;
    uint32_t core_clock_hz;
} test_profiler_t;

/* A zero threshold disables threshold checking. */
void test_profiler_init(test_profiler_t *profiler, uint32_t threshold_us);
void test_profiler_reset(test_profiler_t *profiler);
void test_profiler_print(const test_profiler_t *profiler);

static inline void test_profiler_start(test_profiler_t *profiler)
{
    __COMPILER_BARRIER();
    profiler->start_cycles = DWT->CYCCNT;
    __COMPILER_BARRIER();
}

static inline void test_profiler_record(
    test_profiler_t *profiler,
    uint32_t elapsed_cycles)
{
    if (elapsed_cycles < profiler->min_cycles)
    {
        profiler->min_cycles = elapsed_cycles;
    }

    if (elapsed_cycles > profiler->max_cycles)
    {
        profiler->max_cycles = elapsed_cycles;
    }

    profiler->total_cycles += elapsed_cycles;
    ++profiler->sample_count;

    if (profiler->threshold_cycles != 0u &&
        elapsed_cycles > profiler->threshold_cycles)
    {
        ++profiler->threshold_violations;
    }
}

static inline void test_profiler_stop(test_profiler_t *profiler)
{
    __COMPILER_BARRIER();
    uint32_t elapsed = DWT->CYCCNT - profiler->start_cycles;
    __COMPILER_BARRIER();

    test_profiler_record(profiler, elapsed);
}

#endif
