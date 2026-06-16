#pragma once
#include <stddef.h>
#include <stdint.h>

typedef struct {
    int (*init)(int baudrate);
    int (*read)(uint8_t *data, size_t len);
    int (*write)(const uint8_t *data, size_t len);
} uart_if_t;

extern uart_if_t uart;