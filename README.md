# Unity tests with GCC-style failure output

[![Unit tests](https://github.com/0xemgy/unity-gcc-diagnostics/actions/workflows/tests.yml/badge.svg)](https://github.com/0xemgy/unity-gcc-diagnostics/actions/workflows/tests.yml)

A small C project tested with [Unity](https://github.com/ThrowTheSwitch/Unity) 2.7.2. Failed assertions print as GCC diagnostics, so VS Code's CMake Tools lists them in the **Problems** view. It needs no tasks, problem matchers or settings.

```
test/test_clamp.c:14:1: error: test_clamp_below_range:FAIL: Expected 1 Was 0
```

## Layout

| Path | Purpose |
|---|---|
| `src/` | Code under test |
| `test/test_*.c` | Unit tests, one executable each |
| `test/CMakeLists.txt` | `add_unity_test()` helper and the run-tests build step |
| `test/support/unity_config.h` | Project-wide Unity configuration |
| `test/support/unity_gcc_output.c` | Output filter that rewrites FAIL lines |
| `unity/Unity/` | Unity, unmodified, as a git submodule |

## Build and test

Unity is a git submodule. Clone with `git clone --recursive`, or run this in an existing clone:

```sh
git submodule update --init
```

Then:

```sh
cmake -S . -B build -G Ninja
cmake --build build     # builds and runs all tests
ctest --test-dir build  # runs the tests again on their own
```

In VS Code, run **CMake: Build**. Failed assertions show up in **Problems**, and clicking one opens the assertion line.

## How it works

- **Config header:** the top-level `CMakeLists.txt` defines `UNITY_INCLUDE_CONFIG_H` on the Unity library. Unity itself and every test target then include `test/support/unity_config.h`.
- **Output filter:** that header points Unity's `UNITY_OUTPUT_CHAR` hook at `UnityGccOutputChar()`. The function passes all output through unchanged, except for one rewrite of FAIL lines:
  `file:line:test:FAIL…` becomes `file:line:1: error: test:FAIL…`.
  Unity reports no column, so the column is always 1. PASS lines, IGNORE lines and the summary stay as Unity prints them.
- **Tests run during the build:** CMake Tools only reads diagnostics from build output. So the last build step runs `ctest --output-on-failure`, which runs every test even after a failure and prints the output of each failing test.
  - A failing test fails the build, and it runs again on the next build until it passes.

## Adding a test

Add a `test/test_<name>.c` with a `main()` that calls `UNITY_BEGIN()`, `RUN_TEST(...)` and `UNITY_END()`. Then register it in `test/CMakeLists.txt`:

```cmake
add_unity_test(test_<name> test_<name>.c)
```

## Options

| CMake option | Default | Effect |
|---|---|---|
| `UNIT_TEST_GCC_DIAGNOSTICS` | `ON` | Rewrite FAIL lines as GCC diagnostics. `OFF` restores Unity's plain output. |
| `UNIT_TEST_RUN_ON_BUILD` | `ON` | Run all tests as part of the build. |

For CI, you may want `-DUNIT_TEST_RUN_ON_BUILD=OFF` so the build and `ctest` stay separate steps. If CI parses results with Unity's `auto/unity_test_summary.*` scripts, also set `-DUNIT_TEST_GCC_DIAGNOSTICS=OFF`, because those scripts expect Unity's plain FAIL line format.
