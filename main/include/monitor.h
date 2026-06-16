#pragma once

#include <stdint.h>

/*
 * Initialize monitoring system
 */
void monitor_init(void);

/*
 * Periodic tick function (call in FreeRTOS task)
 */
void monitor_tick(void);

/*
 * Optional: print system summary
 */
void monitor_print_summary(void);