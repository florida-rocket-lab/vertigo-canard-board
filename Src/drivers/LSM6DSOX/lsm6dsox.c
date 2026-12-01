#include <stdint.h>
#include "stm32h7xx_hal.h"
#include "lsm6dsox.h"

/* Helpful macro for checking whether the I2C read/write failed or not */
#define I2C_CHECK(CALL)                                         \
    do {                                                        \
        HAL_StatusTypeDef status = (CALL);                      \
        if (status != HAL_OK) { return LSM6DSOX_I2C_FAIL; }     \
    } while (0)

lsm6dsox_result_t lsm6dsox_init(I2C_HandleTypeDef *hi2c) /* TODO : Potentially test on hardware to ensure i2c works */
{
    uint8_t result;
    I2C_CHECK(HAL_I2C_Mem_Read(hi2c, LSM6DSOX_DEVADDR, LSM6DSOX_REG_WHO_AM_I, I2C_MEMADD_SIZE_8BIT, &result, 1, 100));

    if (result != LSM6DSOX_DEVID) 
    {
        return LSM6DSOX_WRONG_DEVICE;
    }

    return LSM6DSOX_SUCCESS;
}

lsm6dsox_result_t lsm6dsox_get_accel_data(I2C_HandleTypeDef *hi2c, lsm6dsox_accel_data_s *data) 
{
    return LSM6DSOX_SUCCESS;
}

lsm6dsox_result_t lsm6dsox_get_gyro_data(I2C_HandleTypeDef *hi2c, lsm6dsox_gyro_data_s *data) 
{
    return LSM6DSOX_SUCCESS;
}
