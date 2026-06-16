#include "monitor.h"

#include <stdio.h>
#include "time_utils.h"
#include "logger.h"
#include "device.h"
#include "device_registry.h"
#include "freertos/FreeRTOS.h"
#include "freertos/task.h"

static uint32_t get_time_ms(void)
{
    return (uint32_t)(xTaskGetTickCount() * portTICK_PERIOD_MS);
}

void monitor_init(void)
{
    LOG_INFO("Monitor initialized");
}

void monitor_tick(void)
{
    uint32_t now = time_utils_get_ms();

    // Check for offline devices
    device_registry_tick(now);
}


void monitor_print_summary(void)
{
    LOG_INFO("=== SYSTEM MONITOR ===");

    uint32_t total = device_registry_size();

    uint32_t packets = 0;
    uint32_t errors = 0;

    device_t dev;

    for (uint32_t i = 0; i < total; i++)
    {
        if (!device_registry_get(i, &dev))
            continue;

        packets += dev.packets_received;
        errors += dev.errors;
    }

    LOG_INFO("Devices: %lu", (unsigned long)total);
    LOG_INFO("Packets: %lu", (unsigned long)packets);
    LOG_INFO("Errors: %lu", (unsigned long)errors);
}