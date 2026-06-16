#pragma once

#include "parser.h"

/*
 * Routes a parsed command to the correct subsystem
 */
void router_handle(const command_t *cmd);