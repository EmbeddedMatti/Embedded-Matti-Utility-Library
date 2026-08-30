#include <catch2/catch_test_macros.hpp>
#include <cstring>

extern "C" {
#include "utils_memory.h"
}

/* =========================
 * Memory helpers
 * ========================= */

TEST_CASE("mem_copy copies data safely")
{
    uint8_t src[4] = {1, 2, 3, 4};
    uint8_t dst[4] = {0};

    REQUIRE(mem_copy(dst, sizeof(dst), src, sizeof(src)) == true);
    REQUIRE(mem_equal(src, dst, sizeof(src)));
}

TEST_CASE("mem_copy detects truncation")
{
    uint8_t src[4] = {1, 2, 3, 4};
    uint8_t dst[2] = {0};

    REQUIRE(mem_copy(dst, sizeof(dst), src, sizeof(src)) == false);
    REQUIRE(dst[0] == 1);
    REQUIRE(dst[1] == 2);
}

TEST_CASE("mem_set fills memory")
{
    uint8_t buf[5];

    REQUIRE(mem_set(buf, sizeof(buf), 0xAA) == true);
    for (uint8_t b : buf) {
        REQUIRE(b == 0xAA);
    }
}

TEST_CASE("mem_zero clears memory")
{
    uint8_t buf[3] = {1, 2, 3};

    mem_zero(buf, sizeof(buf));
    for (uint8_t b : buf) {
        REQUIRE(b == 0);
    }
}

TEST_CASE("mem_equal compares correctly")
{
    uint8_t a[3] = {1, 2, 3};
    uint8_t b[3] = {1, 2, 3};
    uint8_t c[3] = {1, 2, 4};

    REQUIRE(mem_equal(a, b, 3));
    REQUIRE_FALSE(mem_equal(a, c, 3));
}

/* =========================
 * String helpers
 * ========================= */

TEST_CASE("strn_len respects max length")
{
    REQUIRE(strn_len("hello", 10) == 5);
    REQUIRE(strn_len("hello", 3) == 3);
}

TEST_CASE("str_copy copies and null-terminates")
{
    char dst[8];

    size_t len = str_copy(dst, sizeof(dst), "test");
    REQUIRE(len == 4);
    REQUIRE(std::strcmp(dst, "test") == 0);
}

TEST_CASE("str_copy truncates safely")
{
    char dst[4];

    size_t len = str_copy(dst, sizeof(dst), "hello");
    REQUIRE(len == 5);               // full source length
    REQUIRE(std::strcmp(dst, "hel") == 0);
}

TEST_CASE("str_append appends correctly")
{
    char buf[10] = "hi";

    size_t len = str_append(buf, sizeof(buf), "!");
    REQUIRE(len == 3);
    REQUIRE(std::strcmp(buf, "hi!") == 0);
}

TEST_CASE("str_append truncates safely")
{
    char buf[5] = "abcd";

    size_t len = str_append(buf, sizeof(buf), "XYZ");
    REQUIRE(len == 7);               // attempted length
    REQUIRE(std::strcmp(buf, "abcd") == 0);
}

/* =========================
 * Integer <-> string helpers
 * ========================= */

TEST_CASE("u32_to_str converts correctly")
{
    char buf[12];

    REQUIRE(u32_to_str(0, buf, sizeof(buf)));
    REQUIRE(std::strcmp(buf, "0") == 0);

    REQUIRE(u32_to_str(12345, buf, sizeof(buf)));
    REQUIRE(std::strcmp(buf, "12345") == 0);
}

TEST_CASE("i32_to_str converts signed values")
{
    char buf[12];

    REQUIRE(i32_to_str(-42, buf, sizeof(buf)));
    REQUIRE(std::strcmp(buf, "-42") == 0);

    REQUIRE(i32_to_str(42, buf, sizeof(buf)));
    REQUIRE(std::strcmp(buf, "42") == 0);
}

TEST_CASE("str_to_u32 parses valid numbers")
{
    uint32_t value;

    REQUIRE(str_to_u32("123", &value));
    REQUIRE(value == 123);

    REQUIRE_FALSE(str_to_u32("12a3", &value));
    REQUIRE_FALSE(str_to_u32("", &value));
}

/* =========================
 * Hex helpers
 * ========================= */

TEST_CASE("mem_to_hex converts buffer")
{
    uint8_t data[3] = {0x01, 0xAF, 0x3C};
    char out[16];

    REQUIRE(mem_to_hex(data, sizeof(data), out, sizeof(out)));
    REQUIRE(std::strcmp(out, "01 AF 3C") == 0);
}

TEST_CASE("mem_to_hex detects small output buffer")
{
    uint8_t data[2] = {0xFF, 0xFF};
    char out[4];

    REQUIRE_FALSE(mem_to_hex(data, sizeof(data), out, sizeof(out)));
}
