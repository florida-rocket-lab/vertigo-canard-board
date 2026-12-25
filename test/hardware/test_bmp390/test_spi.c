#include <unity.h>
#include "test_spi.h"
#include "bmp390_spi.h"
#include "test_utils.h"

void test_spi_read_chip_id(void)
{
    uint8_t chip_id = 0;

    TEST_ASSERT_EQUAL(
        BMP390_SUCCESS,
        bmp390_read(BMP390_REG_CHIP_ID, &chip_id, 1));

    TEST_ASSERT_EQUAL_HEX8(0x60, chip_id);
}

void test_spi_read_multiple_bytes(void)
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

void test_spi_invalid_read_size(void)
{
    uint8_t rx_data[22] = {0};

    TEST_ASSERT_EQUAL(
        BMP390_ERROR,
        bmp390_read(0x31, rx_data, 22));
}

void test_spi_repeated_reads(void)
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

void test_spi_write_register(void)
{
    bmp390_pwr_ctrl_u pwr_config = {0};
    pwr_config.press_en = 1;
    pwr_config.temp_en = 1;
    pwr_config.mode = BMP390_NORMAL_MODE;

    TEST_ASSERT_EQUAL(
        BMP390_SUCCESS,
        bmp390_write(BMP390_REG_PWR_CTRL, &pwr_config.value));

    uint8_t data;

    TEST_ASSERT_EQUAL(
        BMP390_SUCCESS,
        bmp390_read(BMP390_REG_PWR_CTRL, &data, 1));

    TEST_ASSERT_EQUAL_HEX8(pwr_config.value, data);
}
