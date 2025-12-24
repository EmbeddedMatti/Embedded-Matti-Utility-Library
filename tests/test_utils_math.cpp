#include <catch2/catch_test_macros.hpp>
#include <climits>

#include <math.h>

extern "C" {
#include "utils_math.h" // C headers in extern "C"
}

TEST_CASE("Math - Basic arithmetic functions", "[math][basic]") {
  SECTION("Min and Max") {
    REQUIRE(math_min(5, 10) == 5); // Roept C functie aan!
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

  SECTION("Divide-by-zero") { REQUIRE(math_map(5, 10, 10, 0, 100) == 0); }

  SECTION("Negative ranges") {
    REQUIRE(math_map(-5, -10, 0, 0, 100) == 50);
    REQUIRE(math_map(-5, -10, 0, -100, 0) == -50);
  }
}

TEST_CASE("Math - Linear Interpolation (lerp)", "[math][lerp]") {
  SECTION("Basic tests") {
    REQUIRE(math_lerp(0, 100, 0) == 0);    // t = 0 → a
    REQUIRE(math_lerp(0, 100, 128) == 50); // t = 128 (~0.5) → halfway
    REQUIRE(math_lerp(0, 100, 255) == 99); // t = 255 → bijna b
  }

  SECTION("Edge cases") {
    REQUIRE(math_lerp(10, 20, 0) == 10);   // start value
    REQUIRE(math_lerp(10, 20, 255) == 19); // end value minus rounding
  }

  SECTION("Negative ranges") {
    REQUIRE(math_lerp(-10, 10, 128) == 0);    // halfway in negative->positive
    REQUIRE(math_lerp(-20, -10, 128) == -15); // negative range
  }

  SECTION("Reverse ranges (a > b)") {
    REQUIRE(math_lerp(20, 10, 128) == 15); // halfway down
    REQUIRE(math_lerp(10, 0, 64) == 7);    // 1/4th down (64/256 ≈ 0.25)
  }

  SECTION("Small ranges") {
    REQUIRE(math_lerp(0, 1, 128) == 0); // rounding towards 0
    REQUIRE(math_lerp(0, 2, 128) == 1); // halfway
  }
}

TEST_CASE("Math - saturating operations", "[math][saturating]") {
  SECTION("Basic tests") {
    REQUIRE(math_saturating_add(50, 50) == 100);
    REQUIRE(math_saturating_sub(50, 50) == 0);
  }

  SECTION("Edge cases") {
    // Saturating addition
    REQUIRE(math_saturating_add(INT32_MAX, 1) == INT32_MAX);
    REQUIRE(math_saturating_add(INT32_MAX, 100) == INT32_MAX);
    REQUIRE(math_saturating_add(INT32_MIN, -1) == INT32_MIN);
    REQUIRE(math_saturating_add(INT32_MIN, -1000) == INT32_MIN);

    // Saturating subtraction
    REQUIRE(math_saturating_sub(INT32_MAX, -1) == INT32_MAX);
    REQUIRE(math_saturating_sub(INT32_MAX, -100) == INT32_MAX);
    REQUIRE(math_saturating_sub(INT32_MIN, 1) == INT32_MIN);
    REQUIRE(math_saturating_sub(INT32_MIN, 1000) == INT32_MIN);

    // Normal boundaries (no saturation)
    REQUIRE(math_saturating_add(INT32_MAX - 1, 1) == INT32_MAX);
    REQUIRE(math_saturating_sub(INT32_MIN + 1, 1) == INT32_MIN);

    // Mixed signs (should not saturate)
    REQUIRE(math_saturating_add(INT32_MAX, -1) == INT32_MAX - 1);
    REQUIRE(math_saturating_add(INT32_MIN, 1) == INT32_MIN + 1);
    REQUIRE(math_saturating_sub(INT32_MAX, 1) == INT32_MAX - 1);
    REQUIRE(math_saturating_sub(INT32_MIN, -1) == INT32_MIN + 1);

    // Zero inputs
    REQUIRE(math_saturating_add(0, 0) == 0);
    REQUIRE(math_saturating_add(0, 1234) == 1234);
    REQUIRE(math_saturating_add(0, -1234) == -1234);
    REQUIRE(math_saturating_sub(0, 0) == 0);
    REQUIRE(math_saturating_sub(0, 1234) == -1234);
    REQUIRE(math_saturating_sub(0, -1234) == 1234);

    // Small numbers, no saturation
    REQUIRE(math_saturating_add(1, -1) == 0);
    REQUIRE(math_saturating_sub(-1, 1) == -2);
  }
}

TEST_CASE("math_is_power_of_two works correctly", "[math][bit]") {
  SECTION("Zero is not a power of two") {
    REQUIRE(math_is_power_of_two(0) == false);
  }

  SECTION("Exact powers of two return true") {
    REQUIRE(math_is_power_of_two(1) == true);
    REQUIRE(math_is_power_of_two(2) == true);
    REQUIRE(math_is_power_of_two(4) == true);
    REQUIRE(math_is_power_of_two(8) == true);
    REQUIRE(math_is_power_of_two(16) == true);
    REQUIRE(math_is_power_of_two(32) == true);
    REQUIRE(math_is_power_of_two(64) == true);
    REQUIRE(math_is_power_of_two(128) == true);
    REQUIRE(math_is_power_of_two(256) == true);
    REQUIRE(math_is_power_of_two(1024) == true);
    REQUIRE(math_is_power_of_two(0x80000000) == true); // highest possible 2^31
  }

  SECTION("Non-powers of two return false") {
    REQUIRE(math_is_power_of_two(3) == false);
    REQUIRE(math_is_power_of_two(5) == false);
    REQUIRE(math_is_power_of_two(6) == false);
    REQUIRE(math_is_power_of_two(7) == false);
    REQUIRE(math_is_power_of_two(9) == false);
    REQUIRE(math_is_power_of_two(10) == false);
    REQUIRE(math_is_power_of_two(12) == false);
    REQUIRE(math_is_power_of_two(15) == false);
    REQUIRE(math_is_power_of_two(18) == false);
    REQUIRE(math_is_power_of_two(33) == false);
    REQUIRE(math_is_power_of_two(100) == false);
    REQUIRE(math_is_power_of_two(0xFFFFFFFF) == false);
  }
}


TEST_CASE("math_next_power_of_two works correctly", "[math][bit]") {
    SECTION("Edge cases") {
        REQUIRE(math_next_power_of_two(0) == 1);
        REQUIRE(math_next_power_of_two(1) == 1);
    }

    SECTION("Exact powers of two stay the same") {
        REQUIRE(math_next_power_of_two(2) == 2);
        REQUIRE(math_next_power_of_two(4) == 4);
        REQUIRE(math_next_power_of_two(8) == 8);
        REQUIRE(math_next_power_of_two(16) == 16);
        REQUIRE(math_next_power_of_two(32) == 32);
    }

    SECTION("Values between powers of two go to next power") {
        REQUIRE(math_next_power_of_two(3) == 4);
        REQUIRE(math_next_power_of_two(5) == 8);
        REQUIRE(math_next_power_of_two(6) == 8);
        REQUIRE(math_next_power_of_two(7) == 8);
        REQUIRE(math_next_power_of_two(9) == 16);
        REQUIRE(math_next_power_of_two(10) == 16);
        REQUIRE(math_next_power_of_two(17) == 32);
        REQUIRE(math_next_power_of_two(33) == 64);
  }

  SECTION("Large values") {
      REQUIRE(math_next_power_of_two(0x7FFFFFFF) == 0x80000000);
      REQUIRE(math_next_power_of_two(0x80000000) == 0x80000000);
  }
}


TEST_CASE("math_count_bits_set works correctly", "[math][bit]") {
  
  SECTION("Zero and single-bit values") {
    REQUIRE(math_count_bits_set(0u) == 0);
    REQUIRE(math_count_bits_set(1u) == 1);
    REQUIRE(math_count_bits_set(1u << 31) == 1); // MSB
  }

  SECTION("Dense bit patterns") {
    REQUIRE(math_count_bits_set(0xFFFFFFFFu) == 32);
    REQUIRE(math_count_bits_set(0xFFFF0000u) == 16);
    REQUIRE(math_count_bits_set(0x0000FFFFu) == 16);
  }

  SECTION("Alternating patterns") {
    REQUIRE(math_count_bits_set(0b10101010101010101010101010101010u) == 16);
    REQUIRE(math_count_bits_set(0b01010101010101010101010101010101u) == 16);
  }
}

TEST_CASE("math_reverse_bits", "[math][bit]") {
  REQUIRE(math_reverse_bits(0x00000000u) == 0x00000000u);
  REQUIRE(math_reverse_bits(0xFFFFFFFFu) == 0xFFFFFFFFu);

  REQUIRE(math_reverse_bits(0x00000001u) == 0x80000000u);
  REQUIRE(math_reverse_bits(0x80000000u) == 0x00000001u);

  REQUIRE(math_reverse_bits(0x0000000Fu) == 0xF0000000u);
  REQUIRE(math_reverse_bits(0xF0000000u) == 0x0000000Fu);

  REQUIRE(math_reverse_bits(0x12345678u) == 0x1E6A2C48u);
}

TEST_CASE("math_circular_increment", "[math][circular]") {
  SECTION("normale increment") {
    REQUIRE(math_circular_increment(0, 8) == 1);
    REQUIRE(math_circular_increment(3, 8) == 4);
  }

  SECTION("wrap-around bij einde") {
    REQUIRE(math_circular_increment(7, 8) == 0);
  }

  SECTION("size == 1") {
    REQUIRE(math_circular_increment(0, 1) == 0);
  }
}

TEST_CASE("math_circular_decrement", "[math][circular]") {
  SECTION("normale decrement") {
    REQUIRE(math_circular_decrement(5, 8) == 4);
    REQUIRE(math_circular_decrement(1, 8) == 0);
  }

  SECTION("wrap-around bij begin") {
    REQUIRE(math_circular_decrement(0, 8) == 7);
  }

  SECTION("size == 1") {
    REQUIRE(math_circular_decrement(0, 1) == 0);
  }
}

TEST_CASE("math_average", "[math][average]") {
  SECTION("gelijke waarden") {
    REQUIRE(math_average(0, 0) == 0);
    REQUIRE(math_average(5, 5) == 5);
    REQUIRE(math_average(-3, -3) == -3);
  }

  SECTION("even som") {
    REQUIRE(math_average(2, 4) == 3);
    REQUIRE(math_average(-2, -4) == -3);
    REQUIRE(math_average(-6, 2) == -2);
  }

  SECTION("oneven som (afronding naar nul)") {
    REQUIRE(math_average(1, 2) == 1);   // (1 + 2) / 2 = 1.5 → 1
    REQUIRE(math_average(2, 3) == 2);
    REQUIRE(math_average(-1, -2) == -1); // -1.5 → -1
    REQUIRE(math_average(-1, 2) == 0);   // 0.5 → 0
  }

  SECTION("extreme waarden (geen overflow)") {
    REQUIRE(math_average(INT32_MAX, INT32_MAX) == INT32_MAX);
    REQUIRE(math_average(INT32_MIN, INT32_MIN) == INT32_MIN);
    REQUIRE(math_average(INT32_MIN, INT32_MAX) == 0);
  }
}

TEST_CASE("math_constrain_angle_360", "[math][angle]") {

  SECTION("zero angle") {
    REQUIRE(math_constrain_angle_360(0) == 0);
  }

  SECTION("positive angles") {
    REQUIRE(math_constrain_angle_360(180) == 180);
    REQUIRE(math_constrain_angle_360(359) == 359);
    REQUIRE(math_constrain_angle_360(360) == 0);
    REQUIRE(math_constrain_angle_360(725) == 5);
  }

  SECTION("negative angles") {
    REQUIRE(math_constrain_angle_360(-45) == 315);
    REQUIRE(math_constrain_angle_360(-180) == 180);
    REQUIRE(math_constrain_angle_360(-359) == 1);
    REQUIRE(math_constrain_angle_360(-360) == 0);
    REQUIRE(math_constrain_angle_360(-725) == 355);
  }

  SECTION("extreme int32_t values") {
    REQUIRE(math_constrain_angle_360(INT32_MAX) < 360);
    REQUIRE(math_constrain_angle_360(INT32_MIN) < 360);
  }
}

TEST_CASE("math_deadzone", "[math][deadzone]") {

  SECTION("zero value") {
    REQUIRE(math_deadzone(0, 0) == 0);
    REQUIRE(math_deadzone(0, 10) == 0);
  }

  SECTION("values inside deadzone") {
    REQUIRE(math_deadzone(5, 10) == 0);
    REQUIRE(math_deadzone(-5, 10) == 0);
    REQUIRE(math_deadzone(9, 10) == 0);
    REQUIRE(math_deadzone(-9, 10) == 0);
  }

  SECTION("values on deadzone boundary") {
    REQUIRE(math_deadzone(10, 10) == 10);
    REQUIRE(math_deadzone(-10, 10) == -10);
  }

  SECTION("values outside deadzone") {
    REQUIRE(math_deadzone(15, 10) == 15);
    REQUIRE(math_deadzone(-20, 10) == -20);
  }

  SECTION("deadzone equals zero") {
    REQUIRE(math_deadzone(5, 0) == 5);
    REQUIRE(math_deadzone(-5, 0) == -5);
  }

  SECTION("large int32_t values") {
    REQUIRE(math_deadzone(INT32_MAX, 10) == INT32_MAX);
    REQUIRE(math_deadzone(INT32_MIN, 10) == INT32_MIN);
  }
}

TEST_CASE("math_step", "[math][step]") {

    SECTION("value greater than threshold") {
        REQUIRE(math_step(10, 5) == true);
        REQUIRE(math_step(100, 50) == true);
        REQUIRE(math_step(1, 0) == true);
    }

    SECTION("value equal to threshold") {
        REQUIRE(math_step(5, 5) == true);
        REQUIRE(math_step(0, 0) == true);
        REQUIRE(math_step(-10, -10) == true);
    }

    SECTION("value less than threshold") {
        REQUIRE(math_step(3, 5) == false);
        REQUIRE(math_step(0, 10) == false);
        REQUIRE(math_step(-5, 0) == false);
        REQUIRE(math_step(-20, -10) == false);
    }

    SECTION("negative threshold") {
        REQUIRE(math_step(-5, -10) == true);   // -5 >= -10
        REQUIRE(math_step(-15, -10) == false); // -15 >= -10 → false
    }

    SECTION("mixed positive and negative") {
        REQUIRE(math_step(5, -5) == true);  // 5 >= -5
        REQUIRE(math_step(-5, 5) == false); // -5 >= 5 → false
    }
}