#ifndef TEST_INIT_H
#define TEST_INIT_H

void test_init_success(void);
void test_init_wrong_device(void);
void test_init_readback_mismatch(void);
void test_init_config_error(void);
void test_init_spi_failure_each_step(void);
void test_reset_polls_until_ready(void);
void test_reset_timeout(void);
void test_reset_timer_rollover(void);
void test_reset_invalidates_driver(void);

#endif
