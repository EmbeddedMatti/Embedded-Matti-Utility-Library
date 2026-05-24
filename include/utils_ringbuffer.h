#pragma once

#include <stdint.h>
#include <stdbool.h>

#ifdef __cplusplus
extern "C" {
#endif

/**
 * @brief Ringbuffer descriptor structure
 *
 * Step-by-step explanation:
 * 1. Holds pointers and indices required to manage a circular buffer
 *    Example: head=3, tail=1 means two elements stored
 * 2. Uses either modulo or bitmask wrapping depending on buffer size
 *    Example: size=8 → mask=0b111
 * 3. Tracks full/empty state without wasting one slot
 *
 * Edge cases / notes:
 * - Buffer memory must be provided by the user
 * - No dynamic allocation is performed
 * - Not thread-safe; external locking required if used from ISR/task
 *
 * Optional mnemonic / summary:
 * - "Circular FIFO with overwrite-on-full"
 */
typedef struct {
    uint8_t  *buffer;     /**< Pointer to user-provided data buffer */
    uint16_t head;        /**< Write index */
    uint16_t tail;        /**< Read index */
    uint16_t max_size;    /**< Total buffer capacity */
    uint16_t mask;        /**< size-1 if power-of-two, else 0 */
    bool     full;        /**< Full-state flag */
} ringbuffer_t;


/**
 * @brief Initialize a ringbuffer instance
 *
 * Step-by-step explanation:
 * 1. Store buffer pointer and size
 *    Example: buffer[8], size=8
 * 2. Reset head and tail indices to zero
 *    Example: head=0, tail=0
 * 3. Detect if size is power-of-two and compute mask
 *    Example: size=8 → mask=7 (0b111)
 *
 * Edge cases / notes:
 * - size must be > 0
 * - Buffer memory must remain valid for lifetime of ringbuffer
 * - If size is power-of-two, faster bitmask wrapping is used automatically
 *
 * Examples:
 * \code{.c}
 * uint8_t data[8];
 * ringbuffer_t rb;
 * ringbuffer_init(&rb, data, 8);   // Initializes empty ringbuffer
 * \endcode
 *
 * Optional mnemonic / summary:
 * - "Reset indices, detect fast-path"
 *
 * @param rb Pointer to ringbuffer control structure
 * @param buffer Pointer to user-allocated data array
 * @param size Number of elements the buffer can hold
 * @return void
 */
void ringbuffer_init(ringbuffer_t *rb, uint8_t *buffer, uint16_t size);


/**
 * @brief Push one byte into the ringbuffer
 *
 * Step-by-step explanation:
 * 1. Write data at current head index
 *    Example: buffer[3] = 0x42
 * 2. Advance head index with wrap-around
 *    Example: (3+1)&7 → 4
 * 3. If buffer was full, tail is advanced (overwrite oldest)
 *
 * Edge cases / notes:
 * - Always succeeds; oldest data is overwritten if buffer is full
 * - No bounds checking on rb pointer
 *
 * Examples:
 * \code{.c}
 * ringbuffer_push(&rb, 0x10);   // Stores 0x10
 * ringbuffer_push(&rb, 0x20);   // Stores 0x20
 * \endcode
 *
 * Optional mnemonic / summary:
 * - "Write → advance → overwrite if needed"
 *
 * @param rb Pointer to ringbuffer control structure
 * @param data Byte to store in the buffer
 * @return true Always returns true
 */
bool ringbuffer_push(ringbuffer_t *rb, uint8_t data);


/**
 * @brief Pop one byte from the ringbuffer
 *
 * Step-by-step explanation:
 * 1. Check if buffer is empty
 *    Example: head==tail and not full
 * 2. Read data at current tail index
 *    Example: value = buffer[1]
 * 3. Advance tail index and clear full flag
 *
 * Edge cases / notes:
 * - Returns false if buffer is empty
 * - Data pointer must be valid
 *
 * Examples:
 * \code{.c}
 * uint8_t v;
 * ringbuffer_pop(&rb, &v);   // Returns true, v contains oldest byte
 * \endcode
 *
 * Optional mnemonic / summary:
 * - "Read → advance tail"
 *
 * @param rb Pointer to ringbuffer control structure
 * @param data Pointer to variable where popped byte is stored
 * @return true if data was read, false if buffer was empty
 */
bool ringbuffer_pop(ringbuffer_t *rb, uint8_t *data);


/**
 * @brief Peek at the oldest byte without removing it
 *
 * Step-by-step explanation:
 * 1. Check if buffer is empty
 *    Example: no data → return false
 * 2. Read data at tail index without modifying indices
 *
 * Edge cases / notes:
 * - Does not modify buffer state
 * - Returns false if buffer is empty
 *
 * Examples:
 * \code{.c}
 * uint8_t v;
 * ringbuffer_peek(&rb, &v);  // Returns true, buffer unchanged
 * \endcode
 *
 * Optional mnemonic / summary:
 * - "Look but don’t touch"
 *
 * @param rb Pointer to ringbuffer control structure
 * @param data Pointer to variable receiving peeked byte
 * @return true if data is available, false if buffer is empty
 */
bool ringbuffer_peek(const ringbuffer_t *rb, uint8_t *data);


/**
 * @brief Check if the ringbuffer is empty
 *
 * Step-by-step explanation:
 * 1. Compare head and tail indices
 * 2. Ensure full flag is not set
 *
 * Edge cases / notes:
 * - Reliable even after wrap-around
 *
 * Examples:
 * \code{.c}
 * ringbuffer_is_empty(&rb);   // Returns true if no data stored
 * \endcode
 *
 * Optional mnemonic / summary:
 * - "No data pending?"
 *
 * @param rb Pointer to ringbuffer control structure
 * @return true if buffer is empty, false otherwise
 */
bool ringbuffer_is_empty(const ringbuffer_t *rb);


/**
 * @brief Check if the ringbuffer is full
 *
 * Step-by-step explanation:
 * 1. Evaluate internal full flag
 * 2. No index comparison required
 *
 * Edge cases / notes:
 * - Full state means next push overwrites oldest data
 *
 * Examples:
 * \code{.c}
 * ringbuffer_is_full(&rb);   // Returns true if buffer is full
 * \endcode
 *
 * Optional mnemonic / summary:
 * - "All slots occupied?"
 *
 * @param rb Pointer to ringbuffer control structure
 * @return true if buffer is full, false otherwise
 */
bool ringbuffer_is_full(const ringbuffer_t *rb);


/**
 * @brief Get number of stored elements in the ringbuffer
 *
 * Step-by-step explanation:
 * 1. If full flag is set, return max_size
 * 2. If head >= tail, return head - tail
 *    Example: head=5, tail=2 → size=3
 * 3. Otherwise, wrap-around case
 *    Example: size=8, head=1, tail=6 → size=3
 *
 * Edge cases / notes:
 * - Always returns value in range [0, max_size]
 *
 * Examples:
 * \code{.c}
 * ringbuffer_size(&rb);   // Returns number of stored bytes
 * \endcode
 *
 * Optional mnemonic / summary:
 * - "Distance between head and tail"
 *
 * @param rb Pointer to ringbuffer control structure
 * @return Number of elements currently stored
 */
uint16_t ringbuffer_size(const ringbuffer_t *rb);

/**
@page ringbuffer_usage Ringbuffer Library – Usage Guide

@brief Learn how to use the ringbuffer library: a lightweight, non-blocking circular FIFO buffer for embedded systems.

@tableofcontents

@section rb_intro Introduction

The ringbuffer library provides a **circular FIFO (First-In-First-Out) buffer** implementation designed for embedded systems and real-time applications. Unlike traditional linear buffers, a ringbuffer reuses memory efficiently by wrapping around when the write pointer reaches the end.

This guide demonstrates how to:
- Initialize a ringbuffer with user-allocated memory
- Push and pop data efficiently
- Handle buffer full/empty conditions
- Implement practical patterns in interrupt handlers and task loops
- Avoid common pitfalls with circular index arithmetic

@note The ringbuffer is **not thread-safe**. If used from multiple execution contexts (ISR + task, multiple tasks), external synchronization is required.

---

@section rb_prerequisites Prerequisites & Setup

@subsection rb_memory_allocation Buffer Memory

You must provide a pre-allocated byte array. The ringbuffer does not perform dynamic allocation:

@code{.c}
#include <stdint.h>
#include "ringbuffer.h"

// Allocate buffer on stack (common for small buffers)
uint8_t my_buffer[64];

// Or statically allocate
static uint8_t rx_buffer[256];  // UART receive buffer

// Or within a struct
typedef struct {
    uint8_t buffer[128];
    ringbuffer_t rb;
} uart_driver_t;
@endcode

@subsection rb_buffer_sizing Power-of-Two Optimization

For best performance, use **power-of-two sizes** (8, 16, 32, 64, 128, 256, etc.). The library automatically detects these and uses fast bitmask arithmetic instead of modulo:

- Size 8 → mask = 0b111 (bitmask wrapping: ~1 CPU cycle)
- Size 10 → mask = 0 (modulo wrapping: ~10 CPU cycles)

---

@section rb_examples Code Examples

@subsection rb_example1 Example 1: Basic Initialization & Single Push/Pop

The simplest use case: initialize, add data, and retrieve it.

@code{.c}
#include "ringbuffer.h"
#include <stdio.h>

int main(void) {
    // Step 1: Allocate buffer and ringbuffer structure
    uint8_t buffer[8];
    ringbuffer_t rb;
    
    // Step 2: Initialize the ringbuffer
    ringbuffer_init(&rb, buffer, 8);
    
    // Step 3: Verify it's empty
    printf("Is empty: %s\n", ringbuffer_is_empty(&rb) ? "true" : "false");
    printf("Size: %u\n", ringbuffer_size(&rb));
    
    // Step 4: Push a single byte
    ringbuffer_push(&rb, 0x42);
    
    // Step 5: Check state after push
    printf("After push - Size: %u, Is full: %s\n", 
           ringbuffer_size(&rb), 
           ringbuffer_is_full(&rb) ? "true" : "false");
    
    // Step 6: Pop the byte back
    uint8_t value;
    if (ringbuffer_pop(&rb, &value)) {
        printf("Popped value: 0x%02X\n", value);
    }
    
    // Step 7: Buffer is empty again
    printf("Is empty: %s\n", ringbuffer_is_empty(&rb) ? "true" : "false");
    
    return 0;
}
@endcode

@par Expected Output:
@code
Is empty: true
Size: 0
After push - Size: 1, Is full: false
Popped value: 0x42
Is empty: true
@endcode

---

@subsection rb_example2 Example 2: Filling, Overflow, and Full-State Detection

Demonstrates how the ringbuffer behaves when completely filled and data overwrites.

@code{.c}
#include "ringbuffer.h"
#include <stdio.h>

int main(void) {
    uint8_t buffer[4];  // Small buffer for demonstration
    ringbuffer_t rb;
    ringbuffer_init(&rb, buffer, 4);
    
    // Step 1: Fill the buffer completely
    printf("Filling buffer with 4 bytes...\n");
    for (uint8_t i = 0; i < 4; i++) {
        ringbuffer_push(&rb, 0x10 + i);  // Push 0x10, 0x11, 0x12, 0x13
        printf("  Push 0x%02X → Size: %u, Full: %s\n", 
               0x10 + i, 
               ringbuffer_size(&rb),
               ringbuffer_is_full(&rb) ? "yes" : "no");
    }
    
    // Step 2: Push additional bytes (overwrites oldest)
    printf("\nOverwriting with new data...\n");
    ringbuffer_push(&rb, 0x20);  // Oldest byte (0x10) is discarded
    printf("  Push 0x20 → Size: %u, Full: %s\n", 
           ringbuffer_size(&rb),
           ringbuffer_is_full(&rb) ? "yes" : "no");
    
    // Step 3: Read all remaining bytes
    printf("\nDraining buffer:\n");
    uint8_t value;
    while (ringbuffer_pop(&rb, &value)) {
        printf("  Popped: 0x%02X\n", value);
    }
    
    printf("Final state - Empty: %s\n", 
           ringbuffer_is_empty(&rb) ? "yes" : "no");
    
    return 0;
}
@endcode

@par Expected Output:
@code
Filling buffer with 4 bytes...
  Push 0x10 → Size: 1, Full: no
  Push 0x11 → Size: 2, Full: no
  Push 0x12 → Size: 3, Full: no
  Push 0x13 → Size: 4, Full: yes

Overwriting with new data...
  Push 0x20 → Size: 4, Full: yes

Draining buffer:
  Popped: 0x11
  Popped: 0x12
  Popped: 0x13
  Popped: 0x20
Final state - Empty: yes
@endcode

@note The oldest byte (0x10) was automatically discarded when 0x20 was pushed to a full buffer. This is the "overwrite-on-full" behavior.

---

@subsection rb_example3 Example 3: Peek, Size, and Producer/Consumer Pattern

Shows how to inspect data without removing it, and implement a simple producer-consumer loop.

@code{.c}
#include "ringbuffer.h"
#include <stdio.h>

// Simulated ISR (producer): adds data
void uart_isr_handler(ringbuffer_t *rb, uint8_t incoming_byte) {
    ringbuffer_push(rb, incoming_byte);
    // In real ISR: disable interrupts if concurrent access from task
}

// Task/main loop (consumer): processes data
void process_received_data(ringbuffer_t *rb) {
    uint8_t byte;
    
    // Peek at next byte without removing
    if (ringbuffer_peek(rb, &byte)) {
        printf("Next byte to process: 0x%02X\n", byte);
        
        // Check if we have more data
        printf("Bytes pending: %u\n", ringbuffer_size(rb));
        
        // Actually pop it for processing
        ringbuffer_pop(rb, &byte);
        printf("Processed: 0x%02X\n", byte);
    } else {
        printf("No data available\n");
    }
}

int main(void) {
    uint8_t buffer[8];
    ringbuffer_t rb;
    ringbuffer_init(&rb, buffer, 8);
    
    // Simulate ISR receiving data
    printf("Simulating UART reception...\n");
    uart_isr_handler(&rb, 'H');
    uart_isr_handler(&rb, 'e');
    uart_isr_handler(&rb, 'l');
    uart_isr_handler(&rb, 'l');
    uart_isr_handler(&rb, 'o');
    
    printf("\nProcessing received bytes:\n");
    while (!ringbuffer_is_empty(&rb)) {
        process_received_data(&rb);
    }
    
    return 0;
}
@endcode

@par Expected Output:
@code
Simulating UART reception...

Processing received bytes:
Next byte to process: 0x48
Bytes pending: 5
Processed: 0x48
Next byte to process: 0x65
Bytes pending: 4
Processed: 0x65
Next byte to process: 0x6C
Bytes pending: 3
Processed: 0x6C
Next byte to process: 0x6C
Bytes pending: 2
Processed: 0x6C
Next byte to process: 0x6F
Bytes pending: 1
Processed: 0x6F
@endcode

---

@subsection rb_example4 Example 4: Real-World Integration – UART Driver with Ring Buffer

A practical embedded systems example: UART receiver using a ringbuffer.

@code{.c}
#include "ringbuffer.h"
#include <stdint.h>
#include <string.h>

// ============ UART Driver Context ============
typedef struct {
    ringbuffer_t rx_buffer;
    uint8_t rx_data[256];  // 256-byte circular receive buffer
    uint8_t tx_buffer[256];
} uart_context_t;

// Global UART context (in real code, may use hardware module reference)
static uart_context_t uart1;

// ============ ISR: UART Receive Data Ready ============
// Called by hardware interrupt when byte received
void uart1_rx_isr(void) {
    // Read byte from hardware UART register
    uint8_t byte = UART_READ_DATA;  // Hypothetical hardware macro
    
    // Push into ringbuffer
    // If full, oldest byte is dropped (acceptable in many protocols)
    ringbuffer_push(&uart1.rx_buffer, byte);
    
    // Signal to task that data is available (e.g., post semaphore)
}

// ============ Task: UART Command Processor ============
// Called periodically to process received commands
void uart_process_commands(void) {
    uint8_t byte;
    static uint8_t command_buffer[64];
    static uint16_t cmd_index = 0;
    
    // Read all available bytes
    while (ringbuffer_pop(&uart1.rx_buffer, &byte)) {
        // Accumulate into command buffer
        if (byte == '\n') {
            // Command complete, process it
            command_buffer[cmd_index] = '\0';
            printf("Command received: %s\n", (char *)command_buffer);
            cmd_index = 0;
        } else if (cmd_index < sizeof(command_buffer) - 1) {
            command_buffer[cmd_index++] = byte;
        }
    }
}

// ============ Initialization ============
void uart_init(void) {
    // Initialize ringbuffer with pre-allocated memory
    ringbuffer_init(&uart1.rx_buffer, uart1.rx_data, sizeof(uart1.rx_data));
    
    // Enable UART interrupt
    // uart_enable_rx_interrupt();  // Hypothetical hardware call
    
    printf("UART initialized with %u-byte receive buffer\n", 
           sizeof(uart1.rx_data));
}

// ============ Main Loop (Simplified) ============
int main(void) {
    uart_init();
    
    // In real system, this would be a scheduler loop
    for (;;) {
        // Process pending UART data
        uart_process_commands();
        
        // Other tasks...
    }
    
    return 0;
}
@endcode

@par Benefits in This Integration:
- **ISR Efficiency**: ISR only pushes byte and returns (minimal latency)
- **Decoupling**: Command processing happens asynchronously in main task
- **Overflow Handling**: If buffer fills, oldest bytes drop (often acceptable for character streams)
- **No Dynamic Allocation**: All memory pre-allocated; suitable for safety-critical systems
- **Predictable Performance**: No malloc/free, bounded latency

---

@section rb_configuration Configuration & Behavior Options

The ringbuffer has minimal configuration, but behavior adapts automatically:

| Aspect | Behavior |
|--------|----------|
| **Buffer Size** | Any positive integer; power-of-two recommended for speed |
| **Full Behavior** | New data always succeeds; oldest discarded if full |
| **Empty Behavior** | Pop/peek return false; no partial reads |
| **Index Wrapping** | Automatic bitmask (power-of-2) or modulo (arbitrary size) |
| **Thread Safety** | **None** – external synchronization required |
| **Memory Allocation** | User-provided only; no dynamic allocation |

@subsection rb_max_size Maximum Practical Size

The library uses `uint16_t` for head, tail, and size:

@code{.c}
uint16_t head;      // Range: 0 to 65535
uint16_t tail;      // Range: 0 to 65535
uint16_t max_size;  // Range: 0 to 65535
@endcode

**Maximum buffer size: 65,535 bytes**

For larger buffers, modify the struct to use `uint32_t` (minor performance cost on 8/16-bit systems).

---

@section rb_pitfalls Common Pitfalls & Edge Cases

@subsection rb_pitfall_thread_safety Pitfall 1: Using from Multiple Contexts Without Synchronization

**Problem:** Ringbuffer is not reentrant. If ISR and task both call push/pop, state corruption is possible.

**Solution:** Disable interrupts or use a mutex:

@code{.c}
// Option A: Atomic push from ISR
void safe_isr_push(ringbuffer_t *rb, uint8_t data) {
    uint32_t flags = disable_interrupts();  // Save interrupt state
    ringbuffer_push(rb, data);
    restore_interrupts(flags);
}

// Option B: Mutex in task (slower, but straightforward)
mutex_lock(&uart_mutex);
while (ringbuffer_pop(&rb, &byte)) {
    process_byte(byte);
}
mutex_unlock(&uart_mutex);
@endcode

@subsection rb_pitfall_wrap_around Pitfall 2: Misunderstanding Wraparound Indices

**Problem:** Head/tail can exceed buffer size due to wraparound. Direct indexing fails:

@code{.c}
// ❌ WRONG – assumes linear indices
uint8_t *ptr = &rb->buffer[rb->head];  // Incorrect if head=0x12345

// ✓ CORRECT – ringbuffer handles wrapping internally
ringbuffer_push(&rb, value);  // Use API functions
@endcode

**Solution:** Always use the API functions; never index directly.

@subsection rb_pitfall_full_detection Pitfall 3: Relying Only on Index Comparison for Full Detection

**Problem:** When head==tail, is the buffer full or empty?

@code{.c}
// ❌ WRONG – cannot distinguish full from empty
if (rb->head == rb->tail) {
    // Is it full or empty? Unknown!
}

// ✓ CORRECT – ringbuffer_t has a 'full' flag for this
if (ringbuffer_is_full(&rb)) { ... }
if (ringbuffer_is_empty(&rb)) { ... }
@endcode

**Solution:** Use the provided `is_full()` and `is_empty()` functions.

@subsection rb_pitfall_stale_pointers Pitfall 4: Holding Stale Pointers to Buffer Contents

**Problem:** Pointers to buffer contents become invalid after wraparound:

@code{.c}
// ❌ WRONG
uint8_t *entry = &rb->buffer[rb->tail];  // Pointer saved
ringbuffer_pop(&rb, entry);              // Works here
ringbuffer_push(&rb, 0);                 // Tail advanced...
// entry is now stale! Buffer memory reused

// ✓ CORRECT – use value, not pointer
uint8_t value;
ringbuffer_pop(&rb, &value);
@endcode

**Solution:** Always copy values immediately; never cache pointers into the buffer.

---

@section rb_see_also See Also

- @ref ringbuffer_init() – Initialize a new ringbuffer
- @ref ringbuffer_push() – Add a byte
- @ref ringbuffer_pop() – Remove oldest byte
- @ref ringbuffer_peek() – View oldest byte without removing
- @ref ringbuffer_is_empty() – Check if empty
- @ref ringbuffer_is_full() – Check if full
- @ref ringbuffer_size() – Get count of stored bytes
- ringbuffer_t – Ringbuffer control structure

@note For thread-safe variants or variable-size element support, consider extending this library with wrappers or adapting the implementation.

*/

#ifdef __cplusplus
}
#endif
