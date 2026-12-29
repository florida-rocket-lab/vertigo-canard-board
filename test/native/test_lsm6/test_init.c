#include "lsm6_test_helpers.h"
#include "test_init.h"
#include <string.h>

static const uint8_t regs[] = {0x12,0x13,0x0B,0x0D,0x10,0x11};
static const uint8_t vals[] = {0x44,0x04,0x80,0x01,0x70,0x70};
/* Queue a prefix of the complete 15-transaction initialization. */
static void queue_prefix(unsigned count, int fail, int mismatch)
{
    for (unsigned i=0; i<count; ++i) {
        platform_result_t r = (int)i==fail ? PLATFORM_ERROR : PLATFORM_SUCCESS;
        if (i==0) queue_read(mismatch==0 ? 0 : 0x6C,r);
        else if (i==1 || (i>=3 && i%2)) queue_write(r);
        else if (i==2) queue_read(0x04,r);
        else queue_read(vals[(i-4)/2] ^ ((int)i==mismatch ? 1 : 0),r);
    }
}
static void check_prefix(unsigned count)
{
    for (unsigned i=0; i<count; ++i) {
        if (i==0) check_read(i,0x0F,1);
        else if (i==1) check_write(i,0x12,1);
        else if (i==2) check_read(i,0x12,1);
        else if (i%2) check_write(i,regs[(i-3)/2],vals[(i-3)/2]);
        else check_read(i,regs[(i-4)/2],1);
    }
    assert_spi_complete(count);
}
void test_init_success(void)
{
    lsm6_device_s d = {.spi_device=DEV,.initialized=true,.data_ready=true,.timestamp_us=99};
    queue_prefix(15,-1,-1); mock_irq_set_enabled(false);
    TEST_ASSERT_EQUAL(LSM6_SUCCESS,lsm6_init(&d));
    TEST_ASSERT_TRUE(d.initialized); TEST_ASSERT_FALSE(d.data_ready);
    TEST_ASSERT_EQUAL_UINT32(0,d.timestamp_us);
    check_prefix(15); assert_irq_complete(false);
    TEST_ASSERT_EQUAL_UINT32(1,mock_irq_get_enter_count());
}
void test_init_null(void)
{
    TEST_ASSERT_EQUAL(LSM6_ERROR,lsm6_init(NULL)); assert_spi_complete(0);
}
void test_init_wrong_device(void)
{
    lsm6_device_s d = {.spi_device=DEV,.initialized=true};
    queue_prefix(1,-1,0);
    TEST_ASSERT_EQUAL(LSM6_WRONG_DEVICE,lsm6_init(&d)); TEST_ASSERT_FALSE(d.initialized); check_prefix(1);
}
void test_init_spi_failure_each_step(void)
{
    for (int i=0;i<15;++i) {
        lsm6_device_s d = {.spi_device=DEV,.initialized=true};
        mock_spi_reset(); queue_prefix(i+1,i,-1);
        TEST_ASSERT_EQUAL(LSM6_SPI_FAIL,lsm6_init(&d)); TEST_ASSERT_FALSE(d.initialized);
        check_prefix(i+1); assert_irq_complete(true);
    }
}
void test_init_readback_mismatch_each_register(void)
{
    for (int i=4;i<15;i+=2) {
        lsm6_device_s d = {.spi_device=DEV,.initialized=true};
        mock_spi_reset(); queue_prefix(i+1,-1,i);
        TEST_ASSERT_EQUAL(LSM6_ERROR,lsm6_init(&d)); TEST_ASSERT_FALSE(d.initialized);
        check_prefix(i+1); assert_irq_complete(true);
    }
}
