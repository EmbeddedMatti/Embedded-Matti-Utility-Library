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
 * @brief Initialize the logging system with a custom output function
 *
 * Step-by-step explanation:
 * 1. Store the provided output function pointer in the static module variable
 *    Example: log_init(my_custom_printer) → log_output = my_custom_printer
 * 2. All subsequent log_write() calls will use this registered output function
 *    Example: If NULL is passed, logging becomes a no-op (disabled)
 * 3. The function pointer is called later with fully formatted log strings
 *    Example: log_output("[E] main.c:42 Error occurred\n")
 *
 * Edge cases / notes:
 * - If output_fn is NULL, logging is effectively disabled (log_write returns early)
 * - This function must be called before any log_write() calls to avoid silent failures
 * - Only one output function can be active at a time (overwrites previous)
 * - No validation of the function pointer is performed (caller's responsibility)
 *
 * Examples:
 * \code{.c}
 * // Example 1: Initialize with stdout
 * log_init(printf);    // All logs now print to stdout
 *
 * // Example 2: Initialize with custom function
 * void my_logger(const char *msg) {  custom handling  }
 * log_init(my_logger);  // Switch to custom output
 *
 * // Example 3: Disable logging
 * log_init(NULL);       // No output will be produced
 * \endcode
 *
 * Optional mnemonic / summary:
 * - Register the output sink before logging anything
 *
 * @param output_fn Function pointer to handle log output, or NULL to disable logging
 * @return void
 */
void log_init(log_output_fn_t output_fn);

/**
 * @brief Write a formatted log message with level, file, and line information
 *
 * Step-by-step explanation:
 * 1. Check if a log output function is registered; return early if not (no-op)
 *    Example: If log_init(NULL) was called, function returns immediately
 * 2. Format the log prefix with level letter, filename, and line number
 *    Example: "[E] main.c:42 " for error level, file "main.c", line 42
 * 3. Append the user-provided formatted message using va_list (printf-style)
 *    Example: fmt="User %s", args=(Alice) → "User Alice" appended to buffer
 * 4. Call the registered output function twice: once with message, once with newline
 *    Example: log_output("[E] main.c:42 User Alice") then log_output("\n")
 *
 * Edge cases / notes:
 * - Buffer size is limited to LOG_BUFFER_SIZE; truncation occurs silently if exceeded
 * - If snprintf fails (returns -1 or >= buffer size), the function aborts early
 * - If vsnprintf overflows the remaining buffer, the message is truncated
 * - No guard against format string attacks; caller must ensure fmt is trusted
 * - The output function is called twice (message + newline), not as a single call
 * - Level must be one of LOG_LEVEL_ERROR, LOG_LEVEL_WARN, LOG_LEVEL_INFO, LOG_LEVEL_DEBUG
 *
 * Examples:
 * \code{.c}
 * // Example 1: Error message with level and location
 * log_write(LOG_LEVEL_ERROR, "main.c", 42, "Failed to open file: %s", "config.txt");
 * // Output: "[E] main.c:42 Failed to open file: config.txt\n"
 *
 * // Example 2: Info message with variable substitution
 * log_write(LOG_LEVEL_INFO, "app.c", 15, "User logged in: ID=%d", 1001);
 * // Output: "[I] app.c:15 User logged in: ID=1001\n"
 *
 * // Example 3: Warning with multiple parameters
 * log_write(LOG_LEVEL_WARN, "utils.c", 8, "Value %d exceeds limit %d", 500, 256);
 * // Output: "[W] utils.c:8 Value 500 exceeds limit 256\n"
 * \endcode
 *
 * Optional mnemonic / summary:
 * - Prefix + format + append = complete timestamped log line
 *
 * @param level Log level (LOG_LEVEL_ERROR, WARN, INFO, or DEBUG)
 * @param file Source filename (typically __FILE__)
 * @param line Line number (typically __LINE__)
 * @param fmt Printf-style format string
 * @param ... Variable arguments corresponding to fmt
 * @return void
 */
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

/* =========================
 * Quick Start Example
 * ========================= */
 
/**
 * @page logging_quickstart Logging Quick Start Guide
 *
 * @section example_basic Basic Example
 *
 * Here's a minimal example to get started with the logging library:
 *
 * @code{.c}
 * #include "utils_log.h"
 * #include <stdio.h>
 *
 * // Custom output function (or use printf directly)
 * void my_logger(const char *msg) {
 *     printf("%s", msg);
 * }
 *
 * int main(void) {
 *     // Initialize logging with output function
 *     log_init(my_logger);
 *
 *     // Use the logging macros
 *     LOG_INFO("Application started");
 *     LOG_DEBUG("Debug information: counter = %d", 42);
 *     LOG_WARN("Warning: low battery at %d%%", 15);
 *     LOG_ERROR("Error: failed to open file: %s", "config.txt");
 *
 *     // Assertions for debugging
 *     int value = 100;
 *     LOG_ASSERT(value > 0);  // Passes
 *     LOG_ASSERT(value < 50); // Would fail and infinite loop
 *
 *     // Disable logging
 *     log_init(NULL);
 *     LOG_INFO("This won't print");
 *
 *     return 0;
 * }
 * @endcode
 *
 * @section example_output Expected Output
 *
 * @code
 * [I] main.c:12 Application started
 * [D] main.c:13 Debug information: counter = 42
 * [W] main.c:14 Warning: low battery at 15%
 * [E] main.c:15 Error: failed to open file: config.txt
 * @endcode
 *
 * @section example_configuration Compile-Time Configuration
 *
 * Customize logging behavior in your build system or source:
 *
 * @code{.c}
 * // In your build flags or at the top of your file:
 * #define LOG_ENABLE 1              // Enable/disable logging globally
 * #define LOG_LEVEL LOG_LEVEL_INFO  // Set minimum log level
 * #define LOG_BUFFER_SIZE 256       // Adjust buffer size
 * #define LOG_ASSERT_ENABLE 1       // Enable/disable assertions
 *
 * #include "utils_log.h"
 * @endcode
 *
 * @section example_embedded Embedded Systems Integration
 *
 * For embedded systems, replace the output function with UART, RTT, or Flash:
 *
 * @code{.c}
 * // UART example
 * void uart_logger(const char *msg) {
 *     uart_send_string(msg);
 * }
 *
 * // SEGGER RTT example
 * void rtt_logger(const char *msg) {
 *     SEGGER_RTT_WriteString(0, msg);
 * }
 *
 * void init_logging(void) {
 *     log_init(uart_logger);  // or rtt_logger, etc.
 * }
 * @endcode
 */

#ifdef __cplusplus
}
#endif

#endif /* UTILS_LOG_H */
