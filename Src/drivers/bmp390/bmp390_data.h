#ifndef BMP390_DATA_H
#define BMP390_DATA_H

#include <stdint.h>
#include <stdbool.h>

/* Driver result enum */
typedef enum
{
    BMP390_SUCCESS,
    BMP390_ERROR,
    BMP390_SPI_FAIL,
    BMP390_WRONG_DEVICE,
    BMP390_DATA_NOT_READY,
    BMP390_NOT_INITIALIZED
} bmp390_result_t;

/* DEVICE MACROS */
#define BMP390_DEVID 0x60

/* GENERAL REGISTERS */
typedef enum
{
    /* Device identification and status registers */
    BMP390_REG_CHIP_ID = 0x00,
    BMP390_REG_REV_ID = 0x01,
    BMP390_REG_ERR = 0x02,
    BMP390_REG_STATUS = 0x03,

    /* Pressure data registers */
    BMP390_REG_DATA_0 = 0x04,
    BMP390_REG_DATA_1 = 0x05,
    BMP390_REG_DATA_2 = 0x06,

    /* Temperature data registers */
    BMP390_REG_DATA_3 = 0x07,
    BMP390_REG_DATA_4 = 0x08,
    BMP390_REG_DATA_5 = 0x09,

    /* Sensor time registers */
    BMP390_REG_SENSORTIME_0 = 0x0C,
    BMP390_REG_SENSORTIME_1 = 0x0D,
    BMP390_REG_SENSORTIME_2 = 0x0E,

    /* Event and interrupt status registers */
    BMP390_REG_EVENT = 0x10,
    BMP390_REG_INT_STATUS = 0x11,

    /* FIFO registers */
    BMP390_REG_FIFO_LENGTH_0 = 0x12,
    BMP390_REG_FIFO_LENGTH_1 = 0x13,
    BMP390_REG_FIFO_DATA = 0x14,
    BMP390_REG_FIFO_WTM_0 = 0x15,
    BMP390_REG_FIFO_WTM_1 = 0x16,
    BMP390_REG_FIFO_CONFIG_1 = 0x17,
    BMP390_REG_FIFO_CONFIG_2 = 0x18,

    /* Interrupt configuration register */
    BMP390_REG_INT_CTRL = 0x19,

    /* Communication interface configuration register */
    BMP390_REG_IF_CONF = 0x1A,

    /* Power control register */
    BMP390_REG_PWR_CTRL = 0x1B,

    /* Measurement configuration registers */
    BMP390_REG_OSR = 0x1C,
    BMP390_REG_ODR = 0x1D,
    BMP390_REG_CONFIG = 0x1F,

    /* Temperature calibration registers */
    BMP390_REG_NVM_PAR_T1_L = 0x31,
    BMP390_REG_NVM_PAR_T1_H = 0x32,
    BMP390_REG_NVM_PAR_T2_L = 0x33,
    BMP390_REG_NVM_PAR_T2_H = 0x34,
    BMP390_REG_NVM_PAR_T3 = 0x35,

    /* Pressure calibration registers */
    BMP390_REG_NVM_PAR_P1_L = 0x36,
    BMP390_REG_NVM_PAR_P1_H = 0x37,
    BMP390_REG_NVM_PAR_P2_L = 0x38,
    BMP390_REG_NVM_PAR_P2_H = 0x39,
    BMP390_REG_NVM_PAR_P3 = 0x3A,
    BMP390_REG_NVM_PAR_P4 = 0x3B,
    BMP390_REG_NVM_PAR_P5_L = 0x3C,
    BMP390_REG_NVM_PAR_P5_H = 0x3D,
    BMP390_REG_NVM_PAR_P6_L = 0x3E,
    BMP390_REG_NVM_PAR_P6_H = 0x3F,
    BMP390_REG_NVM_PAR_P7 = 0x40,
    BMP390_REG_NVM_PAR_P8 = 0x41,
    BMP390_REG_NVM_PAR_P9_L = 0x42,
    BMP390_REG_NVM_PAR_P9_H = 0x43,
    BMP390_REG_NVM_PAR_P10 = 0x44,
    BMP390_REG_NVM_PAR_P11 = 0x45,

    /* Command register */
    BMP390_REG_CMD = 0x7E

} bmp390_reg_t;

/* Configuration helper macros */
#define BMP390_ERR_FATAL (1u << 0)
#define BMP390_ERR_CMD (1u << 1)
#define BMP390_ERR_CONF (1u << 2)

#define BMP390_STATUS_CMD_RDY (1u << 4)
#define BMP390_STATUS_DRDY_PRESS (1u << 5)
#define BMP390_STATUS_DRDY_TEMP (1u << 6)

#define BMP390_PWR_CTRL_PRESS_EN (1u << 0)
#define BMP390_PWR_CTRL_TEMP_EN (1u << 1)
#define BMP390_PWR_CTRL_SLEEP_MODE (0u << 4)
#define BMP390_PWR_CTRL_FORCED_MODE (1u << 4)
#define BMP390_PWR_CTRL_NORMAL_MODE (3u << 4)

#define BMP390_INT_CTRL_OD (1u << 0)
#define BMP390_INT_CTRL_LEVEL (1u << 1)
#define BMP390_INT_CTRL_LATCH (1u << 2)
#define BMP390_INT_CTRL_FWTM_EN (1u << 3)
#define BMP390_INT_CTRL_FFULL_EN (1u << 4)
#define BMP390_INT_CTRL_INT_DS (1u << 5)
#define BMP390_INT_CTRL_DRDY_EN (1u << 6)

#define BMP390_OSR_PRESS_X1 (0u << 0)
#define BMP390_OSR_PRESS_X2 (1u << 0)
#define BMP390_OSR_PRESS_X4 (2u << 0)
#define BMP390_OSR_PRESS_X8 (3u << 0)
#define BMP390_OSR_PRESS_X16 (4u << 0)
#define BMP390_OSR_PRESS_X32 (5u << 0)
#define BMP390_OSR_TEMP_X1 (0u << 3)
#define BMP390_OSR_TEMP_X2 (1u << 3)
#define BMP390_OSR_TEMP_X4 (2u << 3)
#define BMP390_OSR_TEMP_X8 (3u << 3)
#define BMP390_OSR_TEMP_X16 (4u << 3)
#define BMP390_OSR_TEMP_X32 (5u << 3)

#define BMP390_ODR_200Hz (0u << 0)
#define BMP390_ODR_100Hz (1u << 0)
#define BMP390_ODR_50Hz (2u << 0)
#define BMP390_ODR_25Hz (3u << 0)
#define BMP390_ODR_12Hz5 (4u << 0)
#define BMP390_ODR_6Hz25 (5u << 0)
#define BMP390_ODR_3Hz1 (6u << 0)
#define BMP390_ODR_1Hz5 (7u << 0)
#define BMP390_ODR_0Hz78 (8u << 0)
#define BMP390_ODR_0Hz39 (9u << 0)
#define BMP390_ODR_0Hz2 (10u << 0)
#define BMP390_ODR_0Hz1 (11u << 0)
#define BMP390_ODR_0Hz05 (12u << 0)
#define BMP390_ODR_0Hz02 (13u << 0)
#define BMP390_ODR_0Hz01 (14u << 0)
#define BMP390_ODR_0Hz006 (15u << 0)
#define BMP390_ODR_0Hz003 (16u << 0)
#define BMP390_ODR_0Hz0015 (17u << 0)

#define BMP390_CONFIG_IIR_FILTER_OFF (0u << 1)
#define BMP390_CONFIG_IIR_FILTER_1 (1u << 1)
#define BMP390_CONFIG_IIR_FILTER_3 (2u << 1)
#define BMP390_CONFIG_IIR_FILTER_7 (3u << 1)
#define BMP390_CONFIG_IIR_FILTER_15 (4u << 1)
#define BMP390_CONFIG_IIR_FILTER_31 (5u << 1)
#define BMP390_CONFIG_IIR_FILTER_63 (6u << 1)
#define BMP390_CONFIG_IIR_FILTER_127 (7u << 1)

typedef enum
{
    BMP390_FIFO_FLUSH = 0xB0,
    BMP390_SOFTRESET = 0xB6
} bmp390_cmd_t;

/* Pressure and temperature calibration coefficients */
typedef union
{
    struct __attribute__((packed))
    {
        uint16_t par_t1;
        uint16_t par_t2;
        int8_t par_t3;
        int16_t par_p1;
        int16_t par_p2;
        int8_t par_p3;
        int8_t par_p4;
        uint16_t par_p5;
        uint16_t par_p6;
        int8_t par_p7;
        int8_t par_p8;
        int16_t par_p9;
        int8_t par_p10;
        int8_t par_p11;
    };
    uint8_t bytes[21];
} bmp390_calib_raw_u;

typedef struct
{
    float par_t1;
    float par_t2;
    float par_t3;
    float par_p1;
    float par_p2;
    float par_p3;
    float par_p4;
    float par_p5;
    float par_p6;
    float par_p7;
    float par_p8;
    float par_p9;
    float par_p10;
    float par_p11;
} bmp390_calib_data_s;

/* Raw data struct */
typedef struct
{
    uint32_t temp;
    uint32_t pressure;
} bmp390_raw_data_s;

/* Interrupt struct */
typedef struct
{
    bool data_ready;
    uint32_t timestamp;
} bmp390_interrupt_data_s;

/* User data struct */
typedef struct

{
    float temp_c;
    float pressure_pa;
    uint32_t timestamp;
} bmp390_data;

#endif /* BMP390_DATA_H */
