#ifndef LSM6_TEST_HELPERS_H
#define LSM6_TEST_HELPERS_H
#include <unity.h>
#include "lsm6.h"
#include "lsm6_spi.h"
#include "lsm6_parsing.h"
#include "assert_spi.h"
#include "assert_irq.h"
#include "mock_platform_irq.h"
#include "mock_platform_time.h"
#define DEV PLATFORM_SPI_LSM6DSOX_1
static inline void queue_read(uint8_t value, platform_result_t result)
{
    const uint8_t rx[] = {0xAA, value};
    TEST_ASSERT_TRUE(mock_spi_queue_read(DEV, rx, 2, result));
}
static inline void queue_write(platform_result_t result)
{
    TEST_ASSERT_TRUE(mock_spi_queue_write(DEV, 2, result));
}
static inline void check_read(uint32_t index, uint8_t reg, uint8_t size)
{
    uint8_t tx[13] = {reg | 0x80};
    assert_spi_transaction(index, DEV, MOCK_SPI_READ, tx, size + 1);
}
static inline void check_write(uint32_t index, uint8_t reg, uint8_t value)
{
    const uint8_t tx[] = {reg, value};
    assert_spi_transaction(index, DEV, MOCK_SPI_WRITE, tx, 2);
}
static inline void queue_reset(void)
{
    queue_read(0x6C, PLATFORM_SUCCESS);
    queue_write(PLATFORM_SUCCESS);
    queue_read(0x04, PLATFORM_SUCCESS);
}
static inline void check_reset(void)
{
    check_read(0, 0x0F, 1);
    check_write(1, 0x12, 1);
    check_read(2, 0x12, 1);
}
static inline void queue_sample(platform_result_t result)
{
    const uint8_t rx[13] = {0xAA, 1,0, 0xFF,0xFF, 0,1, 0,0x80, 0xFF,0x7F, 0,0};
    TEST_ASSERT_TRUE(mock_spi_queue_read(DEV, rx, sizeof rx, result));
}
static inline void check_sample(const lsm6_data_s *d)
{
    TEST_ASSERT_FLOAT_WITHIN(0.0001f, 0.00875f, d->gyro_x);
    TEST_ASSERT_FLOAT_WITHIN(0.0001f, -0.00875f, d->gyro_y);
    TEST_ASSERT_FLOAT_WITHIN(0.0001f, 2.24f, d->gyro_z);
    TEST_ASSERT_FLOAT_WITHIN(0.00001f, -1.998848f, d->accel_x);
    TEST_ASSERT_FLOAT_WITHIN(0.00001f, 1.998787f, d->accel_y);
    TEST_ASSERT_FLOAT_WITHIN(0.00001f, 0.f, d->accel_z);
}
#endif
