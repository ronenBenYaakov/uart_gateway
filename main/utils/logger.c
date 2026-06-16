#include "logger.h"

#include <stdio.h>
#include <stdarg.h>

#include "freertos/FreeRTOS.h"
#include "freertos/task.h"

static log_level_t current_level = LOG_LEVEL_INFO;

static const char *level_to_string(log_level_t level)
{
    switch (level) {
        case LOG_LEVEL_ERROR:
            return "ERROR";

        case LOG_LEVEL_WARN:
            return "WARN";

        case LOG_LEVEL_INFO:
            return "INFO";

        case LOG_LEVEL_DEBUG:
            return "DEBUG";

        default:
            return "UNKNOWN";
    }
}

void logger_init(log_level_t level)
{
    current_level = level;
}

void logger_set_level(log_level_t level)
{
    current_level = level;
}

void log_message(
    log_level_t level,
    const char *file,
    int line,
    const char *fmt,
    ...)
{
    if (level > current_level) {
        return;
    }

    uint32_t uptime_ms =
        (uint32_t)(xTaskGetTickCount() * portTICK_PERIOD_MS);

    printf("[%lu ms] [%s] [%s:%d] ",
           (unsigned long)uptime_ms,
           level_to_string(level),
           file,
           line);

    va_list args;
    va_start(args, fmt);
    vprintf(fmt, args);
    va_end(args);

    printf("\n");
}