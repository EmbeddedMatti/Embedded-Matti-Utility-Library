#include "utils_misc.h"

/* ============================================================
 * Array helpers
 * ============================================================ */

void array_u8_clear(uint8_t *arr, size_t len)
{
    if (!arr) return;

    for (size_t i = 0; i < len; i++) {
        arr[i] = 0U;
    }
}

void array_u8_fill(uint8_t *arr, size_t len, uint8_t value)
{
    if (!arr) return;

    for (size_t i = 0; i < len; i++) {
        arr[i] = value;
    }
}

/* ============================================================
 * Pseudo random generator (LCG)
 * ============================================================ */

/*
 * Linear Congruential Generator
 * Deterministisch, klein, snel
 */
static uint32_t prng_state = 1U;

void prng_seed(uint32_t seed)
{
    if (seed == 0U) {
        seed = 1U;
    }
    prng_state = seed;
}

uint32_t prng_u32(void)
{
    prng_state = (1103515245UL * prng_state + 12345UL);
    return prng_state;
}

uint32_t prng_range(uint32_t min, uint32_t max)
{
    if (min >= max) {
        return min;
    }

    uint32_t r = prng_u32();
    return min + (r % (max - min + 1U));
}
