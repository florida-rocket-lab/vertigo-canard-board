#include <unity.h>
#include "test_bmp390_spi.h"
#include "bmp390.h"
#include "bmp390_spi.h"
#include "test_utils.h"

void test_bmp390_spi_read_chip_id(void)
{
    uint8_t chip_id = 0;

    TEST_ASSERT_EQUAL(
        BMP390_SUCCESS,
        bmp390_read(BMP390_REG_CHIP_ID, &chip_id, 1));

    TEST_ASSERT_EQUAL_HEX8(0x60, chip_id);
}

void test_bmp390_spi_read_multiple_bytes(void)
{
    uint8_t burst_data[21] = {0};
    uint8_t individual_data[21] = {0};

    /* Perform a single burst read */
    TEST_ASSERT_EQUAL(
        BMP390_SUCCESS,
        bmp390_read(0x31, burst_data, 21));

    /* Read each register individually */
    for (uint8_t i = 0; i < 21; ++i)
    {
        TEST_ASSERT_EQUAL_INDEXED(
            BMP390_SUCCESS,
            bmp390_read(0x31 + i, &individual_data[i], 1),
            i);
    }

    /* Compare the resulting arrays */
    TEST_ASSERT_EQUAL_HEX8_ARRAY(
        individual_data,
        burst_data,
        21);
}

void test_bmp390_spi_invalid_inputs(void)
{
    uint8_t rx_data[22] = {0};

    /* Test with maximum read size + 1 */
    TEST_ASSERT_EQUAL(
        BMP390_ERROR,
        bmp390_read(0x31, rx_data, 22));

    /* Test with size 0 */
    TEST_ASSERT_EQUAL(
        BMP390_ERROR,
        bmp390_read(0x31, rx_data, 0));

    /* Test with null data pointer */
    TEST_ASSERT_EQUAL(
        BMP390_ERROR,
        bmp390_read(0x31, NULL, 1));
}

void test_bmp390_spi_repeated_reads(void)
{
    uint8_t chip_id;

    for (uint32_t i = 0; i < 1000; ++i)
    {
        TEST_ASSERT_EQUAL_INDEXED(
            BMP390_SUCCESS,
            bmp390_read(BMP390_REG_CHIP_ID, &chip_id, 1),
            i);
        TEST_ASSERT_EQUAL_HEX8(0x60, chip_id);
    }
}

void test_bmp390_spi_write_register(void)
{
    uint8_t write_data = BMP390_PWR_CTRL_PRESS_EN | BMP390_PWR_CTRL_TEMP_EN | BMP390_PWR_CTRL_NORMAL_MODE;

    TEST_ASSERT_EQUAL(
        BMP390_SUCCESS,
        bmp390_write(BMP390_REG_PWR_CTRL, &write_data));

    uint8_t read_data;

    TEST_ASSERT_EQUAL(
        BMP390_SUCCESS,
        bmp390_read(BMP390_REG_PWR_CTRL, &read_data, 1));

    TEST_ASSERT_EQUAL_HEX8(write_data, read_data);

    TEST_ASSERT_EQUAL(
        BMP390_SUCCESS,
        bmp390_reset());
}
