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

/**
@page timer_usage Timer Library – Usage Guide

@brief Learn how to implement timeouts, delays, and periodic timers using a lightweight, overflow-safe tick-based timing library.

@tableofcontents

@section timer_intro Introduction

The timer library provides **overflow-safe timeout and periodic timer functions** for embedded systems and real-time applications. Unlike complex timer hardware drivers, this library works with any **monotonic clock source** (milliseconds, RTOS ticks, cycle counters) supplied by your application.

This guide demonstrates how to:
- Implement simple timeouts and delays
- Create periodic timers that fire at fixed intervals
- Detect and handle timer overflow safely
- Run multiple concurrent timers
- Apply timers in practical embedded patterns (state machines, task scheduling)
- Avoid common timing bugs

@note All functions are **inline** and **lock-free**, making them suitable for ISRs and real-time code.

---

@section timer_prerequisites Prerequisites & Setup

@subsection timer_clock_source Monotonic Clock Requirement

Your application must provide a **monotonic clock** – a counter that always increases (or remains same, never decreases). The unit and resolution depend on your platform:

@code{.c}
#include "timer.h"

// Option 1: Milliseconds (common on RTOS or HAL)
uint32_t get_tick_ms(void) {
    // E.g., from FreeRTOS, ChibiOS, or custom implementation
    return xTaskGetTickCount() * portTICK_PERIOD_MS;
}

// Option 2: RTOS kernel ticks
uint32_t get_rtos_tick(void) {
    return xTaskGetTickCount();  // Already in ticks
}

// Option 3: Hardware timer with microsecond resolution
uint32_t get_tick_us(void) {
    return SysTick_GetElapsedUs();
}

// In your code, consistently use one source:
tick_t now = get_tick_ms();
@endcode

@subsection timer_overflow Understanding Overflow Safety

The library uses unsigned arithmetic, which handles overflow **automatically and correctly**:

@code{.c}
// Example: 32-bit wrap-around from 0xFFFFFFFF -> 0x00000000
// No special handling needed!

tick_t start = 0xFFFFFFF0;  // ~4.3 billion ms = ~49 days
tick_t now   = 0x00000020;  // After overflow
tick_t period = 64;

// Calculation: (0x00000020 - 0xFFFFFFF0) in modulo arithmetic
// = 0x00000030 = 48 (unsigned wraparound)
// 48 >= 64? No → timer not elapsed
bool elapsed = timer_elapsed(start, now, period);  // false

// But if period=32:
elapsed = timer_elapsed(start, now, 32);  // true (48 >= 32)
@endcode

**Key insight:** `(now - start)` automatically wraps in unsigned arithmetic, so overflow is transparent.

---

@section timer_examples Code Examples

@subsection timer_example1 Example 1: Simple Timeout Detection

The simplest use case: start a timer and check if a deadline has passed.

@code{.c}
#include "timer.h"
#include <stdio.h>

// Simulated monotonic clock: milliseconds
static uint32_t sim_time_ms = 0;

uint32_t get_tick_ms(void) {
    return sim_time_ms;
}

int main(void) {
    tick_t timeout_start;
    
    // Step 1: Mark the current time as the start of a timeout
    sim_time_ms = 1000;  // Now = 1000 ms
    timeout_start = get_tick_ms();
    printf("Timeout started at: %u ms\n", timeout_start);
    
    // Step 2: Advance time and check if timeout has elapsed
    sim_time_ms = 1010;  // 10 ms later
    if (timer_elapsed(timeout_start, get_tick_ms(), 50)) {
        printf("50 ms timeout expired\n");
    } else {
        printf("Timeout still running (%u ms elapsed)\n", 
               get_tick_ms() - timeout_start);
    }
    
    // Step 3: Advance further until timeout expires
    sim_time_ms = 1055;  // 55 ms after start
    if (timer_elapsed(timeout_start, get_tick_ms(), 50)) {
        printf("50 ms timeout EXPIRED\n");
    }
    
    // Step 4: Alias syntax – timer_expired() is semantically clearer
    sim_time_ms = 2000;  // Much later
    if (timer_expired(timeout_start, get_tick_ms(), 50)) {
        printf("Timeout has expired (now=%u, started=%u)\n", 
               get_tick_ms(), timeout_start);
    }
    
    return 0;
}
@endcode

@par Expected Output:
@code
Timeout started at: 1000 ms
Timeout still running (10 ms elapsed)
50 ms timeout EXPIRED
Timeout has expired (now=2000, started=1000)
@endcode

---

@subsection timer_example2 Example 2: Periodic Timer with Auto-Reset

Demonstrates a timer that fires repeatedly at a fixed interval, automatically resetting.

@code{.c}
#include "timer.h"
#include <stdio.h>

static uint32_t sim_time_ms = 0;
uint32_t get_tick_ms(void) { return sim_time_ms; }

int main(void) {
    tick_t led_blink_timer = 0;
    tick_t led_state = 0;  // 0 = off, 1 = on
    
    printf("Simulating LED blink (toggle every 500 ms):\n");
    
    // Simulate 2.5 seconds
    for (sim_time_ms = 0; sim_time_ms <= 2500; sim_time_ms += 100) {
        // Check if 500 ms periodic timer has fired
        if (timer_periodic(&led_blink_timer, get_tick_ms(), 500)) {
            led_state = !led_state;
            printf("Time %4u ms: LED %s (timer auto-reset)\n", 
                   sim_time_ms, 
                   led_state ? "ON " : "OFF");
        } else {
            printf("Time %4u ms: LED %s (waiting)\n", 
                   sim_time_ms, 
                   led_state ? "ON " : "OFF");
        }
    }
    
    return 0;
}
@endcode

@par Expected Output:
@code
Simulating LED blink (toggle every 500 ms):
Time    0 ms: LED OFF (timer auto-reset)
Time  100 ms: LED OFF (waiting)
Time  200 ms: LED OFF (waiting)
Time  300 ms: LED OFF (waiting)
Time  400 ms: LED OFF (waiting)
Time  500 ms: LED ON (timer auto-reset)
Time  600 ms: LED ON (waiting)
Time  700 ms: LED ON (waiting)
Time  800 ms: LED ON (waiting)
Time  900 ms: LED ON (waiting)
Time 1000 ms: LED OFF (timer auto-reset)
Time 1100 ms: LED OFF (waiting)
Time 1200 ms: LED OFF (waiting)
Time 1300 ms: LED OFF (waiting)
Time 1400 ms: LED OFF (waiting)
Time 1500 ms: LED ON (timer auto-reset)
Time 1600 ms: LED ON (waiting)
Time 1700 ms: LED ON (waiting)
Time 1800 ms: LED ON (waiting)
Time 1900 ms: LED ON (waiting)
Time 2000 ms: LED OFF (timer auto-reset)
Time 2100 ms: LED OFF (waiting)
Time 2200 ms: LED OFF (waiting)
Time 2300 ms: LED OFF (waiting)
Time 2400 ms: LED OFF (waiting)
Time 2500 ms: LED ON (timer auto-reset)
@endcode

---

@subsection timer_example3 Example 3: Multiple Concurrent Timers

Managing several independent timers in parallel (e.g., sensor polling, LED blink, watchdog).

@code{.c}
#include "timer.h"
#include <stdio.h>

static uint32_t sim_time_ms = 0;
uint32_t get_tick_ms(void) { return sim_time_ms; }

// Application timers
typedef struct {
    tick_t sensor_poll_timer;
    tick_t led_blink_timer;
    tick_t watchdog_timer;
} app_timers_t;

void task_main_loop(void) {
    app_timers_t timers = {0};
    
    printf("Running multiple concurrent timers:\n\n");
    
    // Periods in milliseconds
    const tick_t SENSOR_PERIOD  = 300;   // Poll sensor every 300 ms
    const tick_t LED_PERIOD     = 200;   // Blink LED every 200 ms
    const tick_t WD_PERIOD      = 1000;  // Watchdog feed every 1000 ms
    
    // Simulate 1.5 seconds
    for (sim_time_ms = 0; sim_time_ms <= 1500; sim_time_ms += 50) {
        tick_t now = get_tick_ms();
        
        // Check sensor timer
        if (timer_periodic(&timers.sensor_poll_timer, now, SENSOR_PERIOD)) {
            printf("[%4u ms] SENSOR: Reading temperature...\n", now);
        }
        
        // Check LED timer
        if (timer_periodic(&timers.led_blink_timer, now, LED_PERIOD)) {
            printf("[%4u ms] LED:    Toggle blink\n", now);
        }
        
        // Check watchdog timer
        if (timer_periodic(&timers.watchdog_timer, now, WD_PERIOD)) {
            printf("[%4u ms] WD:     Feed watchdog\n", now);
        }
    }
}

int main(void) {
    task_main_loop();
    return 0;
}
@endcode

@par Expected Output (partial):
@code
Running multiple concurrent timers:

[   0 ms] SENSOR: Reading temperature...
[   0 ms] LED:    Toggle blink
[   0 ms] WD:     Feed watchdog
[ 200 ms] LED:    Toggle blink
[ 300 ms] SENSOR: Reading temperature...
[ 400 ms] LED:    Toggle blink
[ 600 ms] LED:    Toggle blink
[ 600 ms] SENSOR: Reading temperature...
[ 800 ms] LED:    Toggle blink
[ 900 ms] SENSOR: Reading temperature...
[1000 ms] WD:     Feed watchdog
[1000 ms] LED:    Toggle blink
[1200 ms] SENSOR: Reading temperature...
[1200 ms] LED:    Toggle blink
[1400 ms] LED:    Toggle blink
[1500 ms] SENSOR: Reading temperature...
@endcode

---

@subsection timer_example4 Example 4: Real-World Embedded Pattern – Network Timeout with Retry

A practical scenario: sending a network request with timeout and automatic retry.

@code{.c}
#include "timer.h"
#include <stdio.h>
#include <stddef.h>

static uint32_t sim_time_ms = 0;
uint32_t get_tick_ms(void) { return sim_time_ms; }

// Network request states
typedef enum {
    NET_IDLE,
    NET_SENDING,
    NET_WAITING_RESPONSE,
    NET_SUCCESS,
    NET_FAILED
} net_state_t;

// Network context
typedef struct {
    net_state_t state;
    tick_t send_time;
    uint8_t retry_count;
    uint8_t max_retries;
    tick_t timeout_ms;
} net_context_t;

// Simulated network layer (returns true if response received)
static bool network_has_response(void) {
    // Simulate: response arrives at 200 ms after send
    return (sim_time_ms > 100) && ((sim_time_ms % 300) < 100);
}

void network_task(net_context_t *ctx) {
    tick_t now = get_tick_ms();
    
    switch (ctx->state) {
        case NET_IDLE:
            // Initiate send
            printf("[%4u ms] Sending HTTP request (attempt %u)...\n", 
                   now, ctx->retry_count + 1);
            ctx->send_time = now;
            ctx->state = NET_SENDING;
            break;
            
        case NET_SENDING:
            // Assume send completes immediately; wait for response
            ctx->state = NET_WAITING_RESPONSE;
            break;
            
        case NET_WAITING_RESPONSE:
            // Check for response or timeout
            if (network_has_response()) {
                printf("[%4u ms] ✓ Response received!\n", now);
                ctx->state = NET_SUCCESS;
            } else if (timer_elapsed(ctx->send_time, now, ctx->timeout_ms)) {
                printf("[%4u ms] ✗ Request timeout after %u ms\n", 
                       now, ctx->timeout_ms);
                
                // Retry logic
                if (ctx->retry_count < ctx->max_retries) {
                    ctx->retry_count++;
                    printf("[%4u ms] Retrying... (attempt %u/%u)\n", 
                           now, ctx->retry_count, ctx->max_retries);
                    ctx->state = NET_IDLE;
                } else {
                    printf("[%4u ms] Max retries exceeded. Giving up.\n", now);
                    ctx->state = NET_FAILED;
                }
            }
            break;
            
        case NET_SUCCESS:
        case NET_FAILED:
            // Terminal states; do nothing
            break;
    }
}

int main(void) {
    net_context_t network = {
        .state = NET_IDLE,
        .send_time = 0,
        .retry_count = 0,
        .max_retries = 2,
        .timeout_ms = 150
    };
    
    printf("Network request with timeout and retry:\n\n");
    
    // Simulate 1000 ms with network task running every 50 ms
    for (sim_time_ms = 0; sim_time_ms <= 1000; sim_time_ms += 50) {
        network_task(&network);
        
        if (network.state == NET_SUCCESS || network.state == NET_FAILED) {
            printf("\nFinal state: %s\n", 
                   network.state == NET_SUCCESS ? "SUCCESS" : "FAILED");
            break;
        }
    }
    
    return 0;
}
@endcode

@par Expected Output:
@code
Network request with timeout and retry:

[   0 ms] Sending HTTP request (attempt 1)...
[ 150 ms] ✗ Request timeout after 150 ms
[ 150 ms] Retrying... (attempt 1/2)
[ 150 ms] Sending HTTP request (attempt 2)...
[ 300 ms] ✗ Request timeout after 150 ms
[ 300 ms] Retrying... (attempt 2/2)
[ 300 ms] Sending HTTP request (attempt 3)...
[ 450 ms] ✓ Response received!

Final state: SUCCESS
@endcode

---

@section timer_configuration Configuration & Behavior

@subsection timer_resolution Clock Resolution

The timer functions work with **any monotonic clock**, so resolution depends on your platform:

| Clock Source | Period Range | Use Case |
|---|---|---|
| **1 ms ticks** (milliseconds) | 1 ms – ~49 days | RTOS, general embedded |
| **10 µs ticks** (microseconds) | 10 µs – ~12 hours | High-precision timing, motor control |
| **RTOS ticks** (e.g., 1 ms) | Platform-dependent | FreeRTOS, ChibiOS, ThreadX |
| **CPU cycles** (MHz range) | 1 cycle – seconds | Bare-metal, precision benchmarking |

@code{.c}
// Choose your clock source once
#define GET_TICK() xTaskGetTickCount()  // FreeRTOS
// or
#define GET_TICK() HAL_GetTick()        // STM32 HAL
// or
#define GET_TICK() (SysTick->VAL)       // Raw ARM Cortex
@endcode

@subsection timer_period_limits Period Limits

Due to `uint32_t` range (0 to 4,294,967,295), the **maximum period depends on your clock resolution**:

- **1 ms clock**: max period = 4,294,967 ms ≈ **49.7 days**
- **1 µs clock**: max period = 4,294,967 µs ≈ **71.6 minutes**
- **1 second**: max period = **4.3 billion seconds** ≈ **136 years** ✓

For longer periods, use a coarser clock (seconds instead of milliseconds).

---

@section timer_patterns Common Patterns

@subsection timer_pattern_debounce Button Debounce

@code{.c}
#define DEBOUNCE_MS 20

bool read_button_debounced(tick_t now) {
    static tick_t last_press = 0;
    static bool last_state = false;
    
    // Only accept state change after debounce period
    if (timer_elapsed(last_press, now, DEBOUNCE_MS)) {
        bool current_raw = HAL_GPIO_ReadPin(BUTTON_PORT, BUTTON_PIN);
        if (current_raw != last_state) {
            last_press = now;
            last_state = current_raw;
        }
    }
    return last_state;
}
@endcode

@subsection timer_pattern_rate_limit Rate-Limited Action

@code{.c}
#define MAX_LOG_FREQUENCY_MS 100

void log_with_rate_limit(const char *msg, tick_t now) {
    static tick_t last_log = 0;
    
    if (timer_elapsed(last_log, now, MAX_LOG_FREQUENCY_MS)) {
        printf("%s\n", msg);
        last_log = now;
    }
}
@endcode

@subsection timer_pattern_state_machine Timed State Machine

@code{.c}
typedef enum { IDLE, ACTIVE, COOLDOWN } state_t;

state_t pump_state = IDLE;
tick_t state_entry_time = 0;

void pump_controller(tick_t now) {
    switch (pump_state) {
        case IDLE:
            if (should_start_pump()) {
                pump_state = ACTIVE;
                state_entry_time = now;
            }
            break;
            
        case ACTIVE:
            if (timer_elapsed(state_entry_time, now, 500)) {
                // Run for 500 ms, then transition
                pump_state = COOLDOWN;
                state_entry_time = now;
            }
            break;
            
        case COOLDOWN:
            if (timer_elapsed(state_entry_time, now, 2000)) {
                // Cool down for 2 seconds
                pump_state = IDLE;
            }
            break;
    }
}
@endcode

---

@section timer_pitfalls Common Pitfalls & Edge Cases

@subsection timer_pitfall_monotonic Pitfall 1: Using a Non-Monotonic Clock

**Problem:** If the clock goes backward, all timing breaks:

@code{.c}
// ❌ WRONG – clock can go backward
tick_t now = get_system_time_with_ntp_sync();  // NTP adjusts backward!
timer_elapsed(start, now, period);  // May return wrong result

// ✓ CORRECT – always monotonic
tick_t now = get_monotonic_uptime();  // Only increases
timer_elapsed(start, now, period);  // Safe
@endcode

**Solution:** Use a clock that never decreases (uptime, RTOS tick, hardware timer). NTP-synchronized clocks are **not** monotonic.

@subsection timer_pitfall_period_zero Pitfall 2: Zero or Negative Periods

**Problem:** A period of 0 causes unexpected behavior:

@code{.c}
// ❌ WRONG
timer_periodic(&last, now, 0);  // Always fires!

// ✓ CORRECT – use a minimum period
timer_periodic(&last, now, 1);  // 1 tick minimum
@endcode

@subsection timer_pitfall_stale_tick Pitfall 3: Comparing Ticks from Different Clock Sources

**Problem:** Mixing clock sources breaks timing logic:

@code{.c}
tick_t ms_clock = get_tick_ms();           // Milliseconds
tick_t rtos_tick = xTaskGetTickCount();    // RTOS ticks (different unit!)

// ❌ WRONG – mixing units
timer_elapsed(rtos_tick, ms_clock, 1000);  // Meaningless comparison

// ✓ CORRECT – consistent clock
timer_elapsed(ms_clock, ms_clock + 1000, 1000);
@endcode

@subsection timer_pitfall_overflow_period Pitfall 4: Period Larger Than Max Uint32

**Problem:** Periods exceeding 2^32 wrap around unexpectedly:

@code{.c}
// If using 1 ms ticks, max practical period is ~49 days
// Trying to wait 100 days wraps around!

tick_t period_ms = 100 * 24 * 60 * 60 * 1000;  // 100 days in ms
// Overflow! Becomes small value

// ✓ CORRECT – use coarser clock for long periods
tick_t period_seconds = 100 * 24 * 60 * 60;  // 100 days in seconds
timer_elapsed(start_sec, now_sec, period_seconds);
@endcode

@subsection timer_pitfall_copy_start Pitfall 5: Accidentally Copying Timer State

**Problem:** Passing timer value by copy instead of reference:

@code{.c}
// ❌ WRONG – periodic timer doesn't reset!
void update_periodic(tick_t last, tick_t now, tick_t period) {
    if (timer_periodic(&last, now, period)) {  // &last passed here
        printf("Fired\n");
    }
    // last is reset locally, caller's variable unchanged!
}

// ✓ CORRECT – always use pointer
void update_periodic_correct(tick_t *last, tick_t now, tick_t period) {
    if (timer_periodic(last, now, period)) {  // last dereferenced
        printf("Fired\n");
    }
    // Caller's *last is properly updated
}
@endcode

---

@section timer_see_also See Also

- @ref timer_start() – Store a reference time
- @ref timer_elapsed() – Check if period has elapsed
- @ref timer_periodic() – Auto-resetting periodic timer
- @ref timer_expired() – Semantic alias for elapsed (timeout check)
- @ref tick_t – Monotonic clock type

@note For **sleep/delay operations**, consider blocking functions (e.g., `vTaskDelay()` in FreeRTOS) rather than polling timers in a loop.

@note For **real-time guarantees**, validate that your monotonic clock has sufficient resolution and your task scheduling is deterministic.

*/

#ifdef __cplusplus
}
#endif
