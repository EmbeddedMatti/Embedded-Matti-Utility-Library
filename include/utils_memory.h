#ifndef UTILS_MEMORY_H
#define UTILS_MEMORY_H

#include <stddef.h>
#include <stdint.h>
#include <stdbool.h>

#ifdef __cplusplus
extern "C" {
#endif

/* =========================
 * Memory helpers
 * ========================= */

/**
 * @brief Safely copies bytes from a source buffer to a destination buffer with size checking.
 *
 * Step-by-step explanation:
 * 1. Validate input pointers and destination size.
 *    Example: dst = NULL → function returns false
 * 2. Determine the number of bytes to copy (minimum of src_size and dst_size).
 *    Example: src_size = 10, dst_size = 6 → n = 6
 * 3. Copy bytes one-by-one from source to destination.
 *    Example: [0xAA, 0xBB] → [0xAA, 0xBB]
 *
 * Edge cases / notes:
 * - Returns false if dst or src is NULL
 * - Partial copy occurs if src_size > dst_size
 * - No overlap handling (not memmove)
 *
 * Examples:
 * \code{.c}
 * uint8_t a[4], b[2] = {1,2};
 * mem_copy(a, 4, b, 2)    // Returns true
 *
 * mem_copy(NULL, 4, b, 2) // Returns false
 *
 * mem_copy(a, 1, b, 2)    // Returns false (not all data fits)
 * \endcode
 *
 * Optional mnemonic / summary:
 * - Copy min(src, dst) bytes safely
 *
 * @param dst Destination buffer
 * @param dst_size Size of destination buffer in bytes
 * @param src Source buffer
 * @param src_size Size of source buffer in bytes
 * @return true if all source bytes fit into destination, false otherwise
 */
bool mem_copy(void *dst, size_t dst_size,
              const void *src, size_t src_size);

/**
 * @brief Fills a memory region with a fixed byte value.
 *
 * Step-by-step explanation:
 * 1. Validate pointer and size.
 *    Example: size = 0 → return false
 * 2. Iterate over memory and assign value byte-by-byte.
 *    Example: value = 0xFF → [FF FF FF]
 *
 * Edge cases / notes:
 * - Returns false if dst is NULL
 * - Equivalent to memset but explicit loop
 *
 * Examples:
 * \code{.c}
 * uint8_t buf[3];
 * mem_set(buf, 3, 0xAA)   // Returns true → AA AA AA
 *
 * mem_set(NULL, 3, 0x00)  // Returns false
 *
 * mem_set(buf, 0, 0x00)   // Returns false
 * \endcode
 *
 * Optional mnemonic / summary:
 * - Paint memory with one byte
 *
 * @param dst Memory buffer to fill
 * @param size Number of bytes to write
 * @param value Byte value to write
 * @return true on success, false on invalid input
 */
bool mem_set(void *dst, size_t dst_size, uint8_t value);

/**
 * @brief Sets a memory region to zero.
 *
 * Step-by-step explanation:
 * 1. Validate pointer and size.
 *    Example: dst = NULL → return false
 * 2. Write zero to each byte.
 *    Example: [12 34] → [00 00]
 *
 * Edge cases / notes:
 * - Wrapper around mem_set with value 0
 *
 * Examples:
 * \code{.c}
 * uint8_t buf[2] = {1,2};
 * mem_zero(buf, 2)    // Returns true → 00 00
 *
 * mem_zero(NULL, 2)   // Returns false
 *
 * mem_zero(buf, 0)    // Returns false
 * \endcode
 *
 * Optional mnemonic / summary:
 * - Zero-fill buffer
 *
 * @param dst Memory buffer to clear
 * @param size Number of bytes to clear
 * @return true on success, false otherwise
 */
void mem_zero(void *dst, size_t size);

/**
 * @brief Securely clears memory by preventing compiler optimization.
 *
 * Step-by-step explanation:
 * 1. Validate pointer and size.
 *    Example: size = 0 → return false
 * 2. Write zeros using volatile access.
 *    Example: password buffer → cleared reliably
 *
 * Edge cases / notes:
 * - Prevents optimization removal
 * - Intended for secrets (keys, passwords)
 *
 * Examples:
 * \code{.c}
 * char key[16];
 * mem_secure_clear(key, 16)   // Returns true
 *
 * mem_secure_clear(NULL, 16)  // Returns false
 *
 * mem_secure_clear(key, 0)    // Returns false
 * \endcode
 *
 * Optional mnemonic / summary:
 * - Zero memory and force it to stick
 *
 * @param dst Memory buffer to clear
 * @param size Number of bytes to clear
 * @return true on success, false on invalid input
 */
void mem_secure_clear(void *dst, size_t size);

/**
 * @brief Compares two memory regions for byte-wise equality.
 *
 * Step-by-step explanation:
 * 1. Validate pointers and size.
 *    Example: size = 0 → equal by definition
 * 2. Compare each byte sequentially.
 *    Example: [AA BB] vs [AA BC] → mismatch
 *
 * Edge cases / notes:
 * - Constant-time not guaranteed
 * - NULL pointers return false
 *
 * Examples:
 * \code{.c}
 * mem_equal("AB", "AB", 2)   // Returns true
 *
 * mem_equal("AB", "AC", 2)   // Returns false
 *
 * mem_equal(NULL, "AB", 2)   // Returns false
 * \endcode
 *
 * Optional mnemonic / summary:
 * - Byte-by-byte compare
 *
 * @param a First memory block
 * @param b Second memory block
 * @param size Number of bytes to compare
 * @return true if equal, false otherwise
 */
bool mem_equal(const void *a, const void *b, size_t size);


/* =========================
 * String helpers
 * ========================= */

/**
 * @brief Copies a string into a buffer with guaranteed null-termination.
 *
 * Step-by-step explanation:
 * 1. Validate pointers and buffer size.
 * 2. Copy characters until buffer limit - 1.
 * 3. Append null-terminator.
 *
 * Edge cases / notes:
 * - Truncates long strings
 *
 * Examples:
 * \code{.c}
 * char buf[4];
 * str_copy(buf, 4, "HELLO")   // Returns false → "HEL"
 *
 * str_copy(buf, 4, "HI")      // Returns true → "HI"
 *
 * str_copy(NULL, 4, "HI")     // Returns false
 * \endcode
 *
 * Optional mnemonic / summary:
 * - Safe strcpy
 *
 * @param dst Destination buffer
 * @param dst_size Size of destination buffer
 * @param src Source string
 * @return true if fully copied, false if truncated or invalid
 */
size_t str_copy(char *dst, size_t dst_size, const char *src);

/**
 * @brief Appends a string to another string safely.
 *
 * Step-by-step explanation:
 * 1. Find end of destination string.
 * 2. Append source characters until space runs out.
 * 3. Null-terminate result.
 *
 * Edge cases / notes:
 * - Requires existing null-terminated dst
 *
 * Examples:
 * \code{.c}
 * char buf[6] = "Hi";
 * str_append(buf, 6, "!")     // Returns true → "Hi!"
 *
 * str_append(buf, 4, "ABC")   // Returns false → "HiA"
 *
 * str_append(NULL, 6, "!")    // Returns false
 * \endcode
 *
 * Optional mnemonic / summary:
 * - Safe strcat
 *
 * @param dst Destination string buffer
 * @param dst_size Total size of destination buffer
 * @param src String to append
 * @return true if fully appended, false otherwise
 */
size_t str_append(char *dst, size_t dst_size, const char *src);

/**
 * @brief Computes the length of a string with a maximum limit.
 *
 * Step-by-step explanation:
 * 1. Iterate until null-terminator or max_len.
 *    Example: "ABC\0" → length 3
 * 2. Stop if max_len reached.
 *    Example: max_len = 2 → length 2
 *
 * Edge cases / notes:
 * - Prevents runaway reads
 *
 * Examples:
 * \code{.c}
 * strn_len("HELLO", 10)   // Returns 5
 *
 * strn_len("HELLO", 3)    // Returns 3
 *
 * strn_len(NULL, 5)       // Returns 0
 * \endcode
 *
 * Optional mnemonic / summary:
 * - strlen with brakes
 *
 * @param str Input string
 * @param max_len Maximum characters to scan
 * @return Length of string up to max_len
 */
size_t strn_len(const char *str, size_t max_len);


/* =========================
 * Integer ↔ string helpers
 * ========================= */

/**
 * @brief Converts an unsigned 32-bit integer to a decimal string.
 *
 * Step-by-step explanation:
 * 1. Repeatedly divide number by 10.
 *    Example: 123 → 12 remainder 3
 * 2. Store digits in reverse.
 * 3. Reverse output buffer.
 *
 * Edge cases / notes:
 * - Buffer must be large enough (max 10 digits + null)
 *
 * Examples:
 * \code{.c}
 * u32_to_str(123, buf, 12)   // Returns true → "123"
 *
 * u32_to_str(0, buf, 2)      // Returns true → "0"
 *
 * u32_to_str(10, buf, 1)     // Returns false
 * \endcode
 *
 * Optional mnemonic / summary:
 * - Divide by 10, reverse digits
 *
 * @param value Unsigned integer value
 * @param out Output string buffer
 * @param out_size Size of output buffer
 * @return true on success, false if buffer too small
 */
bool u32_to_str(uint32_t value, char *buf, size_t buf_size);

/**
 * @brief Converts a signed 32-bit integer to a decimal string.
 *
 * Step-by-step explanation:
 * 1. Detect sign.
 *    Example: -42 → negative
 * 2. Convert absolute value.
 * 3. Prepend '-' if needed.
 *
 * Edge cases / notes:
 * - Handles INT32_MIN safely
 *
 * Examples:
 * \code{.c}
 * i32_to_str(-42, buf, 12)   // Returns true → "-42"
 *
 * i32_to_str(0, buf, 2)      // Returns true → "0"
 *
 * i32_to_str(123, buf, 2)    // Returns false
 * \endcode
 *
 * Optional mnemonic / summary:
 * - Sign + u32 conversion
 *
 * @param value Signed integer value
 * @param out Output string buffer
 * @param out_size Size of output buffer
 * @return true on success, false if buffer too small
 */
bool i32_to_str(int32_t value, char *buf, size_t buf_size);

/**
 * @brief Converts a decimal string to an unsigned 32-bit integer.
 *
 * Step-by-step explanation:
 * 1. Parse digits sequentially.
 *    Example: "123" → 1 → 12 → 123
 * 2. Detect non-digit characters.
 * 3. Check for overflow.
 *
 * Edge cases / notes:
 * - Rejects negative signs
 * - Overflow returns false
 *
 * Examples:
 * \code{.c}
 * str_to_u32("123", &v)   // Returns true → v = 123
 *
 * str_to_u32("12a", &v)   // Returns false
 *
 * str_to_u32(NULL, &v)    // Returns false
 * \endcode
 *
 * Optional mnemonic / summary:
 * - Accumulate ×10 + digit
 *
 * @param str Input decimal string
 * @param out Pointer to output integer
 * @return true on success, false on invalid input
 */
bool str_to_u32(const char *str, uint32_t *out);


/* =========================
 * Debug helpers
 * ========================= */

/**
 * @brief Converts raw memory data to a human-readable hex string.
 *
 * Step-by-step explanation:
 * 1. For each byte, extract high and low nibble.
 *    Example: 0xAF → A and F
 * 2. Convert nibbles to ASCII hex.
 * 3. Insert spaces between bytes.
 *
 * Edge cases / notes:
 * - Output buffer must be at least (len*3) bytes
 *
 * Examples:
 * \code{.c}
 * mem_to_hex(data, 2, buf, 6)   // Returns true → "AF 10"
 *
 * mem_to_hex(NULL, 2, buf, 6)   // Returns false
 *
 * mem_to_hex(data, 2, buf, 4)   // Returns false
 * \endcode
 *
 * Optional mnemonic / summary:
 * - Byte → hex nibbles
 *
 * @param data Input memory buffer
 * @param len Number of bytes
 * @param out Output string buffer
 * @param out_size Size of output buffer
 * @return true on success, false if buffer too small or invalid input
 */
bool mem_to_hex(const uint8_t *data, size_t len,
                char *out, size_t out_size);


/* =========================
 * Convenience macros
 * ========================= */

#define MEM_ZERO(x) mem_zero(&(x), sizeof(x))

#ifdef __cplusplus
}
#endif

#endif /* UTILS_MEMORY_H */
