#ifndef TEST_RECOVERY_H
#define TEST_RECOVERY_H

void test_recovery_retry_without_interrupt(void);
void test_recovery_new_interrupt_during_failure(void);
void test_recovery_failed_reinit(void);
void test_recovery_irq_disabled(void);

#endif
