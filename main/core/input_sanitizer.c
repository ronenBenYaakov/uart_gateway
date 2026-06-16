#include "input_sanitizer.h"
#include <string.h>
#include <ctype.h>
#include "logger.h"

// reject dangerous / malformed inputs
bool sanitize_input(char *input)
{
    int len = strlen(input);

    if (len <= 0 || len > 128)
    {
        LOG_WARN("Rejected: invalid length");
        return false;
    }

    for (int i = 0; i < len; i++)
    {
        char c = input[i];

        // allow only safe chars
        if (!(isalnum(c) || c == ' ' || c == '.' || c == '-' || c == '\n'))
        {
            LOG_WARN("Rejected: unsafe character");
            return false;
        }
    }

    return true;
}