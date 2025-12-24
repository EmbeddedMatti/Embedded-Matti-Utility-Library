cmake_minimum_required(VERSION 3.14)  # Catch2 heeft 3.14+ nodig
project(embedded_matti_utils_test)

# Set default build type to Debug if not specified
if(NOT CMAKE_BUILD_TYPE)
    set(CMAKE_BUILD_TYPE Debug CACHE STRING "Choose the type of build" FORCE)
    set_property(CACHE CMAKE_BUILD_TYPE PROPERTY STRINGS "Debug" "Release" "MinSizeRel" "RelWithDebInfo")
endif()

# Compiler-specific debug flags
if(CMAKE_C_COMPILER_ID MATCHES "GNU|Clang")
    set(CMAKE_C_FLAGS_DEBUG "${CMAKE_C_FLAGS_DEBUG} -g -O0 -Wall -Wextra")
    set(CMAKE_CXX_FLAGS_DEBUG "${CMAKE_CXX_FLAGS_DEBUG} -g -O0 -Wall -Wextra")
endif()

message(STATUS "Build type: ${CMAKE_BUILD_TYPE}")

# Catch2 downloaden en includeren (FetchContent methode)
include(FetchContent)
FetchContent_Declare(
  Catch2
  GIT_REPOSITORY https://github.com/catchorg/Catch2.git
  GIT_TAG        v3.4.0  # Gebruik stabiele versie
)

FetchContent_MakeAvailable(Catch2)

# Je eigen library
add_library(matti_utils STATIC
    src/utils_math.c
    src/utils_ringbuffer.c
    src/utils_timer.c
    src/utils_log.c
    src/utils_crc.c
    src/utils_memory.c
    src/utils_misc.c
)

target_include_directories(matti_utils PUBLIC include)

# Test executable
add_executable(test_matti_utils
    tests/test_main.cpp  # Catch2 main
    tests/test_utils_math.cpp
    tests/test_utils_ringbuffer.cpp
    tests/test_utils_timer.cpp
)

# Link met je library en Catch2
target_link_libraries(test_matti_utils
    PRIVATE
        matti_utils
        Catch2::Catch2WithMain
)

# Include directories
target_include_directories(test_matti_utils PRIVATE include)

# Print debug info
message(STATUS "C flags: ${CMAKE_C_FLAGS}")
message(STATUS "C debug flags: ${CMAKE_C_FLAGS_DEBUG}")