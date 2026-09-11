cmake_minimum_required(VERSION 3.14)
project(embedded_matti_utils_test LANGUAGES C CXX)

# ESSENTIEEL voor LSP
set(CMAKE_EXPORT_COMPILE_COMMANDS ON)

# Taalstandaarden
set(CMAKE_C_STANDARD 11)
set(CMAKE_C_STANDARD_REQUIRED ON)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# Default build type
if(NOT CMAKE_BUILD_TYPE)
    set(CMAKE_BUILD_TYPE Debug CACHE STRING "" FORCE)
endif()

message(STATUS "Build type: ${CMAKE_BUILD_TYPE}")

# Catch2
include(FetchContent)
FetchContent_Declare(
    Catch2
    GIT_REPOSITORY https://github.com/catchorg/Catch2.git
    GIT_TAG v3.4.0
)
FetchContent_MakeAvailable(Catch2)

# Always enable coverage
if(CMAKE_C_COMPILER_ID MATCHES "GNU|Clang")
    add_compile_options(--coverage -O0 -g)
    add_link_options(--coverage)
else()
    message(FATAL_ERROR "Coverage requires GCC or Clang")
endif()

# Library
add_library(matti_utils STATIC
    src/utils_math.c
    src/utils_ringbuffer.c
    src/utils_timer.c
    src/utils_log.c
    src/utils_crc.c
    src/utils_memory.c
    src/utils_misc.c
)

target_include_directories(matti_utils
    PUBLIC
        ${PROJECT_SOURCE_DIR}/include
)

target_compile_options(matti_utils
    PRIVATE
        $<$<CONFIG:Debug>:-g -O0 -Wall -Wextra>
)

# Tests (non-logging)
add_executable(test_matti_utils
    tests/test_utils_math.cpp
    tests/test_utils_ringbuffer.cpp
    tests/test_utils_timer.cpp
    tests/test_utils_memory.cpp
    tests/test_utils_misc.cpp
)

target_link_libraries(test_matti_utils
    PRIVATE
        matti_utils
        Catch2::Catch2WithMain
)

# Tests (logging – compile-time configs)

# ---- Debug logging (alles aan) ----
add_executable(test_utils_log_debug
    tests/test_utils_log.cpp
)

target_link_libraries(test_utils_log_debug
    PRIVATE
        matti_utils
        Catch2::Catch2WithMain
)

target_compile_definitions(test_utils_log_debug
    PRIVATE
        LOG_ENABLE=1
        LOG_LEVEL=LOG_LEVEL_DEBUG
        LOG_ASSERT_ENABLE=1
)

# ---- Release logging (debug uit) ----
add_executable(test_utils_log_release
    tests/test_utils_log.cpp
)

target_link_libraries(test_utils_log_release
    PRIVATE
        matti_utils
        Catch2::Catch2WithMain
)

target_compile_definitions(test_utils_log_release
    PRIVATE
        LOG_ENABLE=1
        LOG_LEVEL=LOG_LEVEL_ERROR
        LOG_ASSERT_ENABLE=0
)

# ---- Logging volledig uit ----
add_executable(test_utils_log_disabled
    tests/test_utils_log.cpp
)

target_link_libraries(test_utils_log_disabled
    PRIVATE
        matti_utils
        Catch2::Catch2WithMain
)

target_compile_definitions(test_utils_log_disabled
    PRIVATE
        LOG_ENABLE=0
)

# CTest integration
enable_testing()
include(Catch)

catch_discover_tests(test_matti_utils)
catch_discover_tests(test_utils_log_debug)
catch_discover_tests(test_utils_log_release)
catch_discover_tests(test_utils_log_disabled)

# coverage
find_program(GCOVR_EXECUTABLE gcovr REQUIRED)

set(COVERAGE_DIR "${CMAKE_BINARY_DIR}/coverage")

add_custom_target(coverage
    COMMAND ${CMAKE_COMMAND} -E remove_directory
            "${COVERAGE_DIR}"

    COMMAND ${CMAKE_COMMAND} -E make_directory
            "${COVERAGE_DIR}"

    COMMAND ${CMAKE_CTEST_COMMAND}
            --output-on-failure

    COMMAND ${GCOVR_EXECUTABLE}
            --root "${CMAKE_SOURCE_DIR}"
            --object-directory "${CMAKE_BINARY_DIR}"
            --filter "${CMAKE_SOURCE_DIR}/src/"
            --exclude "${CMAKE_SOURCE_DIR}/tests/"
            --html-details "${COVERAGE_DIR}/index.html"

    DEPENDS
        test_matti_utils
        test_utils_log_debug
        test_utils_log_release
        test_utils_log_disabled

    WORKING_DIRECTORY "${CMAKE_BINARY_DIR}"

    COMMENT "Running tests and generating a fresh HTML coverage report"
    VERBATIM
)
