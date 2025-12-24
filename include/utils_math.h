#ifndef UTILS_MATH_H
#define UTILS_MATH_H

#ifdef __cplusplus
extern "C" {
#endif

#include <stdint.h>
#include <stdbool.h>

// Basic arithmetic
/**
 * @brief Returns the smaller of two 32-bit integers.
 *
 * Step-by-step explanation:
 * 1. Compare the two input integers `a` and `b`.
 *    Example: a = 5, b = 10 → check if 5 < 10
 * 2. If `a` is less than `b`, return `a`; otherwise, return `b`.
 *    Example: a = 5, b = 10 → return 5
 * 3. The function directly returns the smaller value without modifying inputs.
 *    Example: a = -3, b = -7 → return -7
 *
 * Edge cases / notes:
 * - Works correctly for negative numbers.
 * - Handles equal numbers by returning either value (since they are equal);.
 * - No overflow risk because it only compares and returns values.
 *
 * Examples:
 * \code{.c}
 * math_min(5, 10);    // Returns 5
 * math_min(-3, -7);   // Returns -7
 * math_min(42, 42);   // Returns 42
 * \endcode
 *
 * Optional mnemonic / summary:
 * - "Return the lesser of the two."
 *
 * @param a First 32-bit integer to compare
 * @param b Second 32-bit integer to compare
 * @return The smaller of `a` and `b`
 */
int32_t math_min(int32_t a, int32_t b);

/**
 * @brief Returns the larger of two 32-bit integers.
 *
 * Step-by-step explanation:
 * 1. Compare the two input integers `a` and `b`.
 *    Example: a = 5, b = 10 → check if 5 > 10
 * 2. If `a` is greater than `b`, return `a`; otherwise, return `b`.
 *    Example: a = 5, b = 10 → return 10
 * 3. The function directly returns the larger value without modifying inputs.
 *    Example: a = -3, b = -7 → return -3
 *
 * Edge cases / notes:
 * - Works correctly for negative numbers.
 * - Handles equal numbers by returning either value (since they are equal).
 * - No overflow risk because it only compares and returns values.
 *
 * Examples:
 * \code{.c}
 * math_max(5, 10);  // Returns 10
 * math_max(-3, -7); // Returns -3
 * math_max(42, 42); // Returns 42
 * \endcode
 *
 * Optional mnemonic / summary:
 * - "Return the greater of the two."
 *
 * @param a First 32-bit integer to compare
 * @param b Second 32-bit integer to compare
 * @return The larger of `a` and `b`
 */
int32_t math_max(int32_t a, int32_t b);

/**
 * @brief Returns the absolute value of a 32-bit integer.
 *
 * Step-by-step explanation:
 * 1. Check if the input `value` is negative.
 *    Example: value = -7 → check if -7 < 0
 * 2. If `value` is negative, negate it to make it positive.
 *    Example: -7 → -(-7) = 7
 * 3. If `value` is non-negative, return it unchanged.
 *    Example: 5 → return 5
 *
 * Edge cases / notes:
 * - For INT32_MIN (-2147483648), negation may overflow because +2147483648 cannot be represented in int32_t.
 * - Works correctly for zero and positive numbers.
 *
 * Examples:
 * \code{.c}
 * math_abs(-7); // Returns 7
 * math_abs(5);  // Returns 5
 * math_abs(0);  // Returns 0
 * \endcode
 *
 * Optional mnemonic / summary:
 * - "Flip negative numbers to positive, leave positive numbers as is."
 *
 * @param value The 32-bit integer to get the absolute value of
 * @return The absolute value of `value`
 */
int32_t math_abs(int32_t value);

/**
 * @brief Returns the sign of a 32-bit integer.
 *
 * Step-by-step explanation:
 * 1. Check if `value` is greater than zero.
 *    Example: value = 7 → 7 > 0 → return 1
 * 2. If not, check if `value` is less than zero.
 *    Example: value = -3 → -3 < 0 → return -1
 * 3. If neither, `value` must be zero, so return 0.
 *    Example: value = 0 → return 0
 *
 * Edge cases / notes:
 * - Correctly handles zero.
 * - No overflow risk, as only comparison and constant returns are used.
 *
 * Examples:
 * \code{.c}
 * math_sign(10);    // Returns 1
 * math_sign(-42);   // Returns -1
 * math_sign(0);     // Returns 0
 * \endcode
 * Optional mnemonic / summary:
 * - "Positive → 1, Negative → -1, Zero → 0."
 *
 * @param value The 32-bit integer whose sign is to be determined
 * @return 1 if `value` is positive, -1 if `value` is negative, 0 if `value` is zero
 */
int32_t math_sign(int32_t value);

/**
 * @brief Clamps a 32-bit integer within a specified range.
 *
 * Step-by-step explanation:
 * 1. Check if `value` is less than `min_val`.
 *    Example: value = 3, min_val = 5 → 3 < 5 → return 5
 * 2. If not, check if `value` is greater than `max_val`.
 *    Example: value = 12, max_val = 10 → 12 > 10 → return 10
 * 3. If `value` is within the range [min_val, max_val], return `value` unchanged.
 *    Example: value = 7, min_val = 5, max_val = 10 → return 7
 *
 * Edge cases / notes:
 * - Assumes that `min_val` ≤ `max_val`. If not, behavior may be unexpected.
 * - Works correctly for negative ranges.
 * - No overflow risk from the comparisons themselves.
 *
 * Examples:
 * \code{.c}
 * math_clamp(3, 5, 10);     // Returns 5
 * math_clamp(12, 5, 10);    // Returns 10
 * math_clamp(7, 5, 10);     // Returns 7
 * \endcode
 *
 * Optional mnemonic / summary:
 * - "Keep the value inside [min_val, max_val]."
 *
 * @param value The 32-bit integer to clamp
 * @param min_val The minimum allowed value
 * @param max_val The maximum allowed value
 * @return `value` clamped between `min_val` and `max_val`
 */
int32_t math_clamp(int32_t value, int32_t min_val, int32_t max_val);

// Floating point (optioneel)
#ifdef MATH_USE_FLOATS
float math_fclamp(float value, float min_val, float max_val);
float math_fmin(float a, float b);
float math_fmax(float a, float b);
#endif

// Interpolation & mapping
/**
 * @brief Linear interpolation between two 32-bit integers.
 *
 * Computes a value between `a` and `b` based on an 8-bit fraction `t`.
 * This is a fixed-point variant of lerp without using floating point.
 *
 * Step-by-step explanation:
 * 1. Determine the range between the start and end values.
 *    range = b - a
 *    Example: a = 10, b = 20 → range = 10
 *
 * 2. Scale the range by the interpolation factor `t` (0–255).
 *    (range * t)
 *    Example: range = 10, t = 128 → 10 * 128 = 1280
 *
 * 3. Divide by 256 using a bit shift to scale back down.
 *    (range * t) >> 8
 *    Example: 1280 >> 8 = 5
 *
 * 4. Add the result to the start value.
 *    result = a + scaled value
 *    Example: 10 + 5 = 15
 *
 * Edge cases / notes:
 * - `t = 0`   → result is exactly `a`
 * - `t = 255` → result is very close to `b` (may differ by 1 LSB)
 * - Multiplication `range * t` may overflow for very large values
 *   of `a` and `b`
 * - Uses fixed-point arithmetic (no floating point)
 *
 * Examples:
 * \code{.c}
 * math_lerp(10, 20, 0);    // Returns 10
 * math_lerp(10, 20, 128);  // Returns 15
 * math_lerp(10, 20, 255);  // Returns 19
 * \endcode
 *
 * Optional mnemonic:
 * - "Start + fraction of the difference"
 *
 * @param a Start value
 * @param b End value
 * @param t Interpolation factor (0–255), where 0 = a and 255 ≈ b
 * @return Interpolated value between a and b
 */
int32_t math_lerp(int32_t a, int32_t b, uint8_t t);

/**
 * @brief Linearly maps an integer value from one range into another range.
 *
 * Step-by-step explanation:
 * 1. Normalize the input value relative to the input range.
 *    This is done by subtracting the minimum of the input range.
 *    Example:
 *      value = 5, in_min = 0  ->  value - in_min = 5
 *
 * 2. Scale the normalized value to the size of the output range.
 *    Multiply by (out_max - out_min).
 *    Example:
 *      normalized = 5
 *      out range = [0, 100] -> (out_max - out_min) = 100
 *      scaled = 5 * 100 = 500
 *
 * 3. Divide by the size of the input range to complete linear interpolation.
 *    Example:
 *      in range = [0, 10] -> (in_max - in_min) = 10
 *      scaled / input_range = 500 / 10 = 50
 *
 * 4. Offset the result by the output minimum.
 *    Example:
 *      out_min = 0
 *      final = 50 + 0 = 50
 *
 * Edge cases / notes:
 * - If in_max == in_min, division by zero would occur; the function
 *   returns out_min in this case.
 * - Intermediate calculation uses int64_t to reduce overflow risk.
 * - Final result is truncated toward zero due to integer division.
 * - Behavior is linear but not clamped; values outside the input range
 *   will extrapolate beyond the output range.
 *
 * Examples:
 * \code{.c}
 * math_map(5, 0, 10, 0, 100);   // Returns 50
 * math_map(0, 0, 10, -1, 1);    // Returns -1
 * math_map(10, 0, 10, -1, 1);   // Returns 1
 * math_map(15, 0, 10, 0, 100);  // Returns 150
 * \endcode
 *
 * Optional mnemonic / summary:
 * - "Shift → Scale → Divide → Offset"
 *
 * @param value    Input value to be mapped
 * @param in_min   Lower bound of the input range
 * @param in_max   Upper bound of the input range
 * @param out_min  Lower bound of the output range
 * @param out_max  Upper bound of the output range
 * @return Mapped value in the output range (integer, truncated)
 */
int32_t math_map(int32_t value, int32_t in_min, int32_t in_max, int32_t out_min, int32_t out_max);

// Saturating arithmetic

/**
 * @brief Performs addition of two 32-bit integers with saturation on overflow/underflow.
 *
 * Step-by-step explanation:
 * 1. Add `a` and `b` normally.
 *    Example: a = 1000000000, b = 1500000000 → result = 2500000000 (overflow in int32_t)
 * 2. Check for positive overflow: if both `a` and `b` are positive and `result` is negative, return INT32_MAX.
 *    Example: a = INT32_MAX, b = 1 → result wraps to negative → return 2147483647
 * 3. Check for negative underflow: if both `a` and `b` are negative and `result` is positive, return INT32_MIN.
 *    Example: a = INT32_MIN, b = -1 → result wraps to positive → return -2147483648
 * 4. If no overflow or underflow occurs, return the normal sum.
 *    Example: a = 10, b = 20 → result = 30 → return 30
 *
 * Edge cases / notes:
 * - Correctly handles INT32_MAX and INT32_MIN saturation.
 * - No risk of undefined behavior due to overflow because it explicitly checks for it.
 * - Assumes standard two's complement representation of int32_t.
 *
 * Examples:
 * \code{.c}
 * math_saturating_add(1000000000, 1500000000);      // Returns 2147483647
 * math_saturating_add(-2000000000, -1500000000);    // Returns -2147483648
 * math_saturating_add(100, 50);                     // Returns 150
 * \endcode
 *
 * Optional mnemonic / summary:
 * - "Add, but don’t overflow: clamp to INT32_MAX/MIN if needed."
 *
 * @param a First 32-bit integer to add
 * @param b Second 32-bit integer to add
 * @return Sum of `a` and `b`, saturated to INT32_MAX or INT32_MIN if overflow/underflow occurs
 */
int32_t math_saturating_add(int32_t a, int32_t b);
/**
 * @brief Performs subtraction of two 32-bit integers with saturation on overflow/underflow.
 *
 * Step-by-step explanation:
 * 1. Subtract `b` from `a` normally.
 *    Example: a = 2000000000, b = -1500000000 → result = 3500000000 (overflow in int32_t)
 * 2. Check for positive overflow: if `a` is positive, `b` is negative, and `result` is negative, return INT32_MAX.
 *    Example: a = INT32_MAX, b = -1 → result wraps negative → return 2147483647
 * 3. Check for negative underflow: if `a` is negative, `b` is positive, and `result` is positive, return INT32_MIN.
 *    Example: a = INT32_MIN, b = 1 → result wraps positive → return -2147483648
 * 4. If no overflow or underflow occurs, return the normal difference.
 *    Example: a = 50, b = 20 → result = 30 → return 30
 *
 * Edge cases / notes:
 * - Correctly handles INT32_MAX and INT32_MIN saturation.
 * - No risk of undefined behavior due to overflow because it explicitly checks for it.
 * - Assumes standard two's complement representation of int32_t.
 *
 * Examples:
 * \code{.c}
 * math_saturating_sub(2000000000, -1500000000); // Returns 2147483647
 * math_saturating_sub(-2000000000, 1500000000); // Returns -2147483648
 * math_saturating_sub(50, 20);                  // Returns 30
 * \endcode
 *
 * Optional mnemonic / summary:
 * - "Subtract safely: clamp to INT32_MAX/MIN if overflow/underflow occurs."
 *
 * @param a Minuend 32-bit integer
 * @param b Subtrahend 32-bit integer
 * @return Difference of `a` and `b`, saturated to INT32_MAX or INT32_MIN if overflow/underflow occurs
 */
int32_t math_saturating_sub(int32_t a, int32_t b);

// Bit manipulation
/**
 * @brief Checks if a 32-bit unsigned integer is a power of two.
 *
 * Step-by-step explanation:
 * 1. Check if `value` is not zero.
 *    Example: value = 0 → false (0 is not a power of two)
 * 2. Perform bitwise AND of `value` and `value - 1`.
 *    - If the result is zero, `value` has exactly one bit set and is a power of two.
 *    - If the result is non-zero, `value` has multiple bits set and is not a power of two.
 *    Example: value = 8 (0b1000) → 8 & (8-1) = 0b1000 & 0b0111 = 0 → true
 *    Example: value = 10 (0b1010) → 10 & 9 = 0b1010 & 0b1001 = 0b1000 ≠ 0 → false
 *
 * Edge cases / notes:
 * - Returns false for 0, as 0 is not a power of two.
 * - Works correctly for all 32-bit unsigned integers.
 * - Very efficient bitwise check with O(1) complexity.
 *
 * Examples:
 * \code{.c}
 * math_is_power_of_two(0);  // Returns false
 * math_is_power_of_two(1);  // Returns true
 * math_is_power_of_two(8);  // Returns true
 * math_is_power_of_two(10); // Returns false
 * \endcode
 *
 * Optional mnemonic / summary:
 * - "Only one bit set → power of two."
 *
 * @param value 32-bit unsigned integer to check
 * @return true if `value` is a power of two, false otherwise
 */
bool math_is_power_of_two(uint32_t value);

/**
 * @brief Compute the smallest power of two >= input.
 *
 * Algorithm (bit-twiddling):
 * 1. If value is 0, return 1 (by definition)
 * 2. Subtract 1: ensures exact powers of two stay the same
 *    Example: 8 -> 7 (0b1000 -> 0b0111)
 * 3. Spread the highest set bit to the right:
 *       value |= value >> 1;
 *       value |= value >> 2;
 *       value |= value >> 4;
 *       value |= value >> 8;
 *       value |= value >> 16;
 *    Now all bits below the highest 1 are set:
 *       e.g., 0b0111 -> 0b0111 (unchanged for small numbers)
 *             0b1010 -> 0b1111
 * 4. Add 1: the value becomes the next power of two
 *       0b0111 + 1 -> 0b1000 (8)
 *
 * @param value Input number
 * @return uint32_t Next power of two >= value
 *
 * Examples:
 * \code{.c}
 * math_next_power_of_two(5);    // Returns 8
 * math_next_power_of_two(16);   // Returns 16
 * \endcode
 */
uint32_t math_next_power_of_two(uint32_t value);

/**
 * @brief Counts the number of set bits (1s) in a 32-bit unsigned integer.
 *
 * Step-by-step explanation:
 * 1. Initialize a counter `count` to 0.
 *    Example: count = 0
 * 2. Loop while `value` is not zero:
 *    - Add the least significant bit (`value & 1`) to `count`.
 *    - Shift `value` right by 1 to process the next bit.
 *    Example: value = 0b1011 → count = 0
 *             Step 1: count += 1 → count = 1, value >>= 1 → 0b101
 *             Step 2: count += 1 → count = 2, value >>= 1 → 0b10
 *             Step 3: count += 0 → count = 2, value >>= 1 → 0b1
 *             Step 4: count += 1 → count = 3, value >>= 1 → 0b0 → exit loop
 * 3. Return `count`, which is the number of bits set to 1.
 *    Example: return 3
 *
 * Edge cases / notes:
 * - Correctly handles `value = 0` (returns 0).
 * - Maximum return value is 32 for `value = 0xFFFFFFFF`.
 * - Simple and portable, but not the fastest method for large-scale bit counting.
 *
 * Examples:
 * \code{.c}
 * math_count_bits_set(0);           // Returns 0
 * math_count_bits_set(0b1011);      // Returns 3
 * math_count_bits_set(0xFFFFFFFF);  // Returns 32
 * \endcode
 *
 * Optional mnemonic / summary:
 * - "Shift and count each 1."
 *
 * @param value 32-bit unsigned integer to count set bits in
 * @return Number of bits set to 1 in `value`
 */
uint8_t math_count_bits_set(uint32_t value);

/**
 * @brief Reverses the bits of a 32-bit unsigned integer.
 *
 * Step-by-step explanation:
 * 1. Swap adjacent bits (bit 0 ↔ 1, 2 ↔ 3, etc.) using mask 0x55555555.
 *    Example: value = 0b1100 → after swap → 0b1100 (binary positions swapped pairwise)
 * 2. Swap consecutive 2-bit groups using mask 0x33333333.
 *    Example: value = 0b1100 → after swap → 0b0011
 * 3. Swap consecutive 4-bit nibbles using mask 0x0F0F0F0F.
 *    Example: value = 0b10110011 → after swap → 0b11001011
 * 4. Swap consecutive bytes using mask 0x00FF00FF.
 *    Example: value = 0x12345678 → after swap → 0x34127856
 * 5. Swap 16-bit halves to complete the full 32-bit reversal.
 *    Example: value = 0x12345678 → final reversed value = 0x1E6A2C48
 *
 * Edge cases / notes:
 * - Works correctly for all 32-bit unsigned integers.
 * - Efficient "divide-and-conquer" approach using masks and shifts.
 * - No overflow risk.
 *
 * Examples:
 * \code{.c}
 * math_reverse_bits(0x00000001); // Returns 0x80000000
 * math_reverse_bits(0xF0F0F0F0); // Returns 0x0F0F0F0F
 * math_reverse_bits(0x12345678); // Returns 0x1E6A2C48
 * \endcode
 *
 * Optional mnemonic / summary:
 * - "Swap progressively larger bit groups until fully reversed."
 *
 * @param value 32-bit unsigned integer to reverse bits
 * @return 32-bit unsigned integer with all bits reversed
 */
uint32_t math_reverse_bits(uint32_t value);

// Circular operations
/**
 * @brief Increments an index circularly within a given range.
 *
 * Step-by-step explanation:
 * 1. Add 1 to the current `index`.
 *    Example: index = 3 → index + 1 = 4
 * 2. Apply modulo operation with `size` to wrap around if necessary.
 *    Example: index + 1 = 4, size = 4 → 4 % 4 = 0
 * 3. Return the result as the next circular index.
 *    Example: index = 2, size = 5 → (2 + 1) % 5 = 3
 *
 * Edge cases / notes:
 * - Assumes `size > 0`; behavior is undefined if `size == 0`.
 * - Works correctly for `index` values from 0 up to `size - 1`.
 * - Useful for circular buffers or ring indices.
 *
 * Examples:
 * \code{.c}
 * math_circular_increment(2, 5); // Returns 3
 * math_circular_increment(4, 5); // Returns 0
 * math_circular_increment(0, 3); // Returns 1
 * \endcode
 *
 * Optional mnemonic / summary:
 * - "Add 1 and wrap around."
 *
 * @param index Current index
 * @param size Total number of elements (must be > 0)
 * @return Next index in circular order
 */
uint32_t math_circular_increment(uint32_t index, uint32_t size);

/**
 * @brief Decrements an index circularly within a given range.
 *
 * Step-by-step explanation:
 * 1. Check if `index` is zero.
 *    Example: index = 0 → wrap around to size - 1
 * 2. If `index` is zero, return `size - 1` to wrap around.
 *    Example: index = 0, size = 5 → return 4
 * 3. If `index` is not zero, subtract 1 to move to the previous index.
 *    Example: index = 3 → return 2
 *
 * Edge cases / notes:
 * - Assumes `size > 0`; behavior is undefined if `size == 0`.
 * - Works correctly for `index` values from 0 up to `size - 1`.
 * - Useful for circular buffers or ring indices.
 *
 * Examples:
 * \code{.c}
 * math_circular_decrement(0, 5); // Returns 4
 * math_circular_decrement(3, 5); // Returns 2
 * math_circular_decrement(1, 3); // Returns 0
 * \endcode
 *
 * Optional mnemonic / summary:
 * - "Subtract 1 and wrap around if at 0."
 *
 * @param index Current index
 * @param size Total number of elements (must be > 0)
 * @return Previous index in circular order
 */
uint32_t math_circular_decrement(uint32_t index, uint32_t size);

// Specialized functions
/**
 * @brief Computes the average of two 32-bit signed integers without overflow.
 *
 * This function calculates the average as if evaluating:
 *
 *     (a + b) / 2
 *
 * but avoids overflow by performing the addition using a 64-bit intermediate.
 *
 * Behavior details:
 * - Uses C integer division semantics (rounding toward zero).
 * - The result is identical to `(a + b) / 2` for all valid `int32_t` inputs.
 * - Safe for all combinations of positive, negative, and mixed-sign values.
 *
 * Implementation notes:
 * - A 64-bit intermediate is used to prevent overflow when adding `a` and `b`.
 * - The final result is cast back to `int32_t`.
 * - Suitable for embedded systems where correctness and defined behavior
 *   are preferred over micro-optimizations.
 *
 * Examples:
 * \code{.c}
 * math_average(5, 7);             // Returns 6
 * math_average(10, 20);           // Returns 15
 * math_average(-5, 5);            // Returns 0
 * math_average(INT32_MIN,
 *              INT32_MAX);        // Returns 0
 * \endcode
 *
 * @param a First 32-bit signed integer
 * @param b Second 32-bit signed integer
 * @return Integer average of @p a and @p b, rounded toward zero
 */
int32_t math_average(int32_t a, int32_t b);

/**
 * @brief Constrains any angle to the range [0, 360) degrees.
 *
 * Step-by-step explanation:
 * 1. Take the input `angle` modulo 360 to reduce it within [-359, 359].
 *    Example: angle = 725 → 725 % 360 = 5
 * 2. If the result is negative, add 360 to shift it into the [0, 360) range.
 *    Example: angle = -45 → -45 % 360 = -45 → -45 + 360 = 315
 * 3. Cast the result to `uint16_t` and return.
 *    Example: return 5 → 5, return 315 → 315
 *
 * Edge cases / notes:
 * - Works for positive, negative, and zero angles.
 * - Returns 0 for multiples of 360 (e.g., 360, 720, -360 → 0).
 * - Assumes the input is within int32_t range.
 *
 * Examples:
 * \code{.c}
 * math_constrain_angle_360(725); // Returns 5
 * math_constrain_angle_360(-45); // Returns 315
 * math_constrain_angle_360(360); // Returns 0
 * \endcode
 *
 * Optional mnemonic / summary:
 * - "Wrap any angle into [0, 360) degrees."
 *
 * @param angle Angle in degrees (can be positive or negative)
 * @return Angle constrained to [0, 360) as a 16-bit unsigned integer
 */
uint16_t math_constrain_angle_360(int32_t angle);

/**
 * @brief Applies a deadzone to a 32-bit signed integer, zeroing small values.
 *
 * This function suppresses small input values (e.g., sensor or joystick noise)
 * by returning zero when the absolute value of the input is smaller than the
 * specified deadzone threshold.
 *
 * Step-by-step behavior:
 * 1. If `deadzone <= 0`, the input `value` is returned unchanged.
 * 2. If `value >= deadzone` or `value <= -deadzone`, return `value`.
 * 3. Otherwise, return 0 (the value is within the deadzone).
 *
 * Important notes / edge cases:
 * - Values exactly equal to the deadzone are preserved.
 * - Safe for all `int32_t` values, including `INT32_MIN` and `INT32_MAX`.
 * - Does not use `abs()` internally, so no overflow occurs for `INT32_MIN`.
 * - Designed for embedded use where deterministic behavior is required.
 *
 * Examples:
 * \code{.c}
 * math_deadzone(5, 10);         // Returns 0
 * math_deadzone(-8, 10);        // Returns 0
 * math_deadzone(10, 10);        // Returns 10
 * math_deadzone(-10, 10);       // Returns -10
 * math_deadzone(15, 10);        // Returns 15
 * math_deadzone(-20, 10);       // Returns -20
 * math_deadzone(42, 0);         // Returns 42
 * math_deadzone(INT32_MIN, 10); // Returns INT32_MIN
 * math_deadzone(INT32_MAX, 10); // Returns INT32_MAX
 * \endcode
 *
 * Summary:
 * - "Zero out values whose magnitude is smaller than the deadzone."
 *
 * @param value    Input value (signed 32-bit integer)
 * @param deadzone Threshold below which the value is zeroed.
 *                 If `deadzone <= 0`, the input value is returned unchanged.
 * @return 0 if |value| < deadzone, otherwise `value`
 */
int32_t math_deadzone(int32_t value, int32_t deadzone);

/**
 * @brief Implements a simple step function for 32-bit integers.
 *
 * Step-by-step explanation:
 * 1. Compare the input `value` with the `threshold`.
 *    Example: value = 10, threshold = 5 → 10 >= 5 → true
 * 2. If `value` is greater than or equal to `threshold`, return `true`; otherwise, return `false`.
 *    Example: value = 3, threshold = 5 → 3 >= 5 → false
 * 3. Result represents whether the input has reached or exceeded the threshold.
 *    Example: value = 5, threshold = 5 → return true
 *
 * Edge cases / notes:
 * - Works correctly for negative numbers and zero.
 * - Returns true if `value` equals `threshold`.
 *
 * Examples:
 * \code{.c}
 * math_step(10, 5); // Returns true
 * math_step(3, 5);  // Returns false
 * math_step(5, 5);  // Returns true
 * \endcode
 *
 * Optional mnemonic / summary:
 * - "Step function: output true once threshold is reached."
 *
 * @param value Input 32-bit integer to check
 * @param threshold Threshold value
 * @return true if `value` >= `threshold`, false otherwise
 */
bool math_step(int32_t value, int32_t threshold);

#ifdef __cplusplus
}
#endif

#endif // UTILS_MATH_H