#define CATCH_CONFIG_MAIN
#include <catch2/catch_test_macros.hpp>

extern "C" {
#include "utils_log.h"
}

#include <string>

/* ============================================================
 * Test helpers
 * ============================================================ */

static std::string log_buffer;

static void test_log_output(const char *msg)
{
    if (msg) {
        log_buffer += msg;
        log_buffer += '\n';
    }
}

static void clear_log_buffer(void)
{
    log_buffer.clear();
}

/* ============================================================
 * Tests
 * ============================================================ */

TEST_CASE("log_init registers output function")
{
    clear_log_buffer();
    log_init(test_log_output);

    LOG_ERROR("Test message");

#if LOG_ENABLE
    REQUIRE_FALSE(log_buffer.empty());
#else
    REQUIRE(log_buffer.empty());
#endif
}

TEST_CASE("LOG_INFO writes payload (if enabled)")
{
    clear_log_buffer();
    log_init(test_log_output);

    LOG_INFO("Hello world");

#if LOG_ENABLE && (LOG_LEVEL >= LOG_LEVEL_INFO)
    REQUIRE(log_buffer.find("Hello world") != std::string::npos);
#else
    REQUIRE(log_buffer.empty());
#endif
}

TEST_CASE("LOG_WARN writes payload (if enabled)")
{
    clear_log_buffer();
    log_init(test_log_output);

    LOG_WARN("Warning");

#if LOG_ENABLE && (LOG_LEVEL >= LOG_LEVEL_WARN)
    REQUIRE(log_buffer.find("Warning") != std::string::npos);
#else
    REQUIRE(log_buffer.empty());
#endif
}

TEST_CASE("LOG_ERROR writes payload (if enabled)")
{
    clear_log_buffer();
    log_init(test_log_output);

    LOG_ERROR("Error occurred");

#if LOG_ENABLE && (LOG_LEVEL >= LOG_LEVEL_ERROR)
    REQUIRE(log_buffer.find("Error occurred") != std::string::npos);
#else
    REQUIRE(log_buffer.empty());
#endif
}

TEST_CASE("Multiple log calls are written in order (if enabled)")
{
    clear_log_buffer();
    log_init(test_log_output);

    LOG_INFO("A");
    LOG_WARN("B");
    LOG_ERROR("C");

#if LOG_ENABLE && (LOG_LEVEL >= LOG_LEVEL_INFO)
    // debug-config: all three present, in order
    REQUIRE(log_buffer.find("A") < log_buffer.find("B"));
    REQUIRE(log_buffer.find("B") < log_buffer.find("C"));
#elif LOG_ENABLE && (LOG_LEVEL >= LOG_LEVEL_ERROR)
    // release-config: only error exists
    REQUIRE(log_buffer.find("A") == std::string::npos);
    REQUIRE(log_buffer.find("B") == std::string::npos);
    REQUIRE(log_buffer.find("C") != std::string::npos);
#else
    // disabled-config: do nothing
    REQUIRE(log_buffer.empty());
#endif
}

TEST_CASE("LOG_DEBUG respects compile-time LOG_LEVEL")
{
    clear_log_buffer();
    log_init(test_log_output);

    LOG_DEBUG("Debug message");

#if LOG_ENABLE && (LOG_LEVEL >= LOG_LEVEL_DEBUG)
    REQUIRE(log_buffer.find("Debug message") != std::string::npos);
#else
    REQUIRE(log_buffer.empty());
#endif
}

TEST_CASE("log_init(NULL) disables logging")
{
    clear_log_buffer();
    log_init(nullptr);

    LOG_ERROR("Should not appear");

    REQUIRE(log_buffer.empty());
}

TEST_CASE("LOG_ASSERT(true) does nothing")
{
    clear_log_buffer();
    log_init(test_log_output);

    LOG_ASSERT(1 == 1);

    SUCCEED();
}

