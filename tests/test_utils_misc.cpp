#define CATCH_CONFIG_MAIN
#include <catch2/catch_test_macros.hpp>

extern "C" {
#include "utils_misc.h"
}

TEST_CASE("Bit helpers", "[bit]") {
    uint32_t flags = 0;

    SECTION("BIT_SET and BIT_IS_SET") {
        BIT_SET(flags, BIT(2));
        REQUIRE(BIT_IS_SET(flags, BIT(2)) == true);
        REQUIRE(BIT_IS_SET(flags, BIT(1)) == false);
    }

    SECTION("BIT_CLR") {
        BIT_SET(flags, BIT(1) | BIT(2));
        BIT_CLR(flags, BIT(2));
        REQUIRE(BIT_IS_SET(flags, BIT(2)) == false);
        REQUIRE(BIT_IS_SET(flags, BIT(1)) == true);
    }

    SECTION("BIT_TGL") {
        BIT_TGL(flags, BIT(1));
        REQUIRE(BIT_IS_SET(flags, BIT(1)) == true);
        BIT_TGL(flags, BIT(1));
        REQUIRE(BIT_IS_SET(flags, BIT(1)) == false);
    }
}

TEST_CASE("Array helpers", "[array]") {
    uint8_t arr[5] = {1,2,3,4,5};

    SECTION("array_u8_clear") {
        array_u8_clear(arr, 5);
        for (size_t i = 0; i < 5; i++) {
            REQUIRE(arr[i] == 0);
        }
    }

    SECTION("array_u8_fill") {
        array_u8_fill(arr, 5, 0xAA);
        for (size_t i = 0; i < 5; i++) {
            REQUIRE(arr[i] == 0xAA);
        }
    }
}

TEST_CASE("PRNG helpers", "[prng]") {
    prng_seed(123);

    SECTION("prng_u32 is deterministic") {
        uint32_t first = prng_u32();
        prng_seed(123);
        uint32_t second = prng_u32();
        REQUIRE(first == second);
    }

    SECTION("prng_range produces values in range") {
        prng_seed(42);
        for (int i = 0; i < 100; i++) {
            uint32_t val = prng_range(10, 20);
            REQUIRE(val >= 10);
            REQUIRE(val <= 20);
        }
    }
}

TEST_CASE("UNUSED macro", "[unused]") {
    // Het doel van UNUSED is om compiler warnings te vermijden.
    // We kunnen dit runtime niet 'checken', maar we kunnen het compileren zonder warnings testen.
    int x = 42;
    UNUSED(x); // moet geen warning geven
    REQUIRE(true); // dummy check zodat Catch2 het bestand compileert en runt
}

TEST_CASE("ARRAY_LEN macro", "[array]") {
    int arr1[5];
    char arr2[10];

    REQUIRE(ARRAY_LEN(arr1) == 5);
    REQUIRE(ARRAY_LEN(arr2) == 10);

    // Test dat het ook werkt in const arrays
    const uint8_t arr3[7] = {0};
    REQUIRE(ARRAY_LEN(arr3) == 7);
}

TEST_CASE("SWAP macro", "[swap]") {
    int a = 1;
    int b = 2;

    SWAP(int, a, b);
    REQUIRE(a == 2);
    REQUIRE(b == 1);

    // Swap back
    SWAP(int, a, b);
    REQUIRE(a == 1);
    REQUIRE(b == 2);

    // Test met char
    char c1 = 'x', c2 = 'y';
    SWAP(char, c1, c2);
    REQUIRE(c1 == 'y');
    REQUIRE(c2 == 'x');
}
