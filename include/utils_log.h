#ifndef UTILS_LOG_H
#define UTILS_LOG_H

#ifdef __cplusplus
extern "C" {
#endif

/* =========================
 * Configuratie
 * ========================= */

/* Logging globaal aan/uit */
#ifndef LOG_ENABLE
#define LOG_ENABLE 1
#endif

/* Assert globaal aan/uit (debug only) */
#ifndef LOG_ASSERT_ENABLE
#define LOG_ASSERT_ENABLE 1
#endif

/* Compile-time log level */
#ifndef LOG_LEVEL
#define LOG_LEVEL LOG_LEVEL_INFO
#endif

/* Log buffer grootte */
#ifndef LOG_BUFFER_SIZE
#define LOG_BUFFER_SIZE 128
#endif

/* =========================
 * Types
 * ========================= */

typedef enum {
    LOG_LEVEL_ERROR = 0,
    LOG_LEVEL_WARN,
    LOG_LEVEL_INFO,
    LOG_LEVEL_DEBUG
} log_level_t;

/* Output callback (UART, printf, RTT, etc.) */
typedef void (*log_output_fn_t)(const char *msg);

/* =========================
 * API
 * ========================= */

/**
 * @brief Initialiseert logging
 * @param output_fn Functie die logstrings uitvoert.
 *                  NULL = logging wordt genegeerd
 */
void log_init(log_output_fn_t output_fn);

/* Interne log functie (gebruik via macro's) */
void log_write(log_level_t level,
               const char *file,
               int line,
               const char *fmt,
               ...);

/* =========================
 * Logging macro's
 * ========================= */

#if LOG_ENABLE && (LOG_LEVEL >= LOG_LEVEL_ERROR)
#define LOG_ERROR(fmt, ...) \
    log_write(LOG_LEVEL_ERROR, __FILE__, __LINE__, fmt, ##__VA_ARGS__)
#else
#define LOG_ERROR(...)
#endif

#if LOG_ENABLE && (LOG_LEVEL >= LOG_LEVEL_WARN)
#define LOG_WARN(fmt, ...) \
    log_write(LOG_LEVEL_WARN, __FILE__, __LINE__, fmt, ##__VA_ARGS__)
#else
#define LOG_WARN(...)
#endif

#if LOG_ENABLE && (LOG_LEVEL >= LOG_LEVEL_INFO)
#define LOG_INFO(fmt, ...) \
    log_write(LOG_LEVEL_INFO, __FILE__, __LINE__, fmt, ##__VA_ARGS__)
#else
#define LOG_INFO(...)
#endif

#if LOG_ENABLE && (LOG_LEVEL >= LOG_LEVEL_DEBUG)
#define LOG_DEBUG(fmt, ...) \
    log_write(LOG_LEVEL_DEBUG, __FILE__, __LINE__, fmt, ##__VA_ARGS__)
#else
#define LOG_DEBUG(...)
#endif

/* =========================
 * Assert (debug only)
 * ========================= */

#if LOG_ASSERT_ENABLE
#define LOG_ASSERT(x)                                      \
    do {                                                   \
        if (!(x)) {                                       \
            LOG_ERROR("ASSERT FAILED: %s", #x);            \
            while (1) { }                                 \
        }                                                  \
    } while (0)
#else
#define LOG_ASSERT(x) ((void)0)
#endif

#ifdef __cplusplus
}
#endif

#endif /* UTILS_LOG_H */