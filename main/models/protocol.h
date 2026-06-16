#pragma once

#include <stdint.h>

typedef enum {
    CMD_UNKNOWN,
    CMD_REGISTER,
    CMD_UPDATE,
    CMD_GET,
    CMD_LIST,
    CMD_DELETE
} command_type_t;

typedef struct {
    command_type_t type;
    uint32_t id;
    float value;
} command_t;