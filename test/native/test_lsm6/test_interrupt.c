#include "lsm6_test_helpers.h"
#include "test_interrupt.h"
#include <string.h>

static lsm6_device_s device;
static void new_interrupt(void)
{
    TEST_ASSERT_TRUE(mock_irq_is_enabled());
    lsm6_data_ready_isr(&device,200);
}
void test_interrupt_latest_timestamp(void)
{
    lsm6_device_s a={.spi_device=DEV,.initialized=true}, b={.spi_device=DEV}; lsm6_data_s out={0};
    lsm6_data_ready_isr(&a,UINT32_MAX); lsm6_data_ready_isr(&a,0);
    TEST_ASSERT_TRUE(a.data_ready); TEST_ASSERT_FALSE(b.data_ready);
    queue_sample(PLATFORM_SUCCESS);
    TEST_ASSERT_EQUAL(LSM6_SUCCESS,lsm6_get_data(&a,&out)); TEST_ASSERT_EQUAL_UINT32(0,out.timestamp_us);
    check_read(0,0x22,12); assert_spi_complete(1); assert_irq_complete(true);
}
void test_interrupt_during_read(void)
{
    device=(lsm6_device_s){.spi_device=DEV,.initialized=true}; lsm6_data_s out={0};
    lsm6_data_ready_isr(&device,100); queue_sample(PLATFORM_SUCCESS); queue_sample(PLATFORM_SUCCESS);
    TEST_ASSERT_TRUE(mock_spi_set_callback(0,new_interrupt));
    TEST_ASSERT_EQUAL(LSM6_SUCCESS,lsm6_get_data(&device,&out)); TEST_ASSERT_EQUAL_UINT32(100,out.timestamp_us);
    TEST_ASSERT_TRUE(device.data_ready);
    TEST_ASSERT_EQUAL(LSM6_SUCCESS,lsm6_get_data(&device,&out)); TEST_ASSERT_EQUAL_UINT32(200,out.timestamp_us);
    TEST_ASSERT_FALSE(device.data_ready); check_read(0,0x22,12); check_read(1,0x22,12);
    assert_spi_complete(2); assert_irq_complete(true);
}
