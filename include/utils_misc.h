#ifndef UTILS_MISC_H
#define UTILS_MISC_H

#include <stdint.h>
#include <stddef.h>
#include <stdbool.h>

#ifdef __cplusplus
extern "C" {
#endif

/* ============================================================
 * General helpers
 * ============================================================ */

#ifndef UNUSED
#define UNUSED(x) ((void)(x))
#endif

#define ARRAY_LEN(arr) (sizeof(arr) / sizeof((arr)[0]))

#define SWAP(type, a, b) \
    do {                \
        type tmp = (a); \
        (a) = (b);      \
        (b) = tmp;      \
    } while (0)

/* ============================================================
 * Bit / flag helpers
 * ============================================================ */

#define BIT(n)              (1UL << (n))
#define BIT_SET(var, mask)  ((var) |= (mask))
#define BIT_CLR(var, mask)  ((var) &= ~(mask))
#define BIT_TGL(var, mask)  ((var) ^= (mask))
#define BIT_IS_SET(var, m)  (((var) & (m)) != 0U)

/* ============================================================
 * Alignment helpers
 * ============================================================ */

#define ALIGN_UP(x, a)   (((x) + ((a)-1)) & ~((a)-1))
#define ALIGN_DOWN(x,a) ((x) & ~((a)-1))

/* ============================================================
 * Array helpers
 * ============================================================ */

/**
 * @brief Clears an array of uint8_t values by setting all elements to zero.
 *
 * Step-by-step explanation:
 * 1. Check if the array pointer is NULL.
 *    Example: arr = NULL → function returns immediately.
 * 2. Iterate over the array from index 0 to len - 1.
 *    Example: len = 4 → indices 0,1,2,3 are visited.
 * 3. Assign 0 to each element.
 *    Example: [5, 7, 9] → [0, 0, 0]
 *
 * Edge cases / notes:
 * - If arr is NULL, the function does nothing.
 * - If len is 0, the loop is skipped.
 * - No bounds checking beyond len; caller must ensure valid memory.
 * 
 * Examples:
 * \code{.c}
 * // Example 1:
 * array_u8_clear(buf, 4)    // buf becomes {0, 0, 0, 0}
 * 
 * // Example 2:
 * array_u8_clear(buf, 0)    // No change
 * 
 * // Example 3:
 * array_u8_clear(NULL, 5)   // Safe no-op
 * \endcode
 *
 * Optional mnemonic / summary:
 * - “Zero every byte in the array.”
 *
 * @param arr Pointer to the uint8_t array to clear
 * @param len Number of elements in the array
 * @return void
 */
void array_u8_clear(uint8_t *arr, size_t len);

/**
 * @brief Fills an array of uint8_t values with a constant value.
 *
 * Step-by-step explanation:
 * 1. Check if the array pointer is NULL.
 *    Example: arr = NULL → function returns immediately.
 * 2. Iterate over the array from index 0 to len - 1.
 *    Example: len = 3 → indices 0,1,2 are visited.
 * 3. Assign the given value to each element.
 *    Example: value = 0xFF → [0,0,0] becomes [255,255,255]
 *
 * Edge cases / notes:
 * - If arr is NULL, the function does nothing.
 * - If len is 0, the loop is skipped.
 * - Value is copied verbatim; no masking or transformation.
 *
 * Examples:
 * \code{.c}
 * // Example 1:
 * array_u8_fill(buf, 4, 0xAA)   // buf = {170,170,170,170}
 * 
 * // Example 2:
 * array_u8_fill(buf, 3, 0)      // buf = {0,0,0}
 * 
 * // Example 3:
 * array_u8_fill(NULL, 5, 1)     // Safe no-op
 * \endcode
 *
 * Optional mnemonic / summary:
 * - “Write the same byte everywhere.”
 *
 * @param arr Pointer to the uint8_t array to fill
 * @param len Number of elements in the array
 * @param value Value to store in each array element
 * @return void
 */
void array_u8_fill(uint8_t *arr, size_t len, uint8_t value);

/* ============================================================
 * Pseudo random generator
 * ============================================================ */

/**
 * @brief Seeds the pseudo-random number generator with a starting value.
 *
 * Step-by-step explanation:
 * 1. Check if the provided seed is zero.
 *    Example: seed = 0 → replaced with 1.
 * 2. Store the seed in the internal PRNG state.
 *    Example: seed = 123 → prng_state = 123.
 *
 * Edge cases / notes:
 * - Seed value 0 is forbidden and automatically replaced by 1.
 * - Deterministic: same seed produces the same random sequence.
 * - Affects all future PRNG outputs.
 *
 * Examples:
 * \code{.c}
 * // Example 1:
 * prng_seed(1)        // Initializes PRNG with seed 1
 * 
 * // Example 2:
 * prng_seed(12345)    // Initializes PRNG with seed 12345
 * 
 * // Example 3:
 * prng_seed(0)        // Internally converted to seed 1
 * \endcode
 *
 * Optional mnemonic / summary:
 * - “Set the starting point of randomness.”
 *
 * @param seed Initial seed value for the PRNG (0 is replaced by 1)
 * @return void
 */
void     prng_seed(uint32_t seed);

/**
 * @brief Generates a 32-bit pseudo-random number using a linear congruential generator.
 *
 * Step-by-step explanation:
 * 1. Multiply the current PRNG state by a fixed multiplier.
 *    Example: state = 1 → 1103515245 × 1.
 * 2. Add a fixed increment constant.
 *    Example: +12345.
 * 3. Store the result as the new state and return it.
 *    Example: new state = 1103527590.
 *
 * Edge cases / notes:
 * - Overflow is intentional and wraps around modulo 2^32.
 * - Not cryptographically secure.
 * - Depends on previously set seed or default seed.
 *
 * Examples:
 * \code{.c}
 * // Example 1:
 * prng_seed(1);
 * prng_u32()          // Returns 1103527590
 * 
 * // Example 2:
 * prng_u32()          // Returns next deterministic value
 * 
 * // Example 3:
 * prng_seed(1);
 * prng_u32()          // Same output as Example 1
 * \endcode
 *
 * Optional mnemonic / summary:
 * - “LCG: state = state × A + C.”
 *
 * @param void No parameters
 * @return 32-bit pseudo-random value
 */
uint32_t prng_u32(void);

/**
 * @brief Generates a pseudo-random number within a specified inclusive range.
 *
 * Step-by-step explanation:
 * 1. Check if min is greater than or equal to max.
 *    Example: min = 5, max = 5 → return 5.
 * 2. Generate a 32-bit pseudo-random number.
 *    Example: r = prng_u32().
 * 3. Reduce the value to the desired range using modulo arithmetic.
 *    Example: range = max - min + 1 → r % range.
 * 4. Offset the result by min.
 *    Example: min = 10 → final value ≥ 10.
 *
 * Edge cases / notes:
 * - If min >= max, the function returns min.
 * - Range is inclusive of both min and max.
 * - Modulo bias may occur for non-power-of-two ranges.
 *
 * Examples:
 * \code{.c}
 * // Example 1:
 * prng_range(0, 9)     // Returns value between 0 and 9
 * 
 * // Example 2:
 * prng_range(10, 10)   // Returns 10
 * 
 * // Example 3:
 * prng_range(5, 3)     // Returns 5
 * \endcode
 *
 * Optional mnemonic / summary:
 * - “Random number, clamped to a range.”
 *
 * @param min Lower bound of the range (inclusive)
 * @param max Upper bound of the range (inclusive)
 * @return Pseudo-random value between min and max
 */
uint32_t prng_range(uint32_t min, uint32_t max);

#ifdef __cplusplus
}
#endif

#endif /* UTILS_MISC_H */
