#ifndef UTILS_LOG_H
#define UTILS_LOG_H

#ifdef __cplusplus
extern "C" {
#endif

/* =========================
 * Configuratie
 * ========================= */

/* Log level definities (als #define zodat preprocessor ze kent) */
#define LOG_LEVEL_ERROR  0
#define LOG_LEVEL_WARN   1
#define LOG_LEVEL_INFO   2
#define LOG_LEVEL_DEBUG  3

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

typedef int log_level_t;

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

/**
@page logging_guide Logging Library – Complete Usage Guide

@brief Master embedded logging: from simple printf to advanced filtering, assertions, and custom output sinks.

@tableofcontents

@section log_intro Introduction

The logging library provides **lightweight, configurable logging** for embedded systems with:
- **Zero runtime overhead** when disabled (compile-time)
- **Custom output sinks** (UART, RTT, stdio, circular buffers)
- **Automatic file/line tracking** in every log message
- **Compile-time log level filtering** (ERROR, WARN, INFO, DEBUG)
- **Built-in assertion macros** for debugging
- **Small memory footprint** with configurable buffer size

This guide demonstrates how to:
- Initialize logging with different output sinks
- Use log levels and compile-time filtering effectively
- Leverage assertions for debug-only validation
- Integrate logging into embedded drivers and applications
- Configure logging for production vs. development builds
- Avoid common pitfalls (buffer overflow, format string issues, disabled assertions)

@note All logging macros expand to compile-time code elimination when disabled, making them **free in release builds**.

---

@section log_prerequisites Prerequisites & Setup

@subsection log_output_function Output Sink

Before logging, you must provide an **output function** that handles log strings. This can be:

@code{.c}
#include "utils_log.h"

// Option 1: Use printf (development/testing)
log_init(printf);

// Option 2: Custom UART function
void uart_logger(const char *msg) {
    uart_send_string(msg);  // Your UART driver
}
log_init(uart_logger);

// Option 3: SEGGER RTT (no blocking)
void rtt_logger(const char *msg) {
    SEGGER_RTT_WriteString(0, msg);
}
log_init(rtt_logger);

// Option 4: Circular buffer (flight recorder)
void ringbuffer_logger(const char *msg) {
    ringbuffer_write(&log_buffer, (uint8_t *)msg, strlen(msg));
}
log_init(ringbuffer_logger);

// Option 5: Disable logging
log_init(NULL);  // No output (useful in release builds)
@endcode

@subsection log_configuration_compile Compile-Time Configuration

Log level and enabled/disabled status are **resolved at compile time**, eliminating runtime checks:

@code{.c}
// In your build system, define before #include "utils_log.h":

// Enable or disable logging globally
-DLOG_ENABLE=1        // 1=enabled, 0=disabled

// Set minimum log level (lower levels are omitted)
-DLOG_LEVEL=LOG_LEVEL_DEBUG   // Include all levels
-DLOG_LEVEL=LOG_LEVEL_INFO    // Include INFO and above (not DEBUG)
-DLOG_LEVEL=LOG_LEVEL_WARN    // Include WARN and above
-DLOG_LEVEL=LOG_LEVEL_ERROR   // Only errors

// Configure buffer and assertions
-DLOG_BUFFER_SIZE=256         // Increase for long messages
-DLOG_ASSERT_ENABLE=1         // Debug assertions on/off
@endcode

**Typical build profiles:**

@code
Development:  -DLOG_ENABLE=1 -DLOG_LEVEL=LOG_LEVEL_DEBUG -DLOG_ASSERT_ENABLE=1
Testing:      -DLOG_ENABLE=1 -DLOG_LEVEL=LOG_LEVEL_INFO  -DLOG_ASSERT_ENABLE=1
Production:   -DLOG_ENABLE=0                             -DLOG_ASSERT_ENABLE=0
@endcode

---

@section log_examples Code Examples

@subsection log_example1 Example 1: Basic Logging with Printf

The simplest setup: initialize with printf and use all log levels.

@code{.c}
#include "utils_log.h"
#include <stdio.h>

int main(void) {
    // Step 1: Initialize logging with printf
    log_init(printf);
    
    // Step 2: Use the convenient macros
    LOG_INFO("Application startup");
    LOG_DEBUG("Initialization sequence started");
    
    // Step 3: Log with variables (printf-style formatting)
    int result = 42;
    LOG_DEBUG("Calculation result: %d", result);
    
    // Step 4: Different log levels
    LOG_WARN("This is a warning message");
    LOG_ERROR("Something went wrong: %s", "file not found");
    
    // Step 5: Complex formatting
    float voltage = 3.3;
    int count = 5;
    LOG_INFO("Sensor %d: voltage=%.2f V, samples=%d", 1, voltage, count);
    
    return 0;
}
@endcode

@par Build command:
@code
gcc -DLOG_ENABLE=1 -DLOG_LEVEL=LOG_LEVEL_DEBUG main.c utils_log.c -o app
@endcode

@par Expected Output:
@code
[I] main.c:7 Application startup
[D] main.c:8 Initialization sequence started
[D] main.c:12 Calculation result: 42
[W] main.c:15 This is a warning message
[E] main.c:16 Something went wrong: file not found
[I] main.c:20 Sensor 1: voltage=3.30 V, samples=5
@endcode

---

@subsection log_example2 Example 2: Custom UART Output for Embedded Systems

Typical embedded pattern: replace printf with UART driver.

@code{.c}
#include "utils_log.h"
#include "uart_driver.h"

// Custom output function for UART
void uart_log_output(const char *msg) {
    // Send each character via UART (can be optimized with DMA)
    uart_send_string(msg);
}

// Alternative: non-blocking variant
void uart_log_output_nonblocking(const char *msg) {
    uart_queue_message(msg);  // Queue to ISR handler
}

void init_system(void) {
    // Initialize UART first
    uart_init(115200);
    
    // Then register as log output
    log_init(uart_log_output);
    
    LOG_INFO("UART logging initialized");
}

int main(void) {
    init_system();
    
    // Now all logs go to UART instead of stdout
    LOG_DEBUG("System ready");
    LOG_INFO("Starting main application");
    
    return 0;
}
@endcode

@par Output (on UART/serial monitor):
@code
[I] main.c:21 UART logging initialized
[D] main.c:26 System ready
[I] main.c:27 Starting main application
@endcode

---

@subsection log_example3 Example 3: Compile-Time Log Level Filtering

Demonstrates how different compile-time settings eliminate logging overhead.

@code{.c}
// === Build variant 1: Full debug logging ===
// gcc -DLOG_ENABLE=1 -DLOG_LEVEL=LOG_LEVEL_DEBUG app.c

#include "utils_log.h"

void sensor_read(int sensor_id) {
    LOG_DEBUG("Reading sensor %d", sensor_id);          // INCLUDED
    int value = get_sensor(sensor_id);
    LOG_DEBUG("Sensor value: %d", value);               // INCLUDED
    LOG_INFO("Sensor %d: %d OK", sensor_id, value);     // INCLUDED
}

// === Build variant 2: Production (INFO only) ===
// gcc -DLOG_ENABLE=1 -DLOG_LEVEL=LOG_LEVEL_INFO app.c

// After compilation, this function becomes:
//
// void sensor_read(int sensor_id) {
//     // LOG_DEBUG(...) is compiled out to nothing
//     int value = get_sensor(sensor_id);
//     // LOG_DEBUG(...) is compiled out to nothing
//     LOG_INFO("Sensor %d: %d OK", sensor_id, value);   // ONLY THIS
// }

// === Build variant 3: Disabled (for testing) ===
// gcc -DLOG_ENABLE=0 app.c

// The function becomes:
//
// void sensor_read(int sensor_id) {
//     // ALL LOG_* macros compile out
//     int value = get_sensor(sensor_id);
//     // All logging removed
// }

int main(void) {
    log_init(printf);
    
    sensor_read(1);
    sensor_read(2);
    
    return 0;
}
@endcode

@par With LOG_LEVEL=LOG_LEVEL_DEBUG:
@code
[D] app.c:7 Reading sensor 1
[D] app.c:9 Sensor value: 1023
[I] app.c:10 Sensor 1: 1023 OK
[D] app.c:7 Reading sensor 2
[D] app.c:9 Sensor value: 512
[I] app.c:10 Sensor 2: 512 OK
@endcode

@par With LOG_LEVEL=LOG_LEVEL_INFO:
@code
[I] app.c:10 Sensor 1: 1023 OK
[I] app.c:10 Sensor 2: 512 OK
@endcode

@note **Code size comparison:** Debug build ≈ 200 bytes for logs; Info build ≈ 50 bytes; with LOG_ENABLE=0 → **0 bytes** for all LOG_* calls.

---

@subsection log_example4 Example 4: Assertions and Debug Validation

Using LOG_ASSERT for compile-time debug-only checks.

@code{.c}
#include "utils_log.h"

// Initialize queue with given capacity
void queue_init(queue_t *q, uint16_t capacity) {
    LOG_ASSERT(q != NULL);              // Check pointer validity
    LOG_ASSERT(capacity > 0);           // Check capacity > 0
    LOG_ASSERT(capacity <= MAX_QUEUE);  // Check reasonable size
    
    q->capacity = capacity;
    q->count = 0;
    LOG_INFO("Queue initialized: capacity=%u", capacity);
}

// Add item to queue
bool queue_push(queue_t *q, item_t item) {
    LOG_ASSERT(q != NULL);              // Catch null pointer bugs
    
    if (q->count >= q->capacity) {
        LOG_WARN("Queue full: capacity=%u", q->capacity);
        return false;
    }
    
    q->items[q->count++] = item;
    LOG_DEBUG("Item pushed: count=%u", q->count);
    return true;
}

// Remove item from queue
bool queue_pop(queue_t *q, item_t *out) {
    LOG_ASSERT(q != NULL);              // Validate input
    LOG_ASSERT(out != NULL);
    
    if (q->count == 0) {
        LOG_DEBUG("Queue empty: nothing to pop");
        return false;
    }
    
    *out = q->items[--q->count];
    LOG_DEBUG("Item popped: count=%u", q->count);
    return true;
}

int main(void) {
    log_init(printf);
    
    queue_t my_queue;
    queue_init(&my_queue, 10);
    
    // This works:
    queue_push(&my_queue, (item_t){.id = 1});
    LOG_INFO("Pushed item");
    
    // This fails at runtime (only in debug mode):
    queue_t *null_queue = NULL;
    queue_init(null_queue, 5);  // ← LOG_ASSERT catches this, infinite loops
    
    return 0;
}
@endcode

@par With LOG_ASSERT_ENABLE=1 (debug):
@code
[I] main.c:25 Queue initialized: capacity=10
[D] main.c:35 Item pushed: count=1
[I] main.c:40 Pushed item
[E] main.c:44 ASSERT FAILED: q != NULL
(infinite loop)
@endcode

@par With LOG_ASSERT_ENABLE=0 (release):
@code
[I] main.c:25 Queue initialized: capacity=10
[D] main.c:35 Item pushed: count=1
[I] main.c:40 Pushed item
(program crashes silently or continues with garbage)
@endcode

@note **Debug vs. Release:** In debug builds, assertions prevent undefined behavior. In release builds, they're removed entirely and the code runs faster (but may crash if bugs exist).

---

@subsection log_example5 Example 5: Real-World Embedded Application

Multi-module application with configurable logging for different subsystems.

@code{.c}
#include "utils_log.h"
#include "uart_driver.h"
#include "sensor_driver.h"
#include "motor_driver.h"

// ============ Sensor Module ============
typedef struct {
    int id;
    float value;
} sensor_t;

void sensor_init(sensor_t *s, int id) {
    LOG_ASSERT(s != NULL);
    s->id = id;
    s->value = 0.0;
    LOG_DEBUG("Sensor %d initialized", id);
}

void sensor_read(sensor_t *s) {
    LOG_ASSERT(s != NULL);
    float raw = analog_read(s->id);
    s->value = raw * 0.0048828125;  // Convert to voltage
    LOG_DEBUG("Sensor %d raw=%d → %.3f V", s->id, (int)raw, s->value);
    
    if (s->value > 5.0) {
        LOG_WARN("Sensor %d overvoltage: %.2f V", s->id, s->value);
    }
}

// ============ Motor Control Module ============
typedef struct {
    int id;
    int speed_percent;
} motor_t;

void motor_init(motor_t *m, int id) {
    LOG_ASSERT(m != NULL);
    m->id = id;
    m->speed_percent = 0;
    LOG_INFO("Motor %d initialized", id);
}

void motor_set_speed(motor_t *m, int speed) {
    LOG_ASSERT(m != NULL);
    LOG_ASSERT(speed >= 0 && speed <= 100);
    
    if (m->speed_percent != speed) {
        m->speed_percent = speed;
        LOG_INFO("Motor %d speed: %d%%", m->id, speed);
        pwm_set_duty(m->id, speed);
    }
}

// ============ Main Application ============
int main(void) {
    // Initialize UART and logging
    uart_init(115200);
    log_init(uart_log_output);
    
    LOG_INFO("=== System Startup ===");
    LOG_DEBUG("Build: DEBUG (all messages enabled)");
    
    // Initialize sensors
    sensor_t temp_sensor, voltage_sensor;
    sensor_init(&temp_sensor, 0);
    sensor_init(&voltage_sensor, 1);
    
    // Initialize motors
    motor_t main_motor;
    motor_init(&main_motor, 0);
    
    LOG_INFO("Initialization complete");
    
    // Main loop
    for (int cycle = 0; cycle < 5; cycle++) {
        LOG_DEBUG("--- Cycle %d ---", cycle);
        
        // Read sensors
        sensor_read(&temp_sensor);
        sensor_read(&voltage_sensor);
        
        // Control motor based on sensor values
        int target_speed = (int)(temp_sensor.value * 10);  // Scale voltage to percentage
        target_speed = (target_speed > 100) ? 100 : target_speed;
        motor_set_speed(&main_motor, target_speed);
        
        // Simulate delay
        // vTaskDelay(1000);
    }
    
    LOG_INFO("=== System Shutdown ===");
    return 0;
}
@endcode

@par Expected Output (DEBUG build):
@code
[I] main.c:62 === System Startup ===
[D] main.c:63 Build: DEBUG (all messages enabled)
[D] main.c:66 Sensor 0 initialized
[D] main.c:66 Sensor 1 initialized
[I] main.c:72 Motor 0 initialized
[I] main.c:74 Initialization complete
[D] main.c:80 --- Cycle 0 ---
[D] main.c:83 Sensor 0 raw=614 → 2.990 V
[D] main.c:83 Sensor 1 raw=821 → 3.993 V
[I] main.c:88 Motor 0 speed: 29%
[D] main.c:80 --- Cycle 1 ---
[D] main.c:83 Sensor 0 raw=615 → 2.991 V
[D] main.c:83 Sensor 1 raw=822 → 3.994 V
[I] main.c:91 === System Shutdown ===
@endcode

@par Expected Output (INFO build, -DLOG_LEVEL=LOG_LEVEL_INFO):
@code
[I] main.c:62 === System Startup ===
[I] main.c:72 Motor 0 initialized
[I] main.c:74 Initialization complete
[I] main.c:88 Motor 0 speed: 29%
[I] main.c:91 === System Shutdown ===
@endcode

---

@subsection log_example6 Example 6: Flight Recorder Pattern (Circular Logging)

Log to circular buffer for post-crash analysis.

@code{.c}
#include "utils_log.h"
#include "ringbuffer.h"

// Circular log buffer (4 KB)
#define LOG_BUFFER_SIZE 4096
uint8_t log_ringbuffer_data[LOG_BUFFER_SIZE];
ringbuffer_t log_ringbuffer;

// Output function: write to circular buffer
void log_to_ringbuffer(const char *msg) {
    const uint8_t *data = (const uint8_t *)msg;
    while (*data) {
        ringbuffer_push(&log_ringbuffer, *data);
        data++;
    }
}

// Dump all logs after crash (from UART or file)
void dump_log_buffer(void) {
    printf("\n=== LOG DUMP (Last %u bytes) ===\n", ringbuffer_size(&log_ringbuffer));
    
    uint8_t byte;
    while (ringbuffer_pop(&log_ringbuffer, &byte)) {
        putchar(byte);
    }
    
    printf("\n=== END LOG DUMP ===\n");
}

// Fault handler (e.g., HardFault on Cortex-M)
void hard_fault_handler(void) {
    LOG_ERROR("HARD FAULT DETECTED");
    
    // Dump circular log for analysis
    dump_log_buffer();
    
    // Halt
    while (1) { }
}

int main(void) {
    // Initialize circular log buffer
    ringbuffer_init(&log_ringbuffer, log_ringbuffer_data, LOG_BUFFER_SIZE);
    
    // Redirect logging to circular buffer
    log_init(log_to_ringbuffer);
    
    LOG_INFO("System started");
    
    // Simulate operations and crash
    for (int i = 0; i < 100; i++) {
        LOG_DEBUG("Operation %d", i);
    }
    
    LOG_ERROR("Simulated fault condition");
    hard_fault_handler();  // Triggers dump
    
    return 0;
}
@endcode

@par Output (after fault):
@code
=== LOG DUMP (Last 476 bytes) ===
[I] main.c:30 System started
[D] main.c:36 Operation 0
[D] main.c:36 Operation 1
...
[D] main.c:36 Operation 99
[E] main.c:41 Simulated fault condition
=== END LOG DUMP ===
@endcode

---

@section log_configuration Configuration Reference

@subsection log_config_table Configuration Options

| Option | Values | Default | Purpose |
|--------|--------|---------|---------|
| **LOG_ENABLE** | 0, 1 | 1 | Enable/disable all logging at compile time |
| **LOG_LEVEL** | ERROR, WARN, INFO, DEBUG | INFO | Minimum log level; higher levels compile out |
| **LOG_BUFFER_SIZE** | 32–1024 | 128 | Internal buffer for formatted message |
| **LOG_ASSERT_ENABLE** | 0, 1 | 1 | Enable/disable debug assertions |

@subsection log_levels Log Levels

| Level | Macro | Priority | Typical Use |
|-------|-------|----------|------------|
| **ERROR** | LOG_ERROR() | 0 (highest) | Fatal errors, failures |
| **WARN** | LOG_WARN() | 1 | Warning conditions, recoverable issues |
| **INFO** | LOG_INFO() | 2 | General information, milestones |
| **DEBUG** | LOG_DEBUG() | 3 (lowest) | Detailed diagnostic info |

**Higher priority levels always appear** when filtering; lower levels are suppressed. For example:
- `LOG_LEVEL=INFO` → ERROR, WARN, INFO included; DEBUG excluded
- `LOG_LEVEL=ERROR` → Only ERROR included

---

@section log_patterns Common Usage Patterns

@subsection log_pattern_init Initialization Pattern

@code{.c}
void init_logging(void) {
    // Choose output sink
    #ifdef DEBUG_BUILD
        log_init(printf);  // Console output in debug
    #else
        uart_init(115200);
        log_init(uart_logger);  // UART in production
    #endif
    
    LOG_INFO("Logging initialized");
}
@endcode

@subsection log_pattern_module Multi-Module with Conditional Output

@code{.c}
// In each module, use descriptive messages:

// module_a.c
void module_a_init(void) {
    LOG_INFO("ModuleA initialized");  // Always visible in INFO+ builds
    LOG_DEBUG("ModuleA debug: ptr=%p", &module_a_state);  // Only DEBUG builds
}

// module_b.c
void module_b_process(int value) {
    if (value < 0) {
        LOG_WARN("ModuleB: invalid value %d", value);  // Development/testing
        return;
    }
    LOG_DEBUG("ModuleB: value=%d processed", value);
}
@endcode

@subsection log_pattern_error_recovery Error Handling

@code{.c}
bool read_config_file(const char *path) {
    int fd = open(path, O_RDONLY);
    if (fd < 0) {
        LOG_ERROR("Failed to open config: %s (errno=%d)", path, errno);
        return false;
    }
    
    LOG_DEBUG("Config file opened: %s", path);
    
    int bytes = read(fd, config_buffer, sizeof(config_buffer));
    if (bytes < 0) {
        LOG_ERROR("Failed to read config: %s", strerror(errno));
        close(fd);
        return false;
    }
    
    close(fd);
    LOG_INFO("Config loaded: %d bytes from %s", bytes, path);
    return true;
}
@endcode

@subsection log_pattern_performance Performance-Critical Code

@code{.c}
// In tight loops, use DEBUG level (compile out in production)
void dsp_filter(float *samples, uint16_t count) {
    for (uint16_t i = 0; i < count; i++) {
        float filtered = apply_iir(samples[i]);
        LOG_DEBUG("Sample[%u]=%f → %f", i, samples[i], filtered);  // Removed in INFO build
        samples[i] = filtered;
    }
}

// Keep INFO/ERROR for important state changes
void dsp_set_filter_coeff(float alpha) {
    LOG_INFO("Filter coefficient updated: alpha=%.4f", alpha);
}
@endcode

---

@section log_pitfalls Common Pitfalls & Edge Cases

@subsection log_pitfall_null_function Pitfall 1: Calling log_init(NULL) Unintentionally

**Problem:** Logging silently disabled if output function is NULL.

@code{.c}
// ❌ WRONG – accidentally passes NULL
log_output_fn_t output = conditionally_get_logger();  // Returns NULL?
log_init(output);
LOG_INFO("This won't print!");  // Silent failure

// ✓ CORRECT – validate and provide fallback
log_output_fn_t output = conditionally_get_logger();
if (output == NULL) {
    output = printf;  // Fallback
}
log_init(output);
@endcode

@subsection log_pitfall_buffer_overflow Pitfall 2: Message Truncation on Buffer Overflow

**Problem:** LOG_BUFFER_SIZE exceeded; message silently truncated.

@code{.c}
// ❌ WRONG – long format string may truncate
#define LOG_BUFFER_SIZE 128

LOG_ERROR("Device error code: %d, details: %s, stack: %p %p %p %p",
          error_code, long_string, sp[0], sp[1], sp[2], sp[3]);
// Output may be truncated if total > 128 bytes

// ✓ CORRECT – split into multiple logs or increase buffer
#define LOG_BUFFER_SIZE 256

LOG_ERROR("Device error code: %d, details: %s", error_code, long_string);
LOG_DEBUG("Stack pointers: %p %p %p %p", sp[0], sp[1], sp[2], sp[3]);
@endcode

@subsection log_pitfall_format_string Pitfall 3: Format String Mismatch

**Problem:** Format string type mismatch causes undefined behavior.

@code{.c}
// ❌ WRONG – mismatched format
uint32_t value = 0x12345678;
LOG_INFO("Value: %x", value);  // %x expects unsigned int, not uint32_t on some platforms

// ✓ CORRECT – use proper format specifiers
LOG_INFO("Value: 0x%08" PRIx32, value);  // Uses inttypes.h macros
// Or cast explicitly:
LOG_INFO("Value: 0x%08x", (unsigned int)value);
@endcode

@subsection log_pitfall_assert_disabled Pitfall 4: Relying on Assertions in Release Build

**Problem:** LOG_ASSERT removed in production; undefined behavior undetected.

@code{.c}
bool process_command(command_t *cmd) {
    LOG_ASSERT(cmd != NULL);  // Only checks in debug mode!
    
    // This code runs even if cmd is NULL in release build
    int id = cmd->id;  // Crash in production!
    return true;
}

// ✓ CORRECT – use runtime checks for critical validations
bool process_command(command_t *cmd) {
    if (cmd == NULL) {
        LOG_ERROR("Null command pointer");
        return false;
    }
    LOG_DEBUG("Processing command id=%d", cmd->id);
    return true;
}
@endcode

@subsection log_pitfall_output_blocking Pitfall 5: Blocking Output Function in ISR

**Problem:** UART or printf blocks in interrupt; causes watchdog timeout.

@code{.c}
// ❌ WRONG – printf blocks; ISR hangs
void uart_rx_isr(void) {
    uint8_t byte = UART_READ_DATA;
    LOG_DEBUG("ISR: Received byte: 0x%02X", byte);  // Blocks!
}

// ✓ CORRECT – use non-blocking queue
void uart_rx_isr(void) {
    uint8_t byte = UART_READ_DATA;
    queue_push(&isr_queue, byte);  // Fast, lock-free
    // Log from main task later:
}

void main_task(void) {
    uint8_t byte;
    while (queue_pop(&isr_queue, &byte)) {
        LOG_DEBUG("Received byte: 0x%02X", byte);  // No blocking
    }
}
@endcode

@subsection log_pitfall_compile_vs_runtime Pitfall 6: Mixing Compile-Time and Runtime Filtering

**Problem:** Expecting runtime filtering; forgot compile-time removes code.

@code{.c}
// ❌ WRONG ASSUMPTION
#define LOG_LEVEL LOG_LEVEL_INFO

log_init(printf);
LOG_DEBUG("Debug message");  // COMPLETELY REMOVED AT COMPILE TIME
                            // Changing log_init() output won't make it appear!

// ✓ CORRECT MENTAL MODEL
// Compile-time: Which levels are included in the binary?
#define LOG_LEVEL LOG_LEVEL_DEBUG  // Rebuild needed to change

// Runtime: Which output function handles the messages?
log_init(printf);  // Can change without rebuild
log_init(uart_logger);
log_init(NULL);  // Disable output (but code is still in binary)
@endcode

---

@section log_output_sinks Output Sink Examples

@subsection log_sink_uart UART / Serial Port

@code{.c}
void uart_log(const char *msg) {
    // Option 1: Blocking (simple, may stall ISR)
    uart_send_string(msg);
    
    // Option 2: Non-blocking with buffer (preferred)
    uart_queue_message(msg);
    
    // Option 3: DMA (for very high speed)
    uart_send_dma((uint8_t *)msg, strlen(msg));
}

log_init(uart_log);
@endcode

@subsection log_sink_rtt SEGGER RTT (Real-Time Terminal)

@code{.c}
#include "SEGGER_RTT.h"

void rtt_log(const char *msg) {
    SEGGER_RTT_WriteString(0, msg);  // Buffer 0, non-blocking
}

log_init(rtt_log);
@endcode

@subsection log_sink_circular Circular Buffer (Flight Recorder)

@code{.c}
void ringbuffer_log(const char *msg) {
    while (*msg) {
        ringbuffer_push(&log_rb, *msg++);  // Oldest logs automatically dropped
    }
}

log_init(ringbuffer_log);
dump_on_crash();  // Retrieve logs after fault
@endcode

@subsection log_sink_file Flash / SD Card

@code{.c}
void file_log(const char *msg) {
    // Append to file (OS provides buffering)
    FILE *fp = fopen("/log.txt", "a");
    if (fp) {
        fprintf(fp, "%s", msg);
        fclose(fp);
    }
}

log_init(file_log);  // Note: relatively slow; good for low-frequency logs
@endcode

---

@section log_build_examples Build System Integration

@subsection log_cmake CMake

@code{cmake}
# Debug build with all messages
add_compile_definitions(
    LOG_ENABLE=1
    LOG_LEVEL=LOG_LEVEL_DEBUG
    LOG_ASSERT_ENABLE=1
    LOG_BUFFER_SIZE=256
)

# Release build with minimal messages
add_compile_definitions(
    LOG_ENABLE=1
    LOG_LEVEL=LOG_LEVEL_WARN
    LOG_ASSERT_ENABLE=0
    LOG_BUFFER_SIZE=128
)

# Production build (no logging)
add_compile_definitions(
    LOG_ENABLE=0
    LOG_ASSERT_ENABLE=0
)
@endcode

@subsection log_makefile GNU Make

@code{makefile}
# Debug target
debug: CFLAGS += -DLOG_ENABLE=1 -DLOG_LEVEL=LOG_LEVEL_DEBUG -DLOG_ASSERT_ENABLE=1
debug: build

# Release target
release: CFLAGS += -DLOG_ENABLE=1 -DLOG_LEVEL=LOG_LEVEL_WARN -DLOG_ASSERT_ENABLE=0
release: build

# Production (no logging)
production: CFLAGS += -DLOG_ENABLE=0 -DLOG_ASSERT_ENABLE=0
production: build

build:
	$(CC) $(CFLAGS) -c utils_log.c -o utils_log.o
	$(CC) $(CFLAGS) -c main.c -o main.o
	$(CC) main.o utils_log.o -o app
@endcode

@subsection log_meson Meson

Create **meson_options.txt** to define logging options:

@code{meson}
option('log_enable', type: 'boolean', value: true,
       description: 'Enable logging globally')
option('log_level', type: 'combo',
       choices: ['error', 'warn', 'info', 'debug'],
       value: 'info',
       description: 'Minimum log level')
option('log_buffer_size', type: 'integer', value: 128,
       description: 'Log message buffer size')
option('log_assert_enable', type: 'boolean', value: true,
       description: 'Enable debug assertions')
option('log_sink', type: 'combo',
       choices: ['printf', 'uart', 'rtt', 'ringbuffer', 'none'],
       value: 'printf',
       description: 'Logging output sink')
@endcode

Configure in your **meson.build**:

@code{meson}
# Get options from user
log_enable = get_option('log_enable')
log_level = get_option('log_level')
log_buffer_size = get_option('log_buffer_size')
log_assert_enable = get_option('log_assert_enable')
log_sink = get_option('log_sink')

# Map log level string to definition
log_level_map = {
    'error': 'LOG_LEVEL_ERROR',
    'warn': 'LOG_LEVEL_WARN',
    'info': 'LOG_LEVEL_INFO',
    'debug': 'LOG_LEVEL_DEBUG'
}

log_level_def = log_level_map[log_level]

# Define project-wide compile definitions
add_project_arguments(
    '-DLOG_ENABLE=' + (log_enable ? '1' : '0'),
    '-DLOG_LEVEL=' + log_level_def,
    '-DLOG_BUFFER_SIZE=' + log_buffer_size.to_string(),
    '-DLOG_ASSERT_ENABLE=' + (log_assert_enable ? '1' : '0'),
    language: 'c'
)

# Build sources based on sink selection
sources = ['utils_log.c', 'main.c']

if log_sink == 'uart'
    sources += 'drivers/uart_driver.c'
    add_project_arguments('-DLOG_SINK_UART', language: 'c')
elif log_sink == 'rtt'
    sources += 'SEGGER_RTT.c'
    add_project_arguments('-DLOG_SINK_RTT', language: 'c')
elif log_sink == 'ringbuffer'
    sources += 'ringbuffer.c'
    add_project_arguments('-DLOG_SINK_RINGBUFFER', language: 'c')
elif log_sink == 'none'
    add_project_arguments('-DLOG_SINK_NONE', language: 'c')
endif

executable('app',
    sources: sources,
    dependencies: []
)
@endcode

**Build with different profiles:**

@code{.sh}
# Debug build (all messages, assertions enabled)
meson setup build-debug -Dlog_level=debug -Dlog_assert_enable=true -Dlog_sink=printf
meson compile -C build-debug

# Release build (info and up, assertions disabled)
meson setup build-release -Dlog_level=info -Dlog_assert_enable=false -Dlog_sink=uart
meson compile -C build-release

# Production build (no logging)
meson setup build-prod -Dlog_enable=false -Dlog_assert_enable=false -Dlog_sink=none
meson compile -C build-prod

# View current build options
meson configure build-debug
@endcode

**Quick-start scripts:**

For convenience, create shell scripts to build with predefined profiles:

@code{.sh}
#!/bin/bash
# build-debug.sh
meson setup build-debug \
    -Dlog_level=debug \
    -Dlog_assert_enable=true \
    -Dlog_sink=printf \
    -Dbuildtype=debug
meson compile -C build-debug
@endcode

@code{.sh}
#!/bin/bash
# build-release.sh
meson setup build-release \
    -Dlog_level=info \
    -Dlog_assert_enable=false \
    -Dlog_sink=uart \
    -Dbuildtype=release
meson compile -C build-release
@endcode

@code{.sh}
#!/bin/bash
# build-prod.sh
meson setup build-prod \
    -Dlog_enable=false \
    -Dlog_assert_enable=false \
    -Dlog_sink=none \
    -Dbuildtype=release \
    -Doptimization=3
meson compile -C build-prod
@endcode

**Usage:**

@code{.sh}
# Simply run the scripts
./build-debug.sh    # Rebuild debug version
./build-release.sh  # Rebuild release version
./build-prod.sh     # Rebuild production version

# Or use meson configure to change options without rebuilding
meson configure build-debug -Dlog_level=info  # Switch to info-level logging
meson compile -C build-debug
@endcode

@note **Advantages of Meson:**
- ✅ Cleaner syntax than CMake
- ✅ Options are explicit and type-safe
- ✅ Conditional source compilation (UART, RTT, ringbuffer)
- ✅ `meson configure` shows current settings
- ✅ Out-of-tree builds enforced (cleaner working directory)
- ✅ Fast cross-compilation support
- ✅ Modern dependency management

---

@section log_see_also See Also

- @ref log_init() – Register output sink
- @ref log_write() – Core logging function
- @ref LOG_ERROR() – Error-level macro
- @ref LOG_WARN() – Warning-level macro
- @ref LOG_INFO() – Info-level macro
- @ref LOG_DEBUG() – Debug-level macro
- @ref LOG_ASSERT() – Debug assertion macro
- log_level_t – Log level enumeration
- log_output_fn_t – Output function typedef

@note For **thread-safe logging** in RTOS applications, wrap log calls in mutex or use ISR-safe output (RTT, lock-free queues).

@note For **timing analysis**, disable logging during performance benchmarks (set LOG_ENABLE=0) to eliminate overhead.

*/

#ifdef __cplusplus
}
#endif

#endif /* UTILS_LOG_H */
