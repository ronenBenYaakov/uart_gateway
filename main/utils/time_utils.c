#include "time_utils.h"

#include "freertos/FreeRTOS.h"
#include "freertos/task.h"

uint32_t time_utils_get_ms(void)
{
    return (uint32_t)(xTaskGetTickCount() * portTICK_PERIOD_MS);
}

uint32_t time_utils_get_sec(void)
{
    return time_utils_get_ms() / 1000;
}