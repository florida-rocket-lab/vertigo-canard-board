#include "test_profiler.h"
#include <stdio.h>
#include <inttypes.h>

void test_profiler_init(test_profiler_t *profiler, uint32_t threshold_us)
{
    /* Enable tracing and cycle counting without resetting a shared counter. */
    CoreDebug->DEMCR |= CoreDebug_DEMCR_TRCENA_Msk;
    DWT->CTRL |= DWT_CTRL_CYCCNTENA_Msk;
    __DSB();
    __ISB();

    profiler->core_clock_hz = SystemCoreClock;

    const uint64_t cycles =
        ((uint64_t)threshold_us * profiler->core_clock_hz) / 1000000u;

    profiler->threshold_cycles = cycles > UINT32_MAX
                                     ? UINT32_MAX
                                     : (uint32_t)cycles;

    test_profiler_reset(profiler);
}

void test_profiler_reset(test_profiler_t *profiler)
{
    profiler->start_cycles = 0u;
    profiler->min_cycles = UINT32_MAX;
    profiler->max_cycles = 0u;
    profiler->total_cycles = 0u;
    profiler->sample_count = 0u;
    profiler->threshold_violations = 0u;
}

/* Print microseconds to three decimal places without float printf support. */
static void print_time(const char *label, uint64_t cycles, uint32_t hz)
{
    const uint64_t ns = (cycles / hz) * 1000000000ull + (cycles % hz) * 1000000000ull / hz;
    printf("%s: %" PRIu32 ".%03" PRIu32 " us\n", label,
           (uint32_t)(ns / 1000u), (uint32_t)(ns % 1000u));
}

void test_profiler_print(const test_profiler_t *profiler)
{
    printf("--- Performance statistics ---\n");
    printf("Samples: %" PRIu32 "\n", profiler->sample_count);

    if (profiler->sample_count == 0u || profiler->core_clock_hz == 0u)
    {
        printf("No valid timing statistics.\n");
        return;
    }

    print_time("Minimum", profiler->min_cycles, profiler->core_clock_hz);
    print_time("Maximum", profiler->max_cycles, profiler->core_clock_hz);
    print_time("Average", profiler->total_cycles / profiler->sample_count,
               profiler->core_clock_hz);

    if (profiler->threshold_cycles != 0u)
    {
        print_time("Threshold", profiler->threshold_cycles,
                   profiler->core_clock_hz);
        printf("Violations: %" PRIu32 "\n", profiler->threshold_violations);
    }
    else
    {
        printf("Threshold: disabled\n");
    }
}
