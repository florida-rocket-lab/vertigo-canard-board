#include "stm32h7xx_hal.h"
#include "lsm6dsox_data.h"
#include "lsm6dsox.h"

#ifdef LSM6_DEBUG
#include <stdio.h>
#endif

/* Useful SPI macros */
#define SPI_READ_BIT (1<<7)
#define SPI_TIMEOUT_MS 10u

/* Change these to match the FSR of the accelerometer and gyro */
#define LSM6_ACCEL_CURRENT_SENSITIVITY LSM6_ACCEL_SENSITIVITY_2G
#define LSM6_GYRO_CURRENT_SENSITIVITY LSM6_GYRO_SENSITIVITY_250DPS

/* Macro to check the result of a lsm6 read/write */
#define LSM6_CHECK(CALL)                               \
    do {                                               \
        lsm6_result_t status = (CALL);                 \
        if (status != LSM6_SUCCESS) { return status; } \
    } while (0)

/* GLOBAL VARIABLE DECLARATIONS */
static uint32_t time_offset = 0;

/* STATIC FUNCTION DECLARATIONS */
static lsm6_result_t lsm6_read(lsm6_device_s *device, lsm6_reg_t reg, uint8_t *rx_data, uint16_t size);
static lsm6_result_t lsm6_write(lsm6_device_s *device, lsm6_reg_t reg, const uint8_t *tx_data);
static lsm6_result_t lsm6_fifo_read(lsm6_device_s *device, lsm6_fifo_data_s *fifo_buf, uint16_t size);

/* CONVERSION FUNCTION DECLARATIONS */
static inline float lsm6_accel_to_g(int16_t raw_data);
static inline float lsm6_gyro_to_dps(int16_t raw_data);
static inline float lsm6_temp_to_C(int16_t raw_data);
static inline uint64_t lsm6_timestamp_to_us(uint32_t raw_data);
static inline float lsm6_timestamp_to_ms(uint32_t raw_data);

/* FUNCTION DEFINITIONS */
lsm6_result_t lsm6_init(lsm6_device_s *device, TIM_HandleTypeDef *htim)
{
    /* Check if any pointers used are NULL */
    if (device == NULL || device->hspi == NULL || device->CS_GPIOx == NULL) 
    {
        #ifdef LSM6_DEBUG
        printf("[ERROR] [LSM6] [INIT] Device struct or some of the device struct's contents are NULL.\n");
        #endif

        return LSM6_ERROR;
    }

    /* Read WHO_AM_I register to verify device is right and SPI works */
    uint8_t result;
    LSM6_CHECK(lsm6_read(device, LSM6_REG_WHO_AM_I, &result, 1));

    if (result != LSM6_DEVID) 
    {
        #ifdef LSM6_DEBUG
        printf("[ERROR] [LSM6] [INIT] DEVID mismatch: %X != %X.\n", LSM6_DEVID, result);
        #endif

        return LSM6_WRONG_DEVICE;
    }

    /* Perform a software reset */
    result = LSM6_CTRL3_SW_RESET;
    LSM6_CHECK(lsm6_write(device, LSM6_REG_CTRL3_C, &result));
    HAL_Delay(1);

    /* Ensure that mutiple bytes can be read via SPI */
    result = LSM6_CTRL3_BDU | LSM6_CTRL3_IF_INC;
    LSM6_CHECK(lsm6_write(device, LSM6_REG_CTRL3_C, &result));

    /* Disable I2C to save on power consumption */
    result = LSM6_CTRL4_I2C_DISABLE;
    LSM6_CHECK(lsm6_write(device, LSM6_REG_CTRL4_C, &result));

    /* Set INT1 pin to be triggered when 3 entries are inside of FIFO */
    result = LSM6_INT1_CTRL_FIFO_TH;
    LSM6_CHECK(lsm6_write(device, LSM6_REG_INT1_CTRL, &result));

    /* Set FIFO watermark (threshold) to 3 entries */
    result = LSM6_FIFO_CTRL1_WTM(3);
    LSM6_CHECK(lsm6_write(device, LSM6_REG_FIFO_CTRL1, &result));

    /* Set FIFO BDR for accelerometer and gyroscope to match its ODR */
    result = LSM6_FIFO_CTRL3_BDR_XL_208Hz | LSM6_FIFO_CTRL3_BDR_GY_208Hz;
    LSM6_CHECK(lsm6_write(device, LSM6_REG_FIFO_CTRL3, &result));

   /* Set timestamp counter to be batched in FIFO and set FIFO mode to continuous */
    result = LSM6_FIFO_CTRL4_DEC_TS_BATCH_1 | LSM6_FIFO_CTRL4_FIFO_MODE_CONTINUOUS;
    LSM6_CHECK(lsm6_write(device, LSM6_REG_FIFO_CTRL4, &result));
    
    /* Enable accelerometer and set its ODR to 208Hz and FS range to +-2g */
    result = LSM6_CTRL1_ODR_XL_208Hz | LSM6_CTRL1_FS_XL_2G;
    LSM6_CHECK(lsm6_write(device, LSM6_REG_CTRL1_XL, &result));

    /* Enable gyroscope and set its ODR to 208Hz and FS range to +-250 dps */
    result = LSM6_CTRL2_ODR_G_208Hz | LSM6_CTRL2_FS_G_250DPS;
    LSM6_CHECK(lsm6_write(device, LSM6_REG_CTRL2_G, &result));

    /* Enable timestamp counter */
    result = LSM6_CTRL10_TIMESTAMP_EN;
    LSM6_CHECK(lsm6_write(device, LSM6_REG_CTRL10_C, &result));

    /* Record a time offset to make LSM6 generated timestamps consistent with MCU */
    if (htim != NULL) 
    {
        time_offset = __HAL_TIM_GET_COUNTER(htim);
    }

    #ifdef LSM6_DEBUG
    printf("[DEBUG] [LSM6] [INIT] Function completed successfully.\n");
    #endif

    return LSM6_SUCCESS;
}

lsm6_result_t lsm6_get_accel_data(lsm6_device_s *device, lsm6_accel_data_s *data) 
{
    /* Check if any pointers used are NULL */
    if (device == NULL || device->hspi == NULL || device->CS_GPIOx == NULL || data == NULL) 
    {
        #ifdef LSM6_DEBUG
        printf("[ERROR] [LSM6] [ACCELEROMETER DATA] Data struct, device struct, or some of the device struct's contents are NULL.\n");
        #endif

        return LSM6_ERROR;
    }

    /* Read data from the accelerometer */
    lsm6_accel_raw_data_u accel_data = {0};
    LSM6_CHECK(lsm6_read(device, LSM6_REG_OUTX_L_A, accel_data.bytes, 6));

    /* Store the converted valuse into the data pointer */
    data->accel_x = lsm6_accel_to_g(accel_data.raw_x);
    data->accel_y = lsm6_accel_to_g(accel_data.raw_y);
    data->accel_z = lsm6_accel_to_g(accel_data.raw_z);

    /* Read and store data from timestamp counter */
    lsm6_timestamp_raw_data_u time_data = {0};
    LSM6_CHECK(lsm6_read(device, LSM6_REG_TIMESTAMP0, time_data.bytes, 4));
    data->timestamp_us = lsm6_timestamp_to_us(time_data.raw_data);

    #ifdef LSM6_DEBUG
    printf("[DEBUG] [LSM6] [ACCELEROMETER DATA] Function completed successfully.\n");
    #endif

    return LSM6_SUCCESS;
}

lsm6_result_t lsm6_get_gyro_data(lsm6_device_s *device, lsm6_gyro_data_s *data) 
{
    /* Check if any pointers used are NULL */
    if (device == NULL || device->hspi == NULL || device->CS_GPIOx == NULL || data == NULL) 
    {
        #ifdef LSM6_DEBUG
        printf("[ERROR] [LSM6] [GYRO DATA] Data struct, device struct, or some of the device struct's contents are NULL.\n");
        #endif

        return LSM6_ERROR;
    }

    /* Read data from the gyroscope */
    lsm6_gyro_raw_data_u gyro_data = {0};
    LSM6_CHECK(lsm6_read(device, LSM6_REG_OUTX_L_G, gyro_data.bytes, 6));

    /* Store the converted valuse into the data pointer */
    data->gyro_x = lsm6_gyro_to_dps(gyro_data.raw_x);
    data->gyro_y = lsm6_gyro_to_dps(gyro_data.raw_y);
    data->gyro_z = lsm6_gyro_to_dps(gyro_data.raw_z);

    /* Read and store data from timestamp counter */
    lsm6_timestamp_raw_data_u time_data = {0};
    LSM6_CHECK(lsm6_read(device, LSM6_REG_TIMESTAMP0, time_data.bytes, 4));
    data->timestamp_us = lsm6_timestamp_to_us(time_data.raw_data);

    #ifdef LSM6_DEBUG
    printf("[DEBUG] [LSM6] [GYRO DATA] Function completed successfully.\n");
    #endif

    return LSM6_SUCCESS;
}

lsm6_result_t lsm6_get_temp_data(lsm6_device_s *device, float *data) 
{
    if (device == NULL || device->hspi == NULL || device->CS_GPIOx == NULL || data == NULL) 
    {
        #ifdef LSM6_DEBUG
        printf("[ERROR] [LSM6] [TEMPERATURE DATA] Data struct, device struct, or some of the device struct's contents are NULL.\n");
        #endif

        return LSM6_ERROR;
    }

    lsm6_temp_raw_data_u temp_data = {0};
    LSM6_CHECK(lsm6_read(device, LSM6_REG_OUT_TEMP_L, temp_data.bytes, 2));
    *data = lsm6_temp_to_C(temp_data.raw_data);

    #ifdef LSM6_DEBUG
    printf("[DEBUG] [LSM6] [TEMPERATURE DATA] Function completed successfully.\n");
    #endif

    return LSM6_SUCCESS;
}

// FIXME : Make sure all function exit paths set samples read
lsm6_result_t lsm6_get_fifo_data(lsm6_device_s *device, lsm6_accel_data_s *accel_buf, lsm6_gyro_data_s *gyro_buf, uint16_t buf_capacity, uint16_t *samples_read)
{
    /* Check if any pointers used are NULL */
    if (device == NULL || device->hspi == NULL || device->CS_GPIOx == NULL || accel_buf == NULL || gyro_buf == NULL) 
    {
        #ifdef LSM6_DEBUG
        printf("[ERROR] [LSM6] [FIFO DATA] One or more parameters are NULL or device struct contents contains a pointer to NULL.\n");
        #endif

        return LSM6_ERROR;
    }

    /* Read raw count of FIFO entries in storage */
    lsm6_fifo_status_u fifo_status = {0};
    LSM6_CHECK(lsm6_read(device, LSM6_REG_FIFO_STATUS1, fifo_status.bytes, 2));

    /* Check if FIFO is completely full */
    if (fifo_status.fifo_ovr_ia) 
    {
        #ifdef LSM6_DEBUG
        printf("[WARNING] [LSM6] [FIFO DATA] FIFO is completely full, old data has been discarded to make way for new data.\n");
        #endif

        // return LSM6_ERROR; /* Uncomment if FIFO is not in continuous mode */
    }

    /* Check if there is data in FIFO */
    if (!fifo_status.fifo_wtm_ia) 
    {
        #ifdef LSM6_DEBUG
        printf("[DEBUG] [LSM6] [FIFO DATA] FIFO doesn't have a new bach. Function returned early.\n");
        #endif

        return LSM6_DATA_NOT_READY;
    }

    /* Format raw count data to something usable */
    uint16_t fifo_count = fifo_status.diff_fifo;

    #ifdef LSM6_DEBUG
    if (fifo_count % 3 != 0)
        printf("[WARNING] [LSM6] [FIFO DATA] FIFO count (%d) should be divisible by 3. Function expects batches of 3 entries, some data won't be read or data is currently being written to FIFO.\n", fifo_count);
    #endif

    /* Read all FIFO entries */
    uint16_t max_capacity = (buf_capacity > fifo_count / 3) ? (fifo_count / 3) * 3: buf_capacity * 3;
    lsm6_fifo_data_s fifo_buf[max_capacity];
    LSM6_CHECK(lsm6_fifo_read(device, &fifo_buf[0], max_capacity));

    /* Parse FIFO entries in storage in batches of 3 entries (accelerometer, gyroscope, and timestamp data are the expected entries) */
    uint16_t batch_index = 0;
    for ( ; batch_index < fifo_count / 3 && batch_index < buf_capacity; ++batch_index) 
    {
        /* Variables used to verify the batch was received properly */
        uint8_t entry_flags = 0;
        uint8_t cnt_buf[3]; 
        UNUSED(cnt_buf); /* Stops unused warning when LSM6_DEBUG isn't defined */   
        
        /* Loop through entries in the batch and convert raw data to useable data based on tag */
        for (uint16_t entry_index = batch_index * 3; entry_index < (batch_index * 3) + 3; ++entry_index) 
        {
            switch (fifo_buf[entry_index].tag_id)
            {
                case LSM6_TAG_ACCEL:
                    entry_flags |= (1<<0);
                    accel_buf[batch_index].accel_x = lsm6_accel_to_g((int16_t)(((uint16_t)fifo_buf[entry_index].data[1]<<8) | fifo_buf[entry_index].data[0]));
                    accel_buf[batch_index].accel_y = lsm6_accel_to_g((int16_t)(((uint16_t)fifo_buf[entry_index].data[3]<<8) | fifo_buf[entry_index].data[2]));
                    accel_buf[batch_index].accel_z = lsm6_accel_to_g((int16_t)(((uint16_t)fifo_buf[entry_index].data[5]<<8) | fifo_buf[entry_index].data[4]));
                    break;
                case LSM6_TAG_GYRO:
                    entry_flags |= (1<<1);
                    gyro_buf[batch_index].gyro_x = lsm6_gyro_to_dps((int16_t)(((uint16_t)fifo_buf[entry_index].data[1]<<8) | fifo_buf[entry_index].data[0]));
                    gyro_buf[batch_index].gyro_y = lsm6_gyro_to_dps((int16_t)(((uint16_t)fifo_buf[entry_index].data[3]<<8) | fifo_buf[entry_index].data[2]));
                    gyro_buf[batch_index].gyro_z = lsm6_gyro_to_dps((int16_t)(((uint16_t)fifo_buf[entry_index].data[5]<<8) | fifo_buf[entry_index].data[4]));
                    break;
                case LSM6_TAG_TIME:
                    entry_flags |= (1<<2);
                    uint64_t converted_timestamp = lsm6_timestamp_to_us((((uint32_t)fifo_buf[entry_index].data[3]<<24) | ((uint32_t)fifo_buf[entry_index].data[2]<<16) | ((uint32_t)fifo_buf[entry_index].data[1]<<8) | (uint32_t)fifo_buf[entry_index].data[0]));
                    accel_buf[batch_index].timestamp_us = converted_timestamp;
                    gyro_buf[batch_index].timestamp_us = converted_timestamp;
                    break;
                default:
                    #ifdef LSM6_DEBUG
                    printf("[WARNING] [LSM6] [FIFO DATA] Read FIFO entry with a tag that doesn't have a conversion statement. Tag : %d\n", fifo_buf[entry_index].tag_id);
                    #endif
                    break;
            }

            cnt_buf[entry_index] = fifo_buf[entry_index].tag_cnt;
        }

        /* Verify that there was no entries with repeated tags */
        #ifdef LSM6_DEBUG
        if (entry_flags != 7)
        {
            printf("[WARNING] [LSM6] [FIFO DATA] FIFO batch had entries with the same tag: 7 != %d\n", entry_flags);
        }
        #endif

        /* Verify all entries came from the same batch */
        #ifdef LSM6_DEBUG
        if (cnt_buf[0] != cnt_buf[1] || cnt_buf[1] != cnt_buf[2]) 
        {
            printf("[WARNING] [LSM6] [FIFO DATA] FIFO batch entries don't share the same count: %d != %d != %d\n", cnt_buf[0], cnt_buf[1], cnt_buf[2]);
        }
        #endif
    }

    #ifdef LSM6_DEBUG
    if (batch_index == buf_capacity) 
    {
        printf("[WARNING] [LSM6] [FIFO DATA] FIFO hit buffer capacity, not all data from FIFO was read.\n");
    }
    #endif

    if (samples_read != NULL) 
    {
        *samples_read = batch_index;
    }
    
    return LSM6_SUCCESS;
}

static lsm6_result_t lsm6_read(lsm6_device_s *device, lsm6_reg_t reg, uint8_t *rx_data, uint16_t size) 
{
    uint8_t rx_buf[1 + size]; /* Holds data from LSM6 regs */
    uint8_t tx_buf[1 + size]; /* Holds register + read bit */

    tx_buf[0] = SPI_READ_BIT | reg; /* Having the read bit tells the IMU that we want to only read */

    /* Ensure remaining tx_buf values don't cause unintended writes */
    for (uint16_t i = 0; i < size; ++i) 
    {
        tx_buf[1 + i] = 0;
    }

    HAL_GPIO_WritePin(device->CS_GPIOx, device->CS_GPIO_Pin, GPIO_PIN_RESET);
    HAL_StatusTypeDef spi_status = HAL_SPI_TransmitReceive(device->hspi, &tx_buf[0], &rx_buf[0], 1 + size, SPI_TIMEOUT_MS);
    HAL_GPIO_WritePin(device->CS_GPIOx, device->CS_GPIO_Pin, GPIO_PIN_SET);

    if (spi_status != HAL_OK) 
    {
        #ifdef LSM6_DEBUG
        printf("[ERROR] [LSM6] [READ] SPI transmit receive failed.\n");
        #endif

        return LSM6_SPI_FAIL;
    }

    for (uint16_t i = 0; i < size; ++i) 
    {
        rx_data[i] = rx_buf[1 + i];
    }

    #ifdef LSM6_DEBUG
    printf("[DEBUG] [LSM6] [READ] Function completed successfully.\n");
    #endif

    return LSM6_SUCCESS;
}

static lsm6_result_t lsm6_write(lsm6_device_s *device, lsm6_reg_t reg, const uint8_t *tx_data) 
{
    uint8_t tx_buf[2];

    tx_buf[0] = reg;
    tx_buf[1] = *tx_data;

    HAL_GPIO_WritePin(device->CS_GPIOx, device->CS_GPIO_Pin, GPIO_PIN_RESET);
    HAL_StatusTypeDef spi_status = HAL_SPI_Transmit(device->hspi, &tx_buf[0], 2, SPI_TIMEOUT_MS);
    HAL_GPIO_WritePin(device->CS_GPIOx, device->CS_GPIO_Pin, GPIO_PIN_SET);

    if (spi_status != HAL_OK) 
    {
        #ifdef LSM6_DEBUG
        printf("[ERROR] [LSM6] [WRITE] SPI read or write failed.\n");
        #endif

        return LSM6_SPI_FAIL;
    }

    #ifdef LSM6_DEBUG
    printf("[DEBUG] [LSM6] [WRITE] Function completed successfully.\n");
    #endif

    return LSM6_SUCCESS;
}

static lsm6_result_t lsm6_fifo_read(lsm6_device_s *device, lsm6_fifo_data_s *fifo_buf, uint16_t size) 
{
    uint8_t rx_buf[size * 7];
    LSM6_CHECK(lsm6_read(device, LSM6_REG_FIFO_DATA_OUT_TAG, &rx_buf[0], size * 7));

    for (uint16_t i = 0; i < size; ++i) 
    {
        fifo_buf[i].tag_id = (rx_buf[i * 7] & 0b11111000) >> 3;
        fifo_buf[i].tag_cnt = rx_buf[i * 7] & 0b00000110;

        for (uint8_t j = 0; j < 6; ++j) 
        {
            fifo_buf[i].data[j] = rx_buf[i * 7 + 1 + j];
        }
    }

    #ifdef LSM6_DEBUG
    printf("[DEBUG] [LSM6] [FIFO READ] Function completed successfully.\n");
    #endif

    return LSM6_SUCCESS;
}

/* CONVERSION FUNCTIONS DEFINITIONS */
static inline float lsm6_accel_to_g(int16_t raw_data)
{
    return raw_data * LSM6_ACCEL_CURRENT_SENSITIVITY / 1000.f;
}

static inline float lsm6_gyro_to_dps(int16_t raw_data)
{
    return raw_data * LSM6_GYRO_CURRENT_SENSITIVITY / 1000.f;
}

static inline float lsm6_temp_to_C(int16_t raw_data)
{
    return raw_data / LSM6_TEMPERATURE_SENSITIVITY + 25.f;
}

static inline uint64_t lsm6_timestamp_to_us(uint32_t raw_data) 
{
    return (uint64_t)raw_data * 25u + time_offset;
}

static inline float lsm6_timestamp_to_ms(uint32_t raw_data)
{
    return lsm6_timestamp_to_us(raw_data) / 1000.f;
}
