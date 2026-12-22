#include "bmp390_service.h"
#include "bmp390.h"
#include "spi.h"
#include "debug_printf.h"

static bmp390_data barometer_data;

void bmp390_service_init()
{
    bmp390_init(&hspi1);
}
void bmp390_service_run()
{
    if (bmp390_get_data(&hspi1, &barometer_data) == BMP390_SUCCESS)
    {
        DEBUG_PRINTF("Temp: %f, Pressure: %f, Time: %f\n", barometer_data.temp_c, barometer_data.pressure_pa, (float)(barometer_data.timestamp / 1000.0));
    }
}