#include "lsm6_test_helpers.h"
#include "test_recovery.h"
#include <string.h>

static lsm6_device_s device;
static void new_interrupt(void) { lsm6_data_ready_isr(&device,200); }
void test_recovery_requires_new_interrupt(void)
{
    lsm6_device_s d={.spi_device=DEV,.initialized=true}; lsm6_data_s out={1,2,3,4,5,6,7};
    unsigned char before[sizeof out]; memcpy(before,&out,sizeof out);
    mock_irq_set_enabled(false); lsm6_data_ready_isr(&d,100); queue_sample(PLATFORM_TIMEOUT);
    TEST_ASSERT_EQUAL(LSM6_SPI_FAIL,lsm6_get_data(&d,&out));
    TEST_ASSERT_EQUAL_MEMORY(before,&out,sizeof out); TEST_ASSERT_FALSE(d.data_ready);
    TEST_ASSERT_EQUAL(LSM6_DATA_NOT_READY,lsm6_get_data(&d,&out)); assert_spi_complete(1);
    mock_irq_set_enabled(true); lsm6_data_ready_isr(&d,200); queue_sample(PLATFORM_SUCCESS);
    TEST_ASSERT_EQUAL(LSM6_SUCCESS,lsm6_get_data(&d,&out)); TEST_ASSERT_EQUAL_UINT32(200,out.timestamp_us);
    check_sample(&out); check_read(0,0x22,12); check_read(1,0x22,12); assert_spi_complete(2); assert_irq_complete(true);
}
void test_recovery_new_interrupt_during_failure(void)
{
    device=(lsm6_device_s){.spi_device=DEV,.initialized=true}; lsm6_data_s out={0};
    lsm6_data_ready_isr(&device,100); queue_sample(PLATFORM_ERROR); queue_sample(PLATFORM_SUCCESS);
    TEST_ASSERT_TRUE(mock_spi_set_callback(0,new_interrupt));
    TEST_ASSERT_EQUAL(LSM6_SPI_FAIL,lsm6_get_data(&device,&out)); TEST_ASSERT_TRUE(device.data_ready);
    TEST_ASSERT_EQUAL(LSM6_SUCCESS,lsm6_get_data(&device,&out)); TEST_ASSERT_EQUAL_UINT32(200,out.timestamp_us);
    check_read(0,0x22,12); check_read(1,0x22,12); assert_spi_complete(2); assert_irq_complete(true);
}
