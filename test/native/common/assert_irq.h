#ifndef ASSERT_IRQ_H
#define ASSERT_IRQ_H

#include <stdbool.h>

/* Verify balanced critical sections and restored interrupt state. */
void assert_irq_complete(bool enabled);

#endif /* ASSERT_IRQ_H */
