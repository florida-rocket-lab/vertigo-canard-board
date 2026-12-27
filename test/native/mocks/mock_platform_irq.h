#ifndef MOCK_PLATFORM_IRQ_H
#define MOCK_PLATFORM_IRQ_H

#include <stdint.h>
#include <stdbool.h>

#include "platform_irq.h"

/* Reset mock state */
void mock_irq_reset(void);

/* Configure interrupt state */
void mock_irq_set_enabled(bool enabled);

/* Inspect interrupt state */
bool mock_irq_is_enabled(void);
bool mock_irq_has_error(void);

/* Inspect critical section statistics */
uint32_t mock_irq_get_enter_count(void);
uint32_t mock_irq_get_exit_count(void);
uint32_t mock_irq_get_critical_depth(void);

#endif /* MOCK_PLATFORM_IRQ_H */