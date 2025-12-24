#include <catch2/catch_test_macros.hpp>
#include "utils_ringbuffer.h"

/* ---------------------------------------------------------
 * Helpers
 * --------------------------------------------------------- */

static void fill_buffer(ringbuffer_t &rb, uint8_t start, uint8_t count) {
    for (uint8_t i = 0; i < count; i++) {
        ringbuffer_push(&rb, start + i);
    }
}

/* ---------------------------------------------------------
 * Power-of-two buffer (bitmask path)
 * --------------------------------------------------------- */

TEST_CASE("Ringbuffer power-of-two size", "[ringbuffer][pow2]") {
    constexpr uint16_t SIZE = 8;   // power of two
    uint8_t data[SIZE];
    ringbuffer_t rb;

    ringbuffer_init(&rb, data, SIZE);

    SECTION("Initial state") {
        REQUIRE(ringbuffer_is_empty(&rb));
        REQUIRE_FALSE(ringbuffer_is_full(&rb));
        REQUIRE(ringbuffer_size(&rb) == 0);
        REQUIRE(rb.mask == SIZE - 1);
    }

    SECTION("Push and pop single element") {
        REQUIRE(ringbuffer_push(&rb, 0xAA));
        uint8_t v = 0;
        REQUIRE(ringbuffer_pop(&rb, &v));
        REQUIRE(v == 0xAA);
        REQUIRE(ringbuffer_is_empty(&rb));
    }

    SECTION("Fill buffer completely") {
        fill_buffer(rb, 0, SIZE);

        REQUIRE(ringbuffer_is_full(&rb));
        REQUIRE(ringbuffer_size(&rb) == SIZE);
    }

    SECTION("Wrap-around without overwrite") {
        fill_buffer(rb, 0, SIZE - 1);

        uint8_t v;
        REQUIRE(ringbuffer_pop(&rb, &v));
        REQUIRE(v == 0);

        REQUIRE(ringbuffer_push(&rb, 99));

        REQUIRE(ringbuffer_size(&rb) == SIZE - 1);
    }

    SECTION("Overwrite oldest data when full") {
        fill_buffer(rb, 10, SIZE);

        REQUIRE(ringbuffer_is_full(&rb));

        REQUIRE(ringbuffer_push(&rb, 99));

        uint8_t v;
        REQUIRE(ringbuffer_pop(&rb, &v));
        REQUIRE(v != 10);   // first element overwritten
    }
}

/* ---------------------------------------------------------
 * Non power-of-two buffer (modulo path)
 * --------------------------------------------------------- */

TEST_CASE("Ringbuffer non-power-of-two size", "[ringbuffer][generic]") {
    constexpr uint16_t SIZE = 7;   // NOT power of two
    uint8_t data[SIZE];
    ringbuffer_t rb;

    ringbuffer_init(&rb, data, SIZE);

    SECTION("Initial state") {
        REQUIRE(ringbuffer_is_empty(&rb));
        REQUIRE_FALSE(ringbuffer_is_full(&rb));
        REQUIRE(ringbuffer_size(&rb) == 0);
        REQUIRE(rb.mask == 0);
    }

    SECTION("Push / pop all elements") {
        fill_buffer(rb, 1, SIZE);

        REQUIRE(ringbuffer_is_full(&rb));

        for (uint8_t i = 1; i <= SIZE; i++) {
            uint8_t v;
            REQUIRE(ringbuffer_pop(&rb, &v));
            REQUIRE(v == i);
        }

        REQUIRE(ringbuffer_is_empty(&rb));
    }

    SECTION("Wrap-around with modulo arithmetic") {
        fill_buffer(rb, 20, SIZE - 1);

        uint8_t v;
        REQUIRE(ringbuffer_pop(&rb, &v));
        REQUIRE(v == 20);

        REQUIRE(ringbuffer_push(&rb, 99));
        REQUIRE(ringbuffer_push(&rb, 100));

        REQUIRE(ringbuffer_size(&rb) == SIZE);
    }

    SECTION("Overwrite behavior remains correct") {
        fill_buffer(rb, 50, SIZE);
        REQUIRE(ringbuffer_push(&rb, 0xEE));

        uint8_t v;
        REQUIRE(ringbuffer_pop(&rb, &v));
        REQUIRE(v != 50);
    }
}

/* ---------------------------------------------------------
 * Peek behavior (both paths)
 * --------------------------------------------------------- */

TEST_CASE("Ringbuffer peek does not modify state", "[ringbuffer][peek]") {
    constexpr uint16_t SIZE = 4;
    uint8_t data[SIZE];
    ringbuffer_t rb;

    ringbuffer_init(&rb, data, SIZE);

    ringbuffer_push(&rb, 42);
    ringbuffer_push(&rb, 43);

    uint8_t v;

    REQUIRE(ringbuffer_peek(&rb, &v));
    REQUIRE(v == 42);
    REQUIRE(ringbuffer_size(&rb) == 2);

    REQUIRE(ringbuffer_pop(&rb, &v));
    REQUIRE(v == 42);
}