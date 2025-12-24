#include <catch2/catch_test_macros.hpp>
#include "utils_timer.h"

TEST_CASE("timer_elapsed basic", "[timer]") {
    tick_t start = 100;
    tick_t now = 120;
    REQUIRE(timer_elapsed(start, now, 15)); // 120-100=20 >= 15
    REQUIRE_FALSE(timer_elapsed(start, now, 25));
}

TEST_CASE("timer_elapsed overflow safe", "[timer]") {
    tick_t start = 0xFFFFFFF0;
    tick_t now = 0x00000010;
    REQUIRE(timer_elapsed(start, now, 32)); // 0x10 - 0xFFFFFFF0 = 32
}

TEST_CASE("timer_periodic behavior", "[timer]") {
    tick_t last = 100;
    tick_t now = 120;
    REQUIRE(timer_periodic(&last, now, 15) == true);
    REQUIRE(last == now);
    REQUIRE(timer_periodic(&last, 125, 15) == false);
    REQUIRE(last == now);
}