#pragma once

#include <stdbool.h>
#include <stdint.h>

void db_validator_init(void);
void db_validator_run(void);
bool db_validator_check(void);