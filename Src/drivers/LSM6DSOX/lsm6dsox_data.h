#ifndef LSM6DSOX_DATA_H
#define LSM6DSOX_DATA_H

/* DEVICE MACROS */
#define LSM6_DEVID 0x6Cu

/* ACCELEROMETER SENSITIVITY */
#define LSM6_ACCEL_SENSITIVITY_2G   0.061f
#define LSM6_ACCEL_SENSITIVITY_4G   0.122f
#define LSM6_ACCEL_SENSITIVITY_8G   0.244f
#define LSM6_ACCEL_SENSITIVITY_16G  0.488f

/* GYROSCOPE SENSITIVITY */
#define LSM6_GYRO_SENSITIVITY_125DPS    4.375f
#define LSM6_GYRO_SENSITIVITY_250DPS    8.75f
#define LSM6_GYRO_SENSITIVITY_500DPS    17.5f
#define LSM6_GYRO_SENSITIVITY_1000DPS   35.f
#define LSM6_GYRO_SENSITIVITY_2000DPS   70.f

/* TEMPERATURE SENSOR SENSITIVITY */
#define LSM6_TEMPERATURE_SENSITIVITY    256.f

/* RAW DATA DEFINITIONS */
typedef union {
    struct {
        int16_t raw_x;
        int16_t raw_y;
        int16_t raw_z;
    };
    uint8_t bytes[6];
} lsm6_accel_raw_data_u;

typedef union {
    struct {
        int16_t raw_x;
        int16_t raw_y;
        int16_t raw_z;
    };
    uint8_t bytes[6];
} lsm6_gyro_raw_data_u;

typedef union {
    uint32_t raw_data;
    uint8_t bytes[4];
} lsm6_timestamp_raw_data_u;

typedef union {
    int16_t raw_data;
    uint8_t bytes[2];
} lsm6_temp_raw_data_u;

/* FIFO DATA DEFINITIONS */
typedef enum 
{
    LSM6_TAG_GYRO   = 0x01,
    LSM6_TAG_ACCEL  = 0x02,
    LSM6_TAG_TEMP   = 0x03,
    LSM6_TAG_TIME   = 0x04,
} lsm6_fifo_tag_t;

typedef struct
{
    lsm6_fifo_tag_t tag_id;
    uint8_t tag_cnt;
    uint8_t data[6];
} lsm6_fifo_data_s;

typedef union {
    struct {
        uint16_t diff_fifo : 10;
        uint8_t reserved : 1;
        uint8_t fifo_ovr_latched : 1;
        uint8_t counter_bdr_ia : 1;
        uint8_t fifo_full_ia : 1;
        uint8_t fifo_ovr_ia : 1;
        uint8_t fifo_wtm_ia : 1;
    };
    uint8_t bytes[2];
} lsm6_fifo_status_u;

/* GENERAL REGISTERS */
typedef enum
{
    /* Configuration and synchronization */
    LSM6_REG_FUNC_CFG_ACCESS          = 0x01,
    LSM6_REG_PIN_CTRL                 = 0x02,
    LSM6_REG_S4S_TPH_L                = 0x04,
    LSM6_REG_S4S_TPH_H                = 0x05,
    LSM6_REG_S4S_RR                   = 0x06,

    /* FIFO configuration */
    LSM6_REG_FIFO_CTRL1               = 0x07,
    LSM6_REG_FIFO_CTRL2               = 0x08,
    LSM6_REG_FIFO_CTRL3               = 0x09,
    LSM6_REG_FIFO_CTRL4               = 0x0A,
    LSM6_REG_COUNTER_BDR_REG1         = 0x0B,
    LSM6_REG_COUNTER_BDR_REG2         = 0x0C,

    /* Interrupt configuration */
    LSM6_REG_INT1_CTRL                = 0x0D,
    LSM6_REG_INT2_CTRL                = 0x0E,

    /* Device identification */
    LSM6_REG_WHO_AM_I                 = 0x0F,

    /* Sensor control */
    LSM6_REG_CTRL1_XL                 = 0x10,
    LSM6_REG_CTRL2_G                  = 0x11,
    LSM6_REG_CTRL3_C                  = 0x12,
    LSM6_REG_CTRL4_C                  = 0x13,
    LSM6_REG_CTRL5_C                  = 0x14,
    LSM6_REG_CTRL6_C                  = 0x15,
    LSM6_REG_CTRL7_G                  = 0x16,
    LSM6_REG_CTRL8_XL                 = 0x17,
    LSM6_REG_CTRL9_XL                 = 0x18,
    LSM6_REG_CTRL10_C                 = 0x19,

    /* Interrupt sources and status */
    LSM6_REG_ALL_INT_SRC              = 0x1A,
    LSM6_REG_WAKE_UP_SRC              = 0x1B,
    LSM6_REG_TAP_SRC                  = 0x1C,
    LSM6_REG_D6D_SRC                  = 0x1D,
    LSM6_REG_STATUS_REG               = 0x1E,

    /* Temperature output */
    LSM6_REG_OUT_TEMP_L               = 0x20,
    LSM6_REG_OUT_TEMP_H               = 0x21,

    /* Gyroscope output */
    LSM6_REG_OUTX_L_G                 = 0x22,
    LSM6_REG_OUTX_H_G                 = 0x23,
    LSM6_REG_OUTY_L_G                 = 0x24,
    LSM6_REG_OUTY_H_G                 = 0x25,
    LSM6_REG_OUTZ_L_G                 = 0x26,
    LSM6_REG_OUTZ_H_G                 = 0x27,

    /* Accelerometer output */
    LSM6_REG_OUTX_L_A                 = 0x28,
    LSM6_REG_OUTX_H_A                 = 0x29,
    LSM6_REG_OUTY_L_A                 = 0x2A,
    LSM6_REG_OUTY_H_A                 = 0x2B,
    LSM6_REG_OUTZ_L_A                 = 0x2C,
    LSM6_REG_OUTZ_H_A                 = 0x2D,

    /* Embedded function status */
    LSM6_REG_EMB_FUNC_STATUS_MAINPAGE = 0x35,
    LSM6_REG_FSM_STATUS_A_MAINPAGE    = 0x36,
    LSM6_REG_FSM_STATUS_B_MAINPAGE    = 0x37,
    LSM6_REG_MLC_STATUS_MAINPAGE      = 0x38,
    LSM6_REG_STATUS_MASTER_MAINPAGE   = 0x39,

    /* FIFO status */
    LSM6_REG_FIFO_STATUS1             = 0x3A,
    LSM6_REG_FIFO_STATUS2             = 0x3B,

    /* Timestamp output */
    LSM6_REG_TIMESTAMP0               = 0x40,
    LSM6_REG_TIMESTAMP1               = 0x41,
    LSM6_REG_TIMESTAMP2               = 0x42,
    LSM6_REG_TIMESTAMP3               = 0x43,

    /* OIS status */
    LSM6_REG_UI_STATUS_REG_OIS        = 0x49,

    /* OIS gyroscope output */
    LSM6_REG_UI_OUTX_L_G_OIS          = 0x4A,
    LSM6_REG_UI_OUTX_H_G_OIS          = 0x4B,
    LSM6_REG_UI_OUTY_L_G_OIS          = 0x4C,
    LSM6_REG_UI_OUTY_H_G_OIS          = 0x4D,
    LSM6_REG_UI_OUTZ_L_G_OIS          = 0x4E,
    LSM6_REG_UI_OUTZ_H_G_OIS          = 0x4F,

    /* OIS accelerometer output */
    LSM6_REG_UI_OUTX_L_A_OIS          = 0x50,
    LSM6_REG_UI_OUTX_H_A_OIS          = 0x51,
    LSM6_REG_UI_OUTY_L_A_OIS          = 0x52,
    LSM6_REG_UI_OUTY_H_A_OIS          = 0x53,
    LSM6_REG_UI_OUTZ_L_A_OIS          = 0x54,
    LSM6_REG_UI_OUTZ_H_A_OIS          = 0x55,

    /* Tap detection configuration */
    LSM6_REG_TAP_CFG0                 = 0x56,
    LSM6_REG_TAP_CFG1                 = 0x57,
    LSM6_REG_TAP_CFG2                 = 0x58,
    LSM6_REG_TAP_THS_6D               = 0x59,
    LSM6_REG_INT_DUR2                 = 0x5A,

    /* Wake-up and free-fall configuration */
    LSM6_REG_WAKE_UP_THS              = 0x5B,
    LSM6_REG_WAKE_UP_DUR              = 0x5C,
    LSM6_REG_FREE_FALL                = 0x5D,

    /* Interrupt routing */
    LSM6_REG_MD1_CFG                  = 0x5E,
    LSM6_REG_MD2_CFG                  = 0x5F,

    /* Synchronization and interface */
    LSM6_REG_S4S_ST_CMD_CODE          = 0x60,
    LSM6_REG_S4S_DT_REG               = 0x61,
    LSM6_REG_I3C_BUS_AVB              = 0x62,
    LSM6_REG_INTERNAL_FREQ_FINE      = 0x63,

    /* OIS configuration */
    LSM6_REG_UI_INT_OIS               = 0x6F,
    LSM6_REG_UI_CTRL1_OIS             = 0x70,
    LSM6_REG_UI_CTRL2_OIS             = 0x71,
    LSM6_REG_UI_CTRL3_OIS             = 0x72,

    /* Accelerometer user offsets */
    LSM6_REG_X_OFS_USR                = 0x73,
    LSM6_REG_Y_OFS_USR                = 0x74,
    LSM6_REG_Z_OFS_USR                = 0x75,

    /* FIFO data output */
    LSM6_REG_FIFO_DATA_OUT_TAG        = 0x78,
    LSM6_REG_FIFO_DATA_OUT_X_L        = 0x79,
    LSM6_REG_FIFO_DATA_OUT_X_H        = 0x7A,
    LSM6_REG_FIFO_DATA_OUT_Y_L        = 0x7B,
    LSM6_REG_FIFO_DATA_OUT_Y_H        = 0x7C,
    LSM6_REG_FIFO_DATA_OUT_Z_L        = 0x7D,
    LSM6_REG_FIFO_DATA_OUT_Z_H        = 0x7E
} lsm6_reg_t;

/* CONTROL REGISTER CONFIGURATION MACROS */
#define LSM6_CTRL1_LPF2_XL_EN             (1u<<1)
#define LSM6_CTRL1_FS_XL_MASK             (3u<<2)
#define LSM6_CTRL1_FS_XL_2G               (0u<<2)
#define LSM6_CTRL1_FS_XL_4G               (2u<<2)
#define LSM6_CTRL1_FS_XL_8G               (3u<<2)
#define LSM6_CTRL1_FS_XL_16G              (1u<<2)
#define LSM6_CTRL1_ODR_XL_MASK            (0xFu<<4)
#define LSM6_CTRL1_ODR_XL_POWERDOWN       (0x0u<<4)
#define LSM6_CTRL1_ODR_XL_1Hz6            (0xBu<<4)
#define LSM6_CTRL1_ODR_XL_12Hz5           (0x1u<<4)
#define LSM6_CTRL1_ODR_XL_26Hz            (0x2u<<4)
#define LSM6_CTRL1_ODR_XL_52Hz            (0x3u<<4)
#define LSM6_CTRL1_ODR_XL_104Hz           (0x4u<<4)
#define LSM6_CTRL1_ODR_XL_208Hz           (0x5u<<4)
#define LSM6_CTRL1_ODR_XL_416Hz           (0x6u<<4)
#define LSM6_CTRL1_ODR_XL_833Hz           (0x7u<<4)
#define LSM6_CTRL1_ODR_XL_1kHz66          (0x8u<<4)
#define LSM6_CTRL1_ODR_XL_3kHz33          (0x9u<<4)
#define LSM6_CTRL1_ODR_XL_6kHz66          (0xAu<<4)

#define LSM6_CTRL2_FS_125                 (1u<<1)
#define LSM6_CTRL2_FS_G_MASK              (7u<<1)
#define LSM6_CTRL2_FS_G_125DPS            (1u<<1)
#define LSM6_CTRL2_FS_G_250DPS            (0u<<2)
#define LSM6_CTRL2_FS_G_500DPS            (1u<<2)
#define LSM6_CTRL2_FS_G_1000DPS           (2u<<2)
#define LSM6_CTRL2_FS_G_2000DPS           (3u<<2)
#define LSM6_CTRL2_ODR_G_MASK             (0xFu<<4)
#define LSM6_CTRL2_ODR_G_POWERDOWN        (0x0u<<4)
#define LSM6_CTRL2_ODR_G_12Hz5            (0x1u<<4)
#define LSM6_CTRL2_ODR_G_26Hz             (0x2u<<4)
#define LSM6_CTRL2_ODR_G_52Hz             (0x3u<<4)
#define LSM6_CTRL2_ODR_G_104Hz            (0x4u<<4)
#define LSM6_CTRL2_ODR_G_208Hz            (0x5u<<4)
#define LSM6_CTRL2_ODR_G_416Hz            (0x6u<<4)
#define LSM6_CTRL2_ODR_G_833Hz            (0x7u<<4)
#define LSM6_CTRL2_ODR_G_1kHz66           (0x8u<<4)
#define LSM6_CTRL2_ODR_G_3kHz33           (0x9u<<4)
#define LSM6_CTRL2_ODR_G_6kHz66           (0xAu<<4)

#define LSM6_CTRL3_SW_RESET               (1u<<0)
#define LSM6_CTRL3_IF_INC                 (1u<<2)
#define LSM6_CTRL3_SIM_MASK               (1u<<3)
#define LSM6_CTRL3_SIM_4WIRE              (0u<<3)
#define LSM6_CTRL3_SIM_3WIRE              (1u<<3)
#define LSM6_CTRL3_PP_OD_MASK             (1u<<4)
#define LSM6_CTRL3_PP_OD_PUSH_PULL        (0u<<4)
#define LSM6_CTRL3_PP_OD_OPEN_DRAIN       (1u<<4)
#define LSM6_CTRL3_H_LACTIVE_MASK         (1u<<5)
#define LSM6_CTRL3_H_LACTIVE_HIGH         (0u<<5)
#define LSM6_CTRL3_H_LACTIVE_LOW          (1u<<5)
#define LSM6_CTRL3_BDU                    (1u<<6)
#define LSM6_CTRL3_BOOT                   (1u<<7)

#define LSM6_CTRL4_LPF1_SEL_G             (1u<<1)
#define LSM6_CTRL4_I2C_DISABLE            (1u<<2)
#define LSM6_CTRL4_DRDY_MASK              (1u<<3)
#define LSM6_CTRL4_INT2_ON_INT1           (1u<<5)
#define LSM6_CTRL4_SLEEP_G                (1u<<6)

#define LSM6_CTRL5_ST_XL_MASK             (3u<<0)
#define LSM6_CTRL5_ST_XL_DISABLED         (0u<<0)
#define LSM6_CTRL5_ST_XL_POSITIVE         (1u<<0)
#define LSM6_CTRL5_ST_XL_NEGATIVE         (2u<<0)
#define LSM6_CTRL5_ST_G_MASK              (3u<<2)
#define LSM6_CTRL5_ST_G_DISABLED          (0u<<2)
#define LSM6_CTRL5_ST_G_POSITIVE          (1u<<2)
#define LSM6_CTRL5_ST_G_NEGATIVE          (3u<<2)
#define LSM6_CTRL5_ROUNDING_STATUS        (1u<<4)
#define LSM6_CTRL5_ROUNDING_MASK          (3u<<5)
#define LSM6_CTRL5_ROUNDING_DISABLED      (0u<<5)
#define LSM6_CTRL5_ROUNDING_XL            (1u<<5)
#define LSM6_CTRL5_ROUNDING_G             (2u<<5)
#define LSM6_CTRL5_ROUNDING_XL_G          (3u<<5)
#define LSM6_CTRL5_XL_ULP_EN              (1u<<7)

#define LSM6_CTRL6_FTYPE_MASK             (7u<<0)
#define LSM6_CTRL6_FTYPE_0                (0u<<0)
#define LSM6_CTRL6_FTYPE_1                (1u<<0)
#define LSM6_CTRL6_FTYPE_2                (2u<<0)
#define LSM6_CTRL6_FTYPE_3                (3u<<0)
#define LSM6_CTRL6_FTYPE_4                (4u<<0)
#define LSM6_CTRL6_FTYPE_5                (5u<<0)
#define LSM6_CTRL6_FTYPE_6                (6u<<0)
#define LSM6_CTRL6_FTYPE_7                (7u<<0)
#define LSM6_CTRL6_USR_OFF_W_MASK         (1u<<3)
#define LSM6_CTRL6_USR_OFF_W_2_POW_N10    (0u<<3)
#define LSM6_CTRL6_USR_OFF_W_2_POW_N6     (1u<<3)
#define LSM6_CTRL6_XL_HM_MODE_MASK        (1u<<4)
#define LSM6_CTRL6_XL_HM_MODE_ENABLED     (0u<<4)
#define LSM6_CTRL6_XL_HM_MODE_DISABLED    (1u<<4)
#define LSM6_CTRL6_LVL2_EN                (1u<<5)
#define LSM6_CTRL6_LVL1_EN                (1u<<6)
#define LSM6_CTRL6_TRIG_EN                (1u<<7)
#define LSM6_CTRL6_DEN_MODE_MASK          (7u<<5)
#define LSM6_CTRL6_DEN_DISABLED           (0u<<5)
#define LSM6_CTRL6_DEN_EDGE_TRIGGER       (4u<<5)
#define LSM6_CTRL6_DEN_LEVEL_TRIGGER      (2u<<5)
#define LSM6_CTRL6_DEN_LEVEL_LATCHED      (3u<<5)
#define LSM6_CTRL6_DEN_LEVEL_FIFO         (6u<<5)

#define LSM6_CTRL7_OIS_ON                 (1u<<0)
#define LSM6_CTRL7_USR_OFF_ON_OUT         (1u<<1)
#define LSM6_CTRL7_OIS_ON_EN_MASK         (1u<<2)
#define LSM6_CTRL7_OIS_ON_EN_SPI2         (0u<<2)
#define LSM6_CTRL7_OIS_ON_EN_PRIMARY      (1u<<2)
#define LSM6_CTRL7_HPM_G_MASK             (3u<<4)
#define LSM6_CTRL7_HPM_G_16mHz            (0u<<4)
#define LSM6_CTRL7_HPM_G_65mHz            (1u<<4)
#define LSM6_CTRL7_HPM_G_260mHz           (2u<<4)
#define LSM6_CTRL7_HPM_G_1Hz04            (3u<<4)
#define LSM6_CTRL7_HP_EN_G                (1u<<6)
#define LSM6_CTRL7_G_HM_MODE_MASK         (1u<<7)
#define LSM6_CTRL7_G_HM_MODE_ENABLED      (0u<<7)
#define LSM6_CTRL7_G_HM_MODE_DISABLED     (1u<<7)

#define LSM6_CTRL8_LOW_PASS_ON_6D         (1u<<0)
#define LSM6_CTRL8_XL_FS_MODE_MASK        (1u<<1)
#define LSM6_CTRL8_XL_FS_MODE_SHARED      (0u<<1)
#define LSM6_CTRL8_XL_FS_MODE_INDEPENDENT (1u<<1)
#define LSM6_CTRL8_HP_SLOPE_XL_EN         (1u<<2)
#define LSM6_CTRL8_FASTSETTL_MODE_XL      (1u<<3)
#define LSM6_CTRL8_HP_REF_MODE_XL         (1u<<4)
#define LSM6_CTRL8_HPCF_XL_MASK           (7u<<5)
#define LSM6_CTRL8_HPCF_XL_ODR_DIV_4      (0u<<5)
#define LSM6_CTRL8_HPCF_XL_ODR_DIV_10     (1u<<5)
#define LSM6_CTRL8_HPCF_XL_ODR_DIV_20     (2u<<5)
#define LSM6_CTRL8_HPCF_XL_ODR_DIV_45     (3u<<5)
#define LSM6_CTRL8_HPCF_XL_ODR_DIV_100    (4u<<5)
#define LSM6_CTRL8_HPCF_XL_ODR_DIV_200    (5u<<5)
#define LSM6_CTRL8_HPCF_XL_ODR_DIV_400    (6u<<5)
#define LSM6_CTRL8_HPCF_XL_ODR_DIV_800    (7u<<5)

#define LSM6_CTRL9_I3C_DISABLE            (1u<<1)
#define LSM6_CTRL9_DEN_LH_MASK            (1u<<2)
#define LSM6_CTRL9_DEN_LH_LOW             (0u<<2)
#define LSM6_CTRL9_DEN_LH_HIGH            (1u<<2)
#define LSM6_CTRL9_DEN_XL_EN              (1u<<3)
#define LSM6_CTRL9_DEN_XL_G_MASK          (1u<<4)
#define LSM6_CTRL9_DEN_XL_G_GYRO          (0u<<4)
#define LSM6_CTRL9_DEN_XL_G_ACCEL         (1u<<4)
#define LSM6_CTRL9_DEN_Z                  (1u<<5)
#define LSM6_CTRL9_DEN_Y                  (1u<<6)
#define LSM6_CTRL9_DEN_X                  (1u<<7)
#define LSM6_CTRL9_DEN_AXIS_MASK          (7u<<5)

#define LSM6_CTRL10_TIMESTAMP_EN          (1u<<5)

/* FIFO REGISTER CONFIGURATION MACROS */
#define LSM6_FIFO_CTRL1_WTM_MASK              (0xFFu<<0)
#define LSM6_FIFO_CTRL1_WTM(VAL)              ((VAL)&0xFFu)

#define LSM6_FIFO_CTRL2_WTM8                  (1u<<0)
#define LSM6_FIFO_CTRL2_WTM(VAL)              (((VAL)>>8)&0x01u)
#define LSM6_FIFO_CTRL2_UNCOPTR_RATE_MASK     (3u<<1)
#define LSM6_FIFO_CTRL2_UNCOPTR_RATE_DISABLE  (0u<<1)
#define LSM6_FIFO_CTRL2_UNCOPTR_RATE_8        (1u<<1)
#define LSM6_FIFO_CTRL2_UNCOPTR_RATE_16       (2u<<1)
#define LSM6_FIFO_CTRL2_UNCOPTR_RATE_32       (3u<<1)
#define LSM6_FIFO_CTRL2_ODRCHG_EN             (1u<<4)
#define LSM6_FIFO_CTRL2_FIFO_COMPR_RT_EN      (1u<<6)
#define LSM6_FIFO_CTRL2_STOP_ON_WTM           (1u<<7)

#define LSM6_FIFO_CTRL3_BDR_XL_MASK           (0xFu<<0)
#define LSM6_FIFO_CTRL3_BDR_XL_DISABLE        (0x0u<<0)
#define LSM6_FIFO_CTRL3_BDR_XL_1Hz6           (0xBu<<0)
#define LSM6_FIFO_CTRL3_BDR_XL_12Hz5          (0x1u<<0)
#define LSM6_FIFO_CTRL3_BDR_XL_26Hz           (0x2u<<0)
#define LSM6_FIFO_CTRL3_BDR_XL_52Hz           (0x3u<<0)
#define LSM6_FIFO_CTRL3_BDR_XL_104Hz          (0x4u<<0)
#define LSM6_FIFO_CTRL3_BDR_XL_208Hz          (0x5u<<0)
#define LSM6_FIFO_CTRL3_BDR_XL_417Hz          (0x6u<<0)
#define LSM6_FIFO_CTRL3_BDR_XL_833Hz          (0x7u<<0)
#define LSM6_FIFO_CTRL3_BDR_XL_1kHz66         (0x8u<<0)
#define LSM6_FIFO_CTRL3_BDR_XL_3kHz33         (0x9u<<0)
#define LSM6_FIFO_CTRL3_BDR_XL_6kHz66         (0xAu<<0)
#define LSM6_FIFO_CTRL3_BDR_GY_MASK           (0xFu<<4)
#define LSM6_FIFO_CTRL3_BDR_GY_DISABLE        (0x0u<<4)
#define LSM6_FIFO_CTRL3_BDR_GY_6Hz5           (0xBu<<4)
#define LSM6_FIFO_CTRL3_BDR_GY_12Hz5          (0x1u<<4)
#define LSM6_FIFO_CTRL3_BDR_GY_26Hz           (0x2u<<4)
#define LSM6_FIFO_CTRL3_BDR_GY_52Hz           (0x3u<<4)
#define LSM6_FIFO_CTRL3_BDR_GY_104Hz          (0x4u<<4)
#define LSM6_FIFO_CTRL3_BDR_GY_208Hz          (0x5u<<4)
#define LSM6_FIFO_CTRL3_BDR_GY_417Hz          (0x6u<<4)
#define LSM6_FIFO_CTRL3_BDR_GY_833Hz          (0x7u<<4)
#define LSM6_FIFO_CTRL3_BDR_GY_1kHz66         (0x8u<<4)
#define LSM6_FIFO_CTRL3_BDR_GY_3kHz33         (0x9u<<4)
#define LSM6_FIFO_CTRL3_BDR_GY_6kHz66         (0xAu<<4)

#define LSM6_FIFO_CTRL4_FIFO_MODE_MASK        (7u<<0)
#define LSM6_FIFO_CTRL4_FIFO_MODE_BYPASS      (0u<<0)
#define LSM6_FIFO_CTRL4_FIFO_MODE_FIFO        (1u<<0)
#define LSM6_FIFO_CTRL4_FIFO_MODE_CONT_TO_FIFO (3u<<0)
#define LSM6_FIFO_CTRL4_FIFO_MODE_BYPASS_TO_CONT (4u<<0)
#define LSM6_FIFO_CTRL4_FIFO_MODE_CONTINUOUS  (6u<<0)
#define LSM6_FIFO_CTRL4_FIFO_MODE_BYPASS_TO_FIFO (7u<<0)
#define LSM6_FIFO_CTRL4_ODR_T_BATCH_MASK      (3u<<4)
#define LSM6_FIFO_CTRL4_ODR_T_BATCH_DISABLE   (0u<<4)
#define LSM6_FIFO_CTRL4_ODR_T_BATCH_1Hz6      (1u<<4)
#define LSM6_FIFO_CTRL4_ODR_T_BATCH_12Hz5     (2u<<4)
#define LSM6_FIFO_CTRL4_ODR_T_BATCH_52Hz      (3u<<4)
#define LSM6_FIFO_CTRL4_DEC_TS_BATCH_MASK     (3u<<6)
#define LSM6_FIFO_CTRL4_DEC_TS_BATCH_DISABLE  (0u<<6)
#define LSM6_FIFO_CTRL4_DEC_TS_BATCH_1        (1u<<6)
#define LSM6_FIFO_CTRL4_DEC_TS_BATCH_8        (2u<<6)
#define LSM6_FIFO_CTRL4_DEC_TS_BATCH_32       (3u<<6)

/* INTERRUPT CONFIGURATION REGISTER MACROS */
#define LSM6_INT1_CTRL_DRDY_XL           (1u<<0)
#define LSM6_INT1_CTRL_DRDY_G            (1u<<1)
#define LSM6_INT1_CTRL_BOOT              (1u<<2)
#define LSM6_INT1_CTRL_FIFO_TH           (1u<<3)
#define LSM6_INT1_CTRL_FIFO_OVR          (1u<<4)
#define LSM6_INT1_CTRL_FIFO_FULL         (1u<<5)
#define LSM6_INT1_CTRL_CNT_BDR           (1u<<6)
#define LSM6_INT1_CTRL_DEN_DRDY_FLAG     (1u<<7)

#define LSM6_INT2_CTRL_DRDY_XL           (1u<<0)
#define LSM6_INT2_CTRL_DRDY_G            (1u<<1)
#define LSM6_INT2_CTRL_DRDY_TEMP         (1u<<2)
#define LSM6_INT2_CTRL_FIFO_TH           (1u<<3)
#define LSM6_INT2_CTRL_FIFO_OVR          (1u<<4)
#define LSM6_INT2_CTRL_FIFO_FULL         (1u<<5)
#define LSM6_INT2_CTRL_CNT_BDR           (1u<<6)

/* STATUS REGISTER STRUCTS */
typedef union {
    struct {
        uint8_t tda : 1;
        uint8_t gda : 1;
        uint8_t xlda : 1;
    };
    uint8_t value;
} lsm6_status_u;

#endif /* LSM6DSOX_DATA_H */
