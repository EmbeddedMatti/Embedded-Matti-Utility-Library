#include "utils_log.h"

#include <stdio.h>
#include <stdarg.h>

/* =========================
 * Interne state
 * ========================= */

static log_output_fn_t log_output = 0;

/* =========================
 * Interne helpers
 * ========================= */

static const char *log_level_str(log_level_t level)
{
    switch (level) {
        case LOG_LEVEL_ERROR: return "E";
        case LOG_LEVEL_WARN:  return "W";
        case LOG_LEVEL_INFO:  return "I";
        case LOG_LEVEL_DEBUG: return "D";
        default:              return "?";
    }
}

/* =========================
 * API implementatie
 * ========================= */

void log_init(log_output_fn_t output_fn)
{
    log_output = output_fn;
}


void log_write(log_level_t level,
               const char *file,
               int line,
               const char *fmt,
               ...)
{
    if (!log_output) {
        return;
    }

    char buffer[LOG_BUFFER_SIZE];

    int len = snprintf(buffer,
                       sizeof(buffer),
                       "[%s] %s:%d ",
                       log_level_str(level),
                       file,
                       line);

    if (len < 0 || len >= (int)sizeof(buffer)) {
        return;
    }

    va_list args;
    va_start(args, fmt);
    vsnprintf(&buffer[len],
              sizeof(buffer) - len,
              fmt,
              args);
    va_end(args);

    log_output(buffer);
    log_output("\n");
}
