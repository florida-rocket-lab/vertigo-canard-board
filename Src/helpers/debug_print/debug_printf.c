#ifdef DEBUG
#include "usbd_cdc_if.h"
#include <stdio.h>

int _write(int file, char *ptr, int len)
{
    (void)file;

    if (len <= 0)
        return 0;

    if (len > UINT16_MAX)
        return -1;

    uint8_t result = CDC_Transmit_FS((uint8_t *)ptr,
                                     (uint16_t)len);

    if (result == USBD_OK)
    {
        return len;
    }

    return -1;
}

#endif