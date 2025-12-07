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

    SECTION("Edgecases") {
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