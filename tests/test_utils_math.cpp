#include <catch2/catch_test_macros.hpp>
#include <climits>

extern "C" {
    #include "utils_math.h"  // C headers in extern "C"
}

TEST_CASE("Math - Basic arithmetic functions", "[math][basic]") {
    SECTION("Min and Max") {
        REQUIRE(math_min(5, 10) == 5);      // Roept C functie aan!
        REQUIRE(math_min(-5, 10) == -5);
        REQUIRE(math_max(5, 10) == 10);
    }
    
    SECTION("Clamp function") {
        REQUIRE(math_clamp(15, 0, 10) == 10);
        REQUIRE(math_clamp(-5, 0, 10) == 0);
        REQUIRE(math_clamp(5, 0, 10) == 5);
    }
    
    SECTION("Edge cases") {
        REQUIRE(math_min(INT32_MIN, INT32_MAX) == INT32_MIN);
        REQUIRE(math_max(INT32_MIN, INT32_MAX) == INT32_MAX);
    }
}

TEST_CASE("Math - Mapping function", "[math][map]") {
    SECTION("Basic tests") {
        REQUIRE(math_map(5, 0, 10, 0, 100) == 50);
        REQUIRE(math_map(5, 0, 10, 0, 1000) == 500);
        REQUIRE(math_map(75, 0, 100, 0, 1000) == 750);
    }

    SECTION("Edge cases") {
        REQUIRE(math_map(0, 0, 10, 0, 100) == 0);
        REQUIRE(math_map(10, 0, 10, 0, 100) == 100);
    }

    SECTION("Outside of reach") {
        REQUIRE(math_map(-5, 0, 10, 0, 100) == -50);
        REQUIRE(math_map(15, 0, 10, 0, 100) == 150);
    }

    SECTION("Divide-by-zero"){
        REQUIRE(math_map(5, 10, 10, 0, 100) == 0);
    }
    
    SECTION("Negative ranges") {
        REQUIRE(math_map(-5, -10, 0, 0, 100) == 50);
        REQUIRE(math_map(-5, -10, 0, -100, 0) == -50);
    }
}

TEST_CASE("Math - Linear Interpolation (lerp)", "[math][lerp]") {
    SECTION("Basic tests") {
        REQUIRE(math_lerp(0, 100, 0) == 0);       // t = 0 → a
        REQUIRE(math_lerp(0, 100, 128) == 50);    // t = 128 (~0.5) → halfway
        REQUIRE(math_lerp(0, 100, 255) == 99);    // t = 255 → bijna b
    }

    SECTION("Edge cases") {
        REQUIRE(math_lerp(10, 20, 0) == 10);      // start value
        REQUIRE(math_lerp(10, 20, 255) == 19);    // end value minus rounding
    }

    SECTION("Negative ranges") {
        REQUIRE(math_lerp(-10, 10, 128) == 0);    // halfway in negative->positive
        REQUIRE(math_lerp(-20, -10, 128) == -15); // negative range
    }

    SECTION("Reverse ranges (a > b)") {
        REQUIRE(math_lerp(20, 10, 128) == 15);    // halfway down
        REQUIRE(math_lerp(10, 0, 64) == 7);       // 1/4th down (64/256 ≈ 0.25)
    }

    SECTION("Small ranges") {
        REQUIRE(math_lerp(0, 1, 128) == 0);       // rounding towards 0
        REQUIRE(math_lerp(0, 2, 128) == 1);       // halfway
    }
}