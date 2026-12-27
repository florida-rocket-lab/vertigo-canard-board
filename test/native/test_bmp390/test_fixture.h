#ifndef TEST_FIXTURE_H
#define TEST_FIXTURE_H
#include <unity.h>
#include "bmp390.h"
#include "mock_platform_spi.h"
#include "mock_platform_irq.h"
#include "mock_platform_time.h"
void fixture_queue_byte(uint8_t value, platform_result_t result);
void fixture_queue_reset(void);
void fixture_queue_init(void);
void fixture_init(void);
void fixture_queue_sample(unsigned index, platform_result_t result);
void fixture_assert_sample(const bmp390_data *data, unsigned index, uint32_t timestamp);
void fixture_assert_tx(uint32_t index, mock_spi_operation_t op, uint8_t reg, uint8_t size, uint8_t value);
void fixture_assert_complete(uint32_t count);
void fixture_assert_irq(bool enabled);
void fixture_assert_unchanged(const bmp390_data *data);
#define TEST_SENTINEL { .temp_c = -123.0f, .pressure_pa = -456.0f, .timestamp = 99u }
#endif
