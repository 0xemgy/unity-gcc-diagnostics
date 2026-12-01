# add_unity_test(<name> <sources>...)
#
# Builds a Unity test executable, links the project-configured Unity library
# and registers the executable with CTest.
function(add_unity_test name)
    add_executable(${name} ${ARGN})
    target_link_libraries(${name} PRIVATE unity calc)
    add_test(NAME ${name} COMMAND ${name})
    set_property(GLOBAL APPEND PROPERTY UNIT_TEST_TARGETS ${name})
endfunction()

add_unity_test(test_calc   test_calc.c)
add_unity_test(test_clamp  test_clamp.c)

# With UNIT_TEST_RUN_ON_BUILD, all tests run through CTest as the last build
# step. The output of failing tests then lands in the build log, where IDEs
# (e.g. VS Code's CMake Tools) parse the GCC-style failure lines into their
# problem lists. CTest runs every test even after a failure, so failures in
# all executables are reported, and a failing test fails the build. The stamp
# file is only written on success, so failing tests run again on the next build.
if(UNIT_TEST_RUN_ON_BUILD)
    get_property(unit_test_targets GLOBAL PROPERTY UNIT_TEST_TARGETS)
    set(stamp ${CMAKE_CURRENT_BINARY_DIR}/unit_tests.passed)
    add_custom_command(
        OUTPUT  ${stamp}
        COMMAND ${CMAKE_CTEST_COMMAND} --output-on-failure -C $<CONFIG>
        COMMAND ${CMAKE_COMMAND} -E touch ${stamp}
        DEPENDS ${unit_test_targets}
        WORKING_DIRECTORY ${CMAKE_BINARY_DIR}
        COMMENT "Running unit tests"
        VERBATIM)
    add_custom_target(run_unit_tests ALL DEPENDS ${stamp})
endif()
