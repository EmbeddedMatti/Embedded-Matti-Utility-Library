#include "utils_math.h"
#include <stdbool.h>

// Basic arithmetic functions
int32_t math_min(int32_t a, int32_t b) {
    return (a < b) ? a : b;
}

int32_t math_max(int32_t a, int32_t b) {
    return (a > b) ? a : b;
}

int32_t math_abs(int32_t value) {
    return (value < 0) ? -value : value;
}

int32_t math_sign(int32_t value) {
    if (value > 0) return 1;
    if (value < 0) return -1;
    return 0;
}

int32_t math_clamp(int32_t value, int32_t min_val, int32_t max_val) {
    if (value < min_val) return min_val;
    if (value > max_val) return max_val;
    return value;
}

// Floating point versions (als je float ondersteuning hebt)
#ifdef MATH_USE_FLOATS
float math_fclamp(float value, float min_val, float max_val) {
    if (value < min_val) return min_val;
    if (value > max_val) return max_val;
    return value;
}

float math_fmin(float a, float b) {
    return (a < b) ? a : b;
}

float math_fmax(float a, float b) {
    return (a > b) ? a : b;
}
#endif

// Linear interpolation
int32_t math_lerp(int32_t a, int32_t b, uint8_t t) {
    // t is 0-255 (8-bit fraction)
    int32_t range = b - a;
    return a + ((range * t) >> 8);
}

// Map value from one range to another
int32_t math_map(int32_t value, int32_t in_min, int32_t in_max, int32_t out_min, int32_t out_max) {
    // Voorkom divide-by-zero
    if (in_max == in_min) return out_min;
    
    // Bereken de mapped waarde
    int64_t result = ((int64_t)(value - in_min) * (out_max - out_min)) / (in_max - in_min) + out_min;
    
    return (int32_t)result;
}

// Saturating arithmetic (voorkom overflow)
int32_t math_saturating_add(int32_t a, int32_t b) {
    int32_t result = a + b;
    
    // Check for overflow
    if (a > 0 && b > 0 && result < 0) {
        return INT32_MAX;
    }
    // Check for underflow
    if (a < 0 && b < 0 && result > 0) {
        return INT32_MIN;
    }
    
    return result;
}

int32_t math_saturating_sub(int32_t a, int32_t b) {
    int32_t result = a - b;
    
    // Check for overflow
    if (a > 0 && b < 0 && result < 0) {
        return INT32_MAX;
    }
    // Check for underflow
    if (a < 0 && b > 0 && result > 0) {
        return INT32_MIN;
    }
    
    return result;
}

// Bit manipulation utilities
bool math_is_power_of_two(uint32_t value) {
    return (value != 0) && ((value & (value - 1)) == 0);
}

uint32_t math_next_power_of_two(uint32_t value) {
    if (value == 0) return 1;
    
    value--;
    value |= value >> 1;
    value |= value >> 2;
    value |= value >> 4;
    value |= value >> 8;
    value |= value >> 16;
    value++;
    
    return value;
}

uint8_t math_count_bits_set(uint32_t value) {
    uint8_t count = 0;
    while (value) {
        count += value & 1;
        value >>= 1;
    }
    return count;
}

uint32_t math_reverse_bits(uint32_t value) {
    value = ((value >> 1) & 0x55555555) | ((value & 0x55555555) << 1);
    value = ((value >> 2) & 0x33333333) | ((value & 0x33333333) << 2);
    value = ((value >> 4) & 0x0F0F0F0F) | ((value & 0x0F0F0F0F) << 4);
    value = ((value >> 8) & 0x00FF00FF) | ((value & 0x00FF00FF) << 8);
    value = (value >> 16) | (value << 16);
    
    return value;
}

// Circular increment/decrement (voor ring buffers e.d.)
uint32_t math_circular_increment(uint32_t index, uint32_t size) {
    return (index + 1) % size;
}

uint32_t math_circular_decrement(uint32_t index, uint32_t size) {
    return (index == 0) ? (size - 1) : (index - 1);
}

// Average calculations
int32_t math_average(int32_t a, int32_t b) {
    int64_t sum = (int64_t)a + (int64_t)b;
    return (int32_t)(sum / 2);
}

// Constrain angle to 0-359 degrees (for embedded controls)
uint16_t math_constrain_angle_360(int32_t angle) {
    angle %= 360;
    if (angle < 0) angle += 360;
    return (uint16_t)angle;
}

// Deadzone calculation (for joysticks/sensors)
int32_t math_deadzone(int32_t value, int32_t deadzone)
{
    if (deadzone <= 0) return value;
    if (value >= deadzone || value <= -deadzone) return value;
    return 0;
}

// Step function (comparison)
bool math_step(int32_t value, int32_t threshold) {
    return (value >= threshold) ? true : false;
}