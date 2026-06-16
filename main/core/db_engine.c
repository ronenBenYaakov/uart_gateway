#include "db_engine.h"
#include <string.h>
#include "time_utils.h"
#include "logger.h"

static db_device_t table[DB_MAX_DEVICES];

static uint32_t now(void)
{
    return time_utils_get_ms();
}

void db_init(void)
{
    memset(table, 0, sizeof(table));
    LOG_INFO("DB engine initialized");
}

static db_device_t* find(uint32_t id)
{
    for (int i = 0; i < DB_MAX_DEVICES; i++)
    {
        if (table[i].active && table[i].id == id)
            return &table[i];
    }
    return NULL;
}

static db_device_t* alloc(uint32_t id)
{
    for (int i = 0; i < DB_MAX_DEVICES; i++)
    {
        if (!table[i].active)
        {
            table[i].active = true;
            table[i].id = id;
            table[i].value = 0;
            table[i].last_seen_ms = now();
            return &table[i];
        }
    }
    return NULL;
}

bool db_put(uint32_t id, float value)
{
    db_device_t *d = find(id);

    if (!d)
        d = alloc(id);

    if (!d)
        return false;

    d->value = value;
    d->last_seen_ms = now();

    return true;
}

bool db_get(uint32_t id, db_device_t *out)
{
    db_device_t *d = find(id);

    if (!d)
        return false;

    *out = *d;
    return true;
}

int db_list(db_device_t *out, int max)
{
    int count = 0;

    for (int i = 0; i < DB_MAX_DEVICES && count < max; i++)
    {
        if (table[i].active)
            out[count++] = table[i];
    }

    return count;
}

bool db_delete(uint32_t id)
{
    db_device_t *d = find(id);

    if (!d)
        return false;

    memset(d, 0, sizeof(db_device_t));
    return true;
}