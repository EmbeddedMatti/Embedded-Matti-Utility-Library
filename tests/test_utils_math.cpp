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