#include "router.h"

#include "db_engine.h"
#include "logger.h"

void router_handle(const command_t *cmd)
{
    switch (cmd->type)
    {
        case CMD_PUT:
            db_put(cmd->id, cmd->value);
            LOG_INFO("PUT id=%lu value=%.2f",
                     (unsigned long)cmd->id, cmd->value);
            break;

        case CMD_GET:
        {
            db_device_t d;

            if (db_get(cmd->id, &d))
            {
                LOG_INFO("GET id=%lu value=%.2f last=%lu",
                         (unsigned long)d.id,
                         d.value,
                         (unsigned long)d.last_seen_ms);
            }
            else
            {
                LOG_WARN("GET failed id=%lu",
                         (unsigned long)cmd->id);
            }
            break;
        }

        case CMD_LIST:
        {
            db_device_t list[DB_MAX_DEVICES];
            int n = db_list(list, DB_MAX_DEVICES);

            for (int i = 0; i < n; i++)
            {
                LOG_INFO("id=%lu value=%.2f",
                         (unsigned long)list[i].id,
                         list[i].value);
            }
            break;
        }

        case CMD_DELETE:
            db_delete(cmd->id);
            LOG_INFO("DELETE id=%lu", (unsigned long)cmd->id);
            break;

        default:
            LOG_WARN("Unknown command");
            break;
    }
}