#pragma once

#include <stddef.h>
#include <stdint.h>

/*
 * Initialize UART driver
 */
void uart_init(int baudrate);

/*
 * Read bytes from UART
 * Returns number of bytes read
 */
int uart_read(uint8_t *buffer, size_t len);

/*
 * Write bytes to UART
 * Returns number of bytes written
 */
int uart_write(const uint8_t *data, size_t len);