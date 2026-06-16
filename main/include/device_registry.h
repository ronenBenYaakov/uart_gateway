#pragma once

#include <stdint.h>
#include <stdbool.h>
#include "models/device.h"

#define MAX_DEVICES 32

/*
 * Device registry API
 */

void device_registry_init(void);

void device_register(uint32_t id);
void device_heartbeat(uint32_t id);

void device_print_status(void);
void device_registry_tick(uint32_t current_time_ms);

/* iteration API */
uint32_t device_registry_size(void);
bool device_registry_get(uint32_t index, device_t *out);