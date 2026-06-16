#pragma once

#include <stdint.h>

/*
 * Returns system uptime in milliseconds
 */
uint32_t time_utils_get_ms(void);

/*
 * Returns system uptime in seconds
 */
uint32_t time_utils_get_sec(void);