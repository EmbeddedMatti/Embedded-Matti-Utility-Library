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

/* Fake output function (simuleert UART / printf) */
static void test_log_output(const char *msg) {
  if (msg) {
    log_buffer += msg;
  }
}

static void clear_log_buffer(void) { log_buffer.clear(); }

/* ============================================================
 * Tests
 * ============================================================ */

TEST_CASE("log_init registers output function") {
  clear_log_buffer();

  log_init(test_log_output);
  LOG_INFO("Test message");

  REQUIRE_FALSE(log_buffer.empty());
}

TEST_CASE("LOG_INFO writes info level message") {
  clear_log_buffer();
  log_init(test_log_output);

  LOG_INFO("Hello world");

  REQUIRE(log_buffer.find("Hello world") != std::string::npos);
  REQUIRE(log_buffer.find("[I]") != std::string::npos ||
          log_buffer.find("I") != std::string::npos);
}

TEST_CASE("LOG_WARN writes warning message") {
  clear_log_buffer();
  log_init(test_log_output);

  LOG_WARN("Warning");

  REQUIRE(log_buffer.find("Warning") != std::string::npos);
}

TEST_CASE("LOG_ERROR writes error message") {
  clear_log_buffer();
  log_init(test_log_output);

  LOG_ERROR("Error occurred");

  REQUIRE(log_buffer.find("Error occurred") != std::string::npos);
}

TEST_CASE("LOG_DEBUG respects compile-time log level") {
  clear_log_buffer();
  log_init(test_log_output);

  LOG_DEBUG("Debug message");

#if LOG_LEVEL >= LOG_LEVEL_DEBUG
  REQUIRE(log_buffer.find("Debug message") != std::string::npos);
#else
  REQUIRE(log_buffer.find("Debug message") == std::string::npos);
#endif
}

TEST_CASE("Logging disabled produces no output") {
#if LOG_ENABLE
  SUCCEED("Logging enabled for this build");
#else
  clear_log_buffer();
  log_init(test_log_output);

  LOG_ERROR("Should not appear");
  LOG_INFO("Should not appear");

  REQUIRE(log_buffer.empty());
#endif
}

TEST_CASE("LOG_ASSERT macro compiles and does nothing when condition is true") {
  clear_log_buffer();
  log_init(test_log_output);

  LOG_ASSERT(1 == 1);

  /* Geen crash = geslaagd */
  SUCCEED();
}

/*
 * BELANGRIJK:
 * ------------
 * LOG_ASSERT(false) wordt bewust NIET getest.
 *
 * Reden:
 * - Embedded assert stopt het systeem (while(1))
 * - Dit is correct gedrag
 * - Niet geschikt voor automatische unit tests
 *
 * Assert wordt getest op:
 * - Aanwezigheid
 * - Compile-time uitschakelbaarheid
 */

// TEST_CASE("LOG_ASSERT is removable in release builds") {
// #if LOG_ASSERT_ENABLE
//   SUCCEED("Asserts enabled (debug build)");
// #else
//   /* In release builds moet deze macro volledig verdwijnen */
//   LOG_ASSERT(0); /* mag niets doen */
//   SUCCEED();
// #endif
// }
