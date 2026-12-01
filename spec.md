# Task: Configure Unity Test Output for VS Code Problems View

## Objective

Configure the Unity (ThrowTheSwitch) unit test framework to produce compiler-style diagnostics that VS Code automatically recognizes and displays in the Problems view.

I want to achieve this without introducing custom VS Code tasks or custom problem matchers.

## Requirements

1. **Investigate Unity's existing output format support first.**
   - Inspect the Unity version used in this project.
   - Investigate its existing IDE-specific output implementations and configuration defines (e.g. IAR, Eclipse).
   - Determine whether an existing output format can be reused or adapted to produce GCC-compatible diagnostics.
   - Prefer Unity's existing configuration mechanisms over modifying its core implementation.

2. **GCC-compatible output**

   The output should follow the conventional GCC diagnostic format:

   `path/to/test_file.c:42:1: error: Expected 1 Was 0`

   Requirements:
   - Correct source file path.
   - Correct line number.
   - Valid column number (use 1 if Unity does not provide column information).
   - `error` severity for failed assertions.
   - A useful failure message.

   Ensure that the output works with VS Code's cmake tools extension built-in GCC problem matcher.

3. **VS Code integration**
   - Do not anything configuration to the project's `.vscode/settings.json`.
   - Do not add custom entries to `.vscode/tasks.json`.
   - Do not introduce custom problem matchers.
   - Do not require users to install additional VS Code extensions.
  

4. **Build integration**
   - Make any necessary Unity configuration changes in the appropriate project configuration header or source.
   - Ensure the configuration applies consistently to all unit test targets.
   - Avoid modifying vendored Unity files unless there is no reasonable alternative.
   - Keep the solution portable across compilers and independent of VS Code where possible.

## Quality requirements

- Keep the implementation minimal and maintainable.
- Preserve the normal Unity test output as much as reasonably possible.
- Ensure multiple test failures are reported individually.
- Ensure paths are correctly resolved by VS Code, including relative paths.
- Do not break existing test execution, summaries, or CI output.
- Do not introduce unnecessary dependencies or scripts.

## Verification

After implementation:

1. Build and execute the unit tests.
2. Intentionally introduce a failing assertion.
3. Verify that its output matches the expected GCC diagnostic format.
4. Verify that VS Code recognizes the failure in the Problems view and navigates to the correct source line.
5. Verify that normal passing test output and test summaries remain functional.

## Final report

Explain:
- Which Unity output mechanism was used.
- Which configuration defines or files were changed.
- Why the resulting format is GCC-compatible.
- How to verify the integration in VS Code.

Do not assume that an existing Unity IAR/Eclipse output mode is GCC-compatible. Inspect the actual implementation before choosing an approach.