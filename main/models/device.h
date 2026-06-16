#pragma once

#include <stdint.h>
#include <stdbool.h>

typedef struct {
    uint32_t id;

    // hardware info
    uint16_t hw_version;
    char hw_model[16];

    // software info
    char fw_version[16];
    char build_id[16];

    // runtime state
    uint32_t last_seen_ms;
    uint32_t packets_received;

    bool active;
} device_t;