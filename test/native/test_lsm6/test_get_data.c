#include "lsm6_test_helpers.h"
#include "test_get_data.h"
#include <string.h>

void test_get_data_invalid(void)
{
    lsm6_device_s d = {.spi_device=DEV}; lsm6_data_s out={0};
    TEST_ASSERT_EQUAL(LSM6_ERROR,lsm6_get_data(NULL,&out));
    TEST_ASSERT_EQUAL(LSM6_ERROR,lsm6_get_data(&d,NULL));
    TEST_ASSERT_EQUAL(LSM6_NOT_INITIALIZED,lsm6_get_data(&d,&out));
    assert_spi_complete(0); assert_irq_complete(true);
}
void test_get_data_idle(void)
{
    lsm6_device_s d = {.spi_device=DEV,.initialized=true}; lsm6_data_s out={.timestamp_us=42};
    mock_irq_set_enabled(false);
    TEST_ASSERT_EQUAL(LSM6_DATA_NOT_READY,lsm6_get_data(&d,&out));
    TEST_ASSERT_EQUAL_UINT32(42,out.timestamp_us); assert_spi_complete(0); assert_irq_complete(false);
}
void test_get_data_consecutive_samples(void)
{
    lsm6_device_s d = {.spi_device=DEV,.initialized=true}; lsm6_data_s out={0};
    for (unsigned i=0;i<2;++i) {
        queue_sample(PLATFORM_SUCCESS); lsm6_data_ready_isr(&d,100+i);
        TEST_ASSERT_EQUAL(LSM6_SUCCESS,lsm6_get_data(&d,&out)); check_sample(&out);
        TEST_ASSERT_EQUAL_UINT32(100+i,out.timestamp_us); TEST_ASSERT_FALSE(d.data_ready);
        TEST_ASSERT_EQUAL(LSM6_DATA_NOT_READY,lsm6_get_data(&d,&out)); check_read(i,0x22,12);
    }
    assert_spi_complete(2); assert_irq_complete(true);
}
