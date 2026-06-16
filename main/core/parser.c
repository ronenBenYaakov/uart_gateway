#include "parser.h"
#include <string.h>
#include <stdlib.h>

#include "logger.h"
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include "protocol.h"

int parser_parse(const char *input, command_t *cmd)
{
    if (!input || !cmd)
        return -1;

    memset(cmd, 0, sizeof(*cmd));

    // PUT <id> <value>
    if (strncmp(input, "PUT", 3) == 0)
    {
        unsigned long id;
        float value;

        if (sscanf(input, "PUT %lu %f", &id, &value) == 2)
        {
            cmd->type = CMD_PUT;
            cmd->id = (uint32_t)id;
            cmd->value = value;
            return 0;
        }

        return -1;
    }

    // GET <id>
    if (strncmp(input, "GET", 3) == 0)
    {
        unsigned long id;

        if (sscanf(input, "GET %lu", &id) == 1)
        {
            cmd->type = CMD_GET;
            cmd->id = (uint32_t)id;
            return 0;
        }

        return -1;
    }

    // LIST
    if (strncmp(input, "LIST", 4) == 0)
    {
        cmd->type = CMD_LIST;
        return 0;
    }

    // DELETE <id>
    if (strncmp(input, "DELETE", 6) == 0)
    {
        unsigned long id;

        if (sscanf(input, "DELETE %lu", &id) == 1)
        {
            cmd->type = CMD_DELETE;
            cmd->id = (uint32_t)id;
            return 0;
        }

        return -1;
    }

    cmd->type = CMD_UNKNOWN;
    return -1;
}