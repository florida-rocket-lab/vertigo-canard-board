#include "lsm6_hw_fixture.h"

lsm6_device_s lsm6_hw_device = {
    .spi_device = HW_SPI,
    .data_ready = false,
    .timestamp_us = 0u,
    .initialized = false};

void lsm6_hw_irq(uint32_t timestamp)
{
    lsm6_data_ready_isr(&lsm6_hw_device, timestamp);
}

void lsm6_hw_init(void)
{
    TEST_ASSERT_EQUAL(LSM6_SUCCESS,
                      lsm6_init(&lsm6_hw_device));

    HAL_Delay(100);

    uint8_t status = 0;

    TEST_ASSERT_EQUAL(LSM6_SUCCESS,
                      lsm6_read(HW_SPI,
                                (lsm6_reg_t)0x1E,
                                &status,
                                1));
}

void lsm6_hw_wait(lsm6_data_s *data)
{
    uint32_t start = HAL_GetTick();
    do
    {
        lsm6_result_t result = lsm6_get_data(&lsm6_hw_device, data);
        if (result == LSM6_SUCCESS)
            return;
        TEST_ASSERT_EQUAL(LSM6_DATA_NOT_READY, result);
    } while ((uint32_t)(HAL_GetTick() - start) < 100u);
    TEST_FAIL_MESSAGE("No IMU sample within 100 ms: check EXTI routing");
}
