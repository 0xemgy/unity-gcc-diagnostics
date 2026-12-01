cmake_minimum_required(VERSION 3.16)
project(unity_demo LANGUAGES C)

option(UNIT_TEST_GCC_DIAGNOSTICS
       "Print Unity assertion failures as GCC-style diagnostics (file:line:col: error: ...)" ON)
option(UNIT_TEST_RUN_ON_BUILD
       "Run every unit test as part of the build, so failures appear in the build output" ON)

# --- Production code ----------------------------------------------------------
add_library(calc STATIC src/calc.c)
target_include_directories(calc PUBLIC src)

# --- Unity (vendored, unmodified) ---------------------------------------------
add_subdirectory(unity/Unity EXCLUDE_FROM_ALL)

# Project-wide Unity configuration: test/support/unity_config.h is used by
# unity.c and by every target that links Unity, so all tests behave the same.
target_compile_definitions(unity PUBLIC
    UNITY_INCLUDE_CONFIG_H
    $<$<BOOL:${UNIT_TEST_GCC_DIAGNOSTICS}>:UNIT_TEST_GCC_DIAGNOSTICS>)
target_include_directories(unity PUBLIC $<BUILD_INTERFACE:${CMAKE_CURRENT_SOURCE_DIR}/test/support>)
target_sources(unity PRIVATE ${CMAKE_CURRENT_SOURCE_DIR}/test/support/unity_gcc_output.c)

# --- Tests --------------------------------------------------------------------
enable_testing()
add_subdirectory(test)
