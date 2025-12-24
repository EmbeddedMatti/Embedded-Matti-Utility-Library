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

#ifdef __cplusplus
}
#endif
