#pragma once

#include <stdint.h>
#include "protocol.h"
/*
 * Parses a raw UART line into a structured command
 * Returns 0 on success, -1 on failure
 */
int parser_parse(const char *input, command_t *out_cmd);