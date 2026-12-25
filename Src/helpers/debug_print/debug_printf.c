#ifdef DEBUG
#include "usbd_cdc_if.h"
#include <stdio.h>

int _write(int file, char *ptr, int len)
{
    (void)file;

    uint32_t start = HAL_GetTick();
    uint8_t status;

    do
    {
        status = CDC_Transmit_FS((uint8_t *)ptr, len);

        if (HAL_GetTick() - start >= 100)
        {
            return -1;
        }

    } while (status == USBD_BUSY);

    return (status == USBD_OK) ? len : -1;
}

#endif