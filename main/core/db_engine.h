#pragma once

#include <stdint.h>
#include <stdbool.h>

#define DB_MAX_DEVICES 32

typedef struct {
    uint32_t id;
    float value;
    uint32_t last_seen_ms;
    bool active;
} db_device_t;

void db_init(void);

bool db_put(uint32_t id, float value);
bool db_get(uint32_t id, db_device_t *out);
int db_list(db_device_t *out, int max);
bool db_delete(uint32_t id);