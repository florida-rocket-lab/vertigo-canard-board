#ifndef LSM6DSOX_H
#define LSM6DSOX_H

#include <stdint.h>
#include "stm32h7xx_hal.h"

/* DEVICE MACROS */
#define LSM6DSOX_DEVID         0x6Cu
#define LSM6DSOX_DEVADDR       (0b01101011<<1)  /* I2C address if SA0 pin is high */
#define LSM6DSOX_DEVADDR_ALT   (0b01101010<<1)  /* I2C address if SA0 pin is low */

/* ENUMS AND STRUCT DEFINITIONS */
typedef enum
{
    LSM6DSOX_SUCCESS,
    LSM6DSOX_ERROR,
    LSM6DSOX_I2C_FAIL,
    LSM6DSOX_WRONG_DEVICE,
} lsm6dsox_result_t;

typedef struct
{
    int16_t accel_x;
    int16_t accel_y;
    int16_t accel_z;
} lsm6dsox_accel_data_s;

typedef struct
{
    int16_t gyro_x;
    int16_t gyro_y;
    int16_t gyro_z;
} lsm6dsox_gyro_data_s;

/**
 * @brief UNFINISHED
 * @param hi2c1 Pointer to a 'I2C_HandleTypeDef' used in I2C read/write operations.
 * @retval 0 (LSM6DSOX_SUCCESS) - Successfully initialized.
 * @retval 2 (LSM6DSOX_I2C_FAIL) - Failed at one of the I2C read/write operations.
 * @retval 3 (LSM6DSOX_WRONG_DEVICE) - Failed to read or verify the DEVID matches the LSM6DSOX DEVID.
 */
lsm6dsox_result_t lsm6dsox_init(I2C_HandleTypeDef *hi2c);

/**
 * @brief UNFINISHED
 * @param hi2c1 Pointer to a 'I2C_HandleTypeDef' used in I2C read/write operations.
 * @param data Pointer to a `lsm6dsox_accel_data_s` for returning recieved data.
 */
lsm6dsox_result_t lsm6dsox_get_accel_data(I2C_HandleTypeDef *hi2c, lsm6dsox_accel_data_s *data);

/**
 * @brief UNFINISHED
 * @param hi2c1 Pointer to a 'I2C_HandleTypeDef' used in I2C read/write operations.
 * @param data Pointer to a `lsm6dsox_gyro_data_s` for returning recieved data.
 */
lsm6dsox_result_t lsm6dsox_get_gyro_data(I2C_HandleTypeDef *hi2c, lsm6dsox_gyro_data_s *data);

/* GENERAL REGISTERS */
typedef enum
{
    /* Configuration and synchronization */
    LSM6DSOX_REG_FUNC_CFG_ACCESS         = 0x01,
    LSM6DSOX_REG_PIN_CTRL                = 0x02,
    LSM6DSOX_REG_S4S_TPH_L               = 0x04,
    LSM6DSOX_REG_S4S_TPH_H               = 0x05,
    LSM6DSOX_REG_S4S_RR                  = 0x06,

    /* FIFO configuration */
    LSM6DSOX_REG_FIFO_CTRL1              = 0x07,
    LSM6DSOX_REG_FIFO_CTRL2              = 0x08,
    LSM6DSOX_REG_FIFO_CTRL3              = 0x09,
    LSM6DSOX_REG_FIFO_CTRL4              = 0x0A,
    LSM6DSOX_REG_COUNTER_BDR_REG1        = 0x0B,
    LSM6DSOX_REG_COUNTER_BDR_REG2        = 0x0C,

    /* Interrupt configuration */
    LSM6DSOX_REG_INT1_CTRL               = 0x0D,
    LSM6DSOX_REG_INT2_CTRL               = 0x0E,

    /* Device identification */
    LSM6DSOX_REG_WHO_AM_I                = 0x0F,

    /* Sensor control */
    LSM6DSOX_REG_CTRL1_XL                = 0x10,
    LSM6DSOX_REG_CTRL2_G                 = 0x11,
    LSM6DSOX_REG_CTRL3_C                 = 0x12,
    LSM6DSOX_REG_CTRL4_C                 = 0x13,
    LSM6DSOX_REG_CTRL5_C                 = 0x14,
    LSM6DSOX_REG_CTRL6_C                 = 0x15,
    LSM6DSOX_REG_CTRL7_G                 = 0x16,
    LSM6DSOX_REG_CTRL8_XL                = 0x17,
    LSM6DSOX_REG_CTRL9_XL                = 0x18,
    LSM6DSOX_REG_CTRL10_C                = 0x19,

    /* Interrupt sources and status */
    LSM6DSOX_REG_ALL_INT_SRC             = 0x1A,
    LSM6DSOX_REG_WAKE_UP_SRC             = 0x1B,
    LSM6DSOX_REG_TAP_SRC                 = 0x1C,
    LSM6DSOX_REG_D6D_SRC                 = 0x1D,
    LSM6DSOX_REG_STATUS_REG              = 0x1E,

    /* Temperature output */
    LSM6DSOX_REG_OUT_TEMP_L              = 0x20,
    LSM6DSOX_REG_OUT_TEMP_H              = 0x21,

    /* Gyroscope output */
    LSM6DSOX_REG_OUTX_L_G                = 0x22,
    LSM6DSOX_REG_OUTX_H_G                = 0x23,
    LSM6DSOX_REG_OUTY_L_G                = 0x24,
    LSM6DSOX_REG_OUTY_H_G                = 0x25,
    LSM6DSOX_REG_OUTZ_L_G                = 0x26,
    LSM6DSOX_REG_OUTZ_H_G                = 0x27,

    /* Accelerometer output */
    LSM6DSOX_REG_OUTX_L_A                = 0x28,
    LSM6DSOX_REG_OUTX_H_A                = 0x29,
    LSM6DSOX_REG_OUTY_L_A                = 0x2A,
    LSM6DSOX_REG_OUTY_H_A                = 0x2B,
    LSM6DSOX_REG_OUTZ_L_A                = 0x2C,
    LSM6DSOX_REG_OUTZ_H_A                = 0x2D,

    /* Embedded function status */
    LSM6DSOX_REG_EMB_FUNC_STATUS_MAINPAGE = 0x35,
    LSM6DSOX_REG_FSM_STATUS_A_MAINPAGE   = 0x36,
    LSM6DSOX_REG_FSM_STATUS_B_MAINPAGE   = 0x37,
    LSM6DSOX_REG_MLC_STATUS_MAINPAGE     = 0x38,
    LSM6DSOX_REG_STATUS_MASTER_MAINPAGE = 0x39,

    /* FIFO status */
    LSM6DSOX_REG_FIFO_STATUS1            = 0x3A,
    LSM6DSOX_REG_FIFO_STATUS2            = 0x3B,

    /* Timestamp output */
    LSM6DSOX_REG_TIMESTAMP0              = 0x40,
    LSM6DSOX_REG_TIMESTAMP1              = 0x41,
    LSM6DSOX_REG_TIMESTAMP2              = 0x42,
    LSM6DSOX_REG_TIMESTAMP3              = 0x43,

    /* OIS status */
    LSM6DSOX_REG_UI_STATUS_REG_OIS       = 0x49,

    /* OIS gyroscope output */
    LSM6DSOX_REG_UI_OUTX_L_G_OIS         = 0x4A,
    LSM6DSOX_REG_UI_OUTX_H_G_OIS         = 0x4B,
    LSM6DSOX_REG_UI_OUTY_L_G_OIS         = 0x4C,
    LSM6DSOX_REG_UI_OUTY_H_G_OIS         = 0x4D,
    LSM6DSOX_REG_UI_OUTZ_L_G_OIS         = 0x4E,
    LSM6DSOX_REG_UI_OUTZ_H_G_OIS         = 0x4F,

    /* OIS accelerometer output */
    LSM6DSOX_REG_UI_OUTX_L_A_OIS         = 0x50,
    LSM6DSOX_REG_UI_OUTX_H_A_OIS         = 0x51,
    LSM6DSOX_REG_UI_OUTY_L_A_OIS         = 0x52,
    LSM6DSOX_REG_UI_OUTY_H_A_OIS         = 0x53,
    LSM6DSOX_REG_UI_OUTZ_L_A_OIS         = 0x54,
    LSM6DSOX_REG_UI_OUTZ_H_A_OIS         = 0x55,

    /* Tap detection configuration */
    LSM6DSOX_REG_TAP_CFG0                = 0x56,
    LSM6DSOX_REG_TAP_CFG1                = 0x57,
    LSM6DSOX_REG_TAP_CFG2                = 0x58,
    LSM6DSOX_REG_TAP_THS_6D              = 0x59,
    LSM6DSOX_REG_INT_DUR2                = 0x5A,

    /* Wake-up and free-fall configuration */
    LSM6DSOX_REG_WAKE_UP_THS             = 0x5B,
    LSM6DSOX_REG_WAKE_UP_DUR             = 0x5C,
    LSM6DSOX_REG_FREE_FALL               = 0x5D,

    /* Interrupt routing */
    LSM6DSOX_REG_MD1_CFG                 = 0x5E,
    LSM6DSOX_REG_MD2_CFG                 = 0x5F,

    /* Synchronization and interface */
    LSM6DSOX_REG_S4S_ST_CMD_CODE         = 0x60,
    LSM6DSOX_REG_S4S_DT_REG              = 0x61,
    LSM6DSOX_REG_I3C_BUS_AVB             = 0x62,
    LSM6DSOX_REG_INTERNAL_FREQ_FINE     = 0x63,

    /* OIS configuration */
    LSM6DSOX_REG_UI_INT_OIS              = 0x6F,
    LSM6DSOX_REG_UI_CTRL1_OIS            = 0x70,
    LSM6DSOX_REG_UI_CTRL2_OIS            = 0x71,
    LSM6DSOX_REG_UI_CTRL3_OIS            = 0x72,

    /* Accelerometer user offsets */
    LSM6DSOX_REG_X_OFS_USR               = 0x73,
    LSM6DSOX_REG_Y_OFS_USR               = 0x74,
    LSM6DSOX_REG_Z_OFS_USR               = 0x75,

    /* FIFO data output */
    LSM6DSOX_REG_FIFO_DATA_OUT_TAG       = 0x78,
    LSM6DSOX_REG_FIFO_DATA_OUT_X_L       = 0x79,
    LSM6DSOX_REG_FIFO_DATA_OUT_X_H       = 0x7A,
    LSM6DSOX_REG_FIFO_DATA_OUT_Y_L       = 0x7B,
    LSM6DSOX_REG_FIFO_DATA_OUT_Y_H       = 0x7C,
    LSM6DSOX_REG_FIFO_DATA_OUT_Z_L       = 0x7D,
    LSM6DSOX_REG_FIFO_DATA_OUT_Z_H       = 0x7E
} lsm6dsox_reg_t;

#endif /* LSM6DSOX_H */
