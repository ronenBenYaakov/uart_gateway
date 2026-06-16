#include "db_validator.h"
#include "db_engine.h"
#include "logger.h"
#include "time_utils.h"

#define MAX_STALE_MS 10000
#define MAX_VALUE 1000.0f
#define MIN_VALUE -1000.0f

void db_validator_init(void)
{
    LOG_INFO("DB validator initialized");
}

bool db_validator_check(void)
{
    db_device_t devices[DB_MAX_DEVICES];
    int n = db_list(devices, DB_MAX_DEVICES);

    uint32_t now = time_utils_get_ms();
    bool ok = true;

    for (int i = 0; i < n; i++)
    {
        db_device_t *d = &devices[i];

        // 1. RANGE CHECK (data corruption protection)
        if (d->value > MAX_VALUE || d->value < MIN_VALUE)
        {
            LOG_ERROR("DB corruption detected: id=%lu bad value=%.2f",
                      (unsigned long)d->id, d->value);
            ok = false;
        }

        // 2. STALE DATA CHECK
        if ((now - d->last_seen_ms) > MAX_STALE_MS)
        {
            LOG_WARN("Stale record detected id=%lu",
                     (unsigned long)d->id);
        }

        // 3. ACTIVE FLAG CONSISTENCY
        if (!d->active)
        {
            LOG_ERROR("Inactive record in list id=%lu",
                      (unsigned long)d->id);
            ok = false;
        }
    }

    return ok;
}