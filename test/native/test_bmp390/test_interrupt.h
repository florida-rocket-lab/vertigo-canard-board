#ifndef TEST_INTERRUPT_H
#define TEST_INTERRUPT_H

void test_interrupt_latest_timestamp(void);
void test_interrupt_overrun(void);
void test_interrupt_reset_clears_stale(void);
void test_interrupt_preserves_disabled_state(void);
void test_interrupt_timestamp_rollover(void);

#endif
