/*
 * Project-wide Unity configuration.
 *
 * Unity includes this header from unity.h / unity.c because the build defines
 * UNITY_INCLUDE_CONFIG_H for the Unity library and every target linking it
 * (see the top-level CMakeLists.txt).
 */
#ifndef UNITY_CONFIG_H
#define UNITY_CONFIG_H

/*
 * GCC-style failure diagnostics.
 *
 * Unity's default result line for a failed assertion is
 *
 *     path/to/test_file.c:42:test_name:FAIL: Expected 1 Was 0
 *
 * which no compiler problem matcher understands. When
 * UNIT_TEST_GCC_DIAGNOSTICS is defined, Unity's character output is routed
 * through UnityGccOutputChar(), which rewrites only those FAIL lines into
 *
 *     path/to/test_file.c:42:1: error: test_name:FAIL: Expected 1 Was 0
 *
 * All other output (PASS/IGNORE lines, summaries) is passed through unchanged.
 */
void UnityGccOutputChar(int c);

#ifdef UNIT_TEST_GCC_DIAGNOSTICS
#define UNITY_OUTPUT_CHAR(c) UnityGccOutputChar(c)
#endif

#endif /* UNITY_CONFIG_H */
