#pragma once

#include <stdint.h>
#include <stdbool.h>

#ifdef __cplusplus
extern "C" {
#endif

/**
 * @brief Timer tick type
 *
 * Step-by-step explanation:
 * 1. Represents a monotonic counter supplied by the application
 *    Example: system_ticks = 1000 ms
 * 2. Can wrap around (overflow) safely with unsigned arithmetic
 *    Example: uint32_t overflow from 0xFFFFFFFF -> 0x00000000
 * 3. Used by all timer functions as reference
 *
 * Edge cases / notes:
 * - Must always be monotonic
 * - Unit can be milliseconds, RTOS ticks, etc.
 * - Overflow is handled correctly
 *
 * Optional mnemonic / summary:
 * - "A monotone clock given by the app"
 */
typedef uint32_t tick_t;

/**
 * @brief Start or reset a timer
 *
 * Step-by-step explanation:
 * 1. Stores the current time as reference
 *    Example: timer_start(&t, 100) → t=100
 *
 * Edge cases / notes:
 * - Overwrites previous start value
 *
 * Examples:
 * \code{.c}
 * tick_t t;
 * timer_start(&t, 50); // t = 50
 * \endcode
 *
 * Optional mnemonic / summary:
 * - "Remember the start time"
 *
 * @param start Pointer to storage for start time
 * @param now   Current tick
 */
static inline void timer_start(tick_t *start, tick_t now) {
    *start = now;
}

/**
 * @brief Check if a period has elapsed since start
 *
 * Step-by-step explanation:
 * 1. Subtract start from now using unsigned arithmetic
 *    Example: now=120, start=100 → 120-100=20
 * 2. Compare result with period
 *    Example: period=15 → 20>=15 → true
 * 3. Overflow-safe via modulo arithmetic of unsigned integers
 *    Example: start=0xFFFFFFF0, now=0x00000010, period=32 → true
 *
 * Edge cases / notes:
 * - Returns false if period not reached
 * - Handles overflow automatically
 *
 * Examples:
 * \code{.c}
 * timer_elapsed(100, 120, 15)  // true
 * timer_elapsed(100, 110, 15)  // false
 * \endcode
 *
 * Optional mnemonic / summary:
 * - "Elapsed = now - start >= period"
 *
 * @param start Start time
 * @param now   Current tick
 * @param period Period in ticks
 * @return true if period has elapsed, false otherwise
 */
bool timer_elapsed(tick_t start, tick_t now, tick_t period);

/**
 * @brief Periodic timer helper (auto-reset)
 *
 * Step-by-step explanation:
 * 1. Check elapsed time since last execution
 * 2. If elapsed ≥ period:
 *    a) reset last to now
 *    b) return true
 * 3. Otherwise return false
 *
 * Edge cases / notes:
 * - Fires exactly once per period
 * - Overflow-safe
 *
 * Examples:
 * \code{.c}
 * tick_t last = 100;
 * timer_periodic(&last, 120, 15) // true, last=120
 * timer_periodic(&last, 125, 15) // false
 * \endcode
 *
 * Optional mnemonic / summary:
 * - "Once per period, reset automatically"
 *
 * @param last Pointer to last execution time
 * @param now Current tick
 * @param period Period in ticks
 * @return true if period elapsed, false otherwise
 */
bool timer_periodic(tick_t *last, tick_t now, tick_t period);

/**
 * @brief Timeout helper (alias for elapsed)
 *
 * Step-by-step explanation:
 * 1. Checks if timeout has expired since start
 *
 * Edge cases / notes:
 * - Semantic helper for readability
 *
 * Examples:
 * \code{.c}
 * timer_expired(50, 70, 15) // true
 * \endcode
 *
 * Optional mnemonic / summary:
 * - "Timeout = elapsed"
 *
 * @param start Start time
 * @param now Current tick
 * @param timeout Timeout in ticks
 * @return true if timeout expired
 */
static inline bool timer_expired(tick_t start, tick_t now, tick_t timeout) {
    return timer_elapsed(start, now, timeout);
}

#ifdef __cplusplus
}
#endif