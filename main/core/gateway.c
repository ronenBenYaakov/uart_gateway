#include "device_registry.h"

#include <stdio.h>
#include <string.h>

#include "time_utils.h"
#include "logger.h"

static device_t devices[MAX_DEVICES];

/* ---------------------------
 * INTERNAL HELPERS
 * --------------------------*/

static uint32_t get_time_ms(void)
{
    return time_utils_get_ms();
}

static device_t* find_device(uint32_t id)
{
    for (int i = 0; i < MAX_DEVICES; i++)
    {
        if (devices[i].active && devices[i].id == id)
        {
            return &devices[i];
        }
    }
    return NULL;
}

static device_t* allocate_device(uint32_t id)
{
    for (int i = 0; i < MAX_DEVICES; i++)
    {
        if (!devices[i].active)
        {
            devices[i].id = id;
            devices[i].active = true;
            devices[i].last_seen_ms = get_time_ms();
            devices[i].packets_received = 0;
            devices[i].errors = 0;

            return &devices[i];
        }
    }

    return NULL;
}

/* ---------------------------
 * PUBLIC API
 * --------------------------*/

void device_registry_init(void)
{
    memset(devices, 0, sizeof(devices));
    LOG_INFO("Device registry initialized");
}

void device_register(uint32_t id)
{
    device_t* dev = find_device(id);

    if (dev)
    {
        LOG_WARN("Device %lu already registered", (unsigned long)id);
        return;
    }

    dev = allocate_device(id);

    if (!dev)
    {
        LOG_ERROR("Device registry full");
        return;
    }

    LOG_INFO("Device %lu registered", (unsigned long)id);
}

void device_heartbeat(uint32_t id)
{
    device_t* dev = find_device(id);

    if (!dev)
    {
        LOG_WARN("Heartbeat from unknown device %lu", (unsigned long)id);
        return;
    }

    dev->last_seen_ms = get_time_ms();
    dev->packets_received++;

    LOG_DEBUG("Heartbeat from device %lu", (unsigned long)id);
}

void device_print_status(void)
{
    LOG_INFO("=== DEVICE STATUS ===");

    for (int i = 0; i < MAX_DEVICES; i++)
    {
        if (!devices[i].active)
        {
            continue;
        }

        LOG_INFO(
            "Device %lu | packets=%lu | last_seen=%lu ms",
            (unsigned long)devices[i].id,
            (unsigned long)devices[i].packets_received,
            (unsigned long)devices[i].last_seen_ms
        );
    }
}

void device_registry_tick(uint32_t current_time_ms)
{
    for (int i = 0; i < MAX_DEVICES; i++)
    {
        if (!devices[i].active)
        {
            continue;
        }

        uint32_t diff = current_time_ms - devices[i].last_seen_ms;

        if (diff > 10000)
        {
            LOG_WARN(
                "Device %lu OFFLINE",
                (unsigned long)devices[i].id
            );
        }
    }
}

uint32_t device_registry_size(void)
{
    uint32_t count = 0;

    for (int i = 0; i < MAX_DEVICES; i++)
    {
        if (devices[i].active)
            count++;
    }

    return count;
}

bool device_registry_get(uint32_t index, device_t *out)
{
    uint32_t count = 0;

    for (int i = 0; i < MAX_DEVICES; i++)
    {
        if (!devices[i].active)
            continue;

        if (count == index)
        {
            *out = devices[i];
            return true;
        }

        count++;
    }

    return false;
}