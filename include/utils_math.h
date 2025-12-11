#ifndef UTILS_MATH_H
#define UTILS_MATH_H

#ifdef __cplusplus
extern "C" {
#endif

#include <stdint.h>
#include <stdbool.h>

// Basic arithmetic
int32_t math_min(int32_t a, int32_t b);
int32_t math_max(int32_t a, int32_t b);
int32_t math_abs(int32_t value);
int32_t math_sign(int32_t value);
int32_t math_clamp(int32_t value, int32_t min_val, int32_t max_val);

// Floating point (optioneel)
#ifdef MATH_USE_FLOATS
float math_fclamp(float value, float min_val, float max_val);
float math_fmin(float a, float b);
float math_fmax(float a, float b);
#endif

// Interpolation & mapping
int32_t math_lerp(int32_t a, int32_t b, uint8_t t);
int32_t math_map(int32_t value, int32_t in_min, int32_t in_max, int32_t out_min, int32_t out_max);

// Saturating arithmetic
int32_t math_saturating_add(int32_t a, int32_t b);
int32_t math_saturating_sub(int32_t a, int32_t b);

// Bit manipulation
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
 * @example
 * math_next_power_of_two(5) -> 8
 * math_next_power_of_two(16) -> 16
 */
uint32_t math_next_power_of_two(uint32_t value);
uint8_t math_count_bits_set(uint32_t value);
uint32_t math_reverse_bits(uint32_t value);

// Circular operations
uint32_t math_circular_increment(uint32_t index, uint32_t size);
uint32_t math_circular_decrement(uint32_t index, uint32_t size);

// Specialized functions
int32_t math_average(int32_t a, int32_t b);
uint16_t math_constrain_angle_360(int32_t angle);
int32_t math_deadzone(int32_t value, int32_t deadzone);
bool math_step(int32_t value, int32_t threshold);

#ifdef __cplusplus
}
#endif

#endif // UTILS_MATH_H