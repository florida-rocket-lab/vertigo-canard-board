#include "mock_platform_irq.h"

#define MOCK_IRQ_MAX_DEPTH 16u

/* Simulated PRIMASK register */
static uint32_t primask;

/* Critical section state */
static uint32_t saved_states[MOCK_IRQ_MAX_DEPTH];
static uint32_t critical_depth;

/* Statistics */
static uint32_t enter_count;
static uint32_t exit_count;

/* Error state */
static bool mock_error;

/* Public mock functions */

void mock_irq_reset(void)
{
    primask = 0u;

    critical_depth = 0u;
    enter_count = 0u;
    exit_count = 0u;

    mock_error = false;
}

void mock_irq_set_enabled(bool enabled)
{
    if (critical_depth != 0u)
    {
        mock_error = true;
        return;
    }

    primask = enabled ? 0u : 1u;
}

bool mock_irq_is_enabled(void)
{
    return primask == 0u;
}

bool mock_irq_has_error(void)
{
    return mock_error;
}

uint32_t mock_irq_get_enter_count(void)
{
    return enter_count;
}

uint32_t mock_irq_get_exit_count(void)
{
    return exit_count;
}

uint32_t mock_irq_get_critical_depth(void)
{
    return critical_depth;
}

/* Platform IRQ implementations */

uint32_t platform_enter_critical(void)
{
    uint32_t previous_state = primask;

    ++enter_count;

    if (critical_depth >= MOCK_IRQ_MAX_DEPTH)
    {
        mock_error = true;
        primask = 1u;
        return previous_state;
    }

    saved_states[critical_depth] = previous_state;

    ++critical_depth;

    primask = 1u;

    return previous_state;
}

void platform_exit_critical(uint32_t state)
{
    ++exit_count;

    if (critical_depth == 0u)
    {
        mock_error = true;
        return;
    }

    --critical_depth;

    if (state != saved_states[critical_depth])
    {
        mock_error = true;
    }

    if (state > 1u)
    {
        mock_error = true;
    }

    primask = state & 1u;
}