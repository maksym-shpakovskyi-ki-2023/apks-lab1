# Copilot instructions

## Repository purpose and current state

This repository currently defines a Copilot custom agent and an ordered scaffold workflow for a C++/CMake/GoogleTest project. The generated C++ files, CMake files, CI workflow, and build scripts are created by the agent workflow; they are not yet present in the initial repository state.

Use `.github/agents/build-engineer.agent.md` and the skill/prompt files under `.github/` as the source of truth for the intended project layout and completion criteria. The user-facing overview is in `README.md`; component responsibilities and orchestration are documented in `docs/architecture.md`, and expected local commands are documented in `docs/usage.md`.

## Build, test, and verification commands

After `/create-project` and `/create-build` have generated the C++ project:

- Windows: `.\ci.cmd`
- Linux/macOS: `./ci.sh`

These scripts must configure CMake, build, and run CTest. The intended preset sequence is:

```powershell
cmake --preset ci
cmake --build --preset ci
ctest --preset ci
```

Run one test by name from the configured build:

```powershell
ctest --preset ci -R "Calculator.BasicAddition" --output-on-failure
```

Run the repository-wide read-only project check:

```powershell
cmake -P cmake/check.cmake
```

The check script must not modify files. It verifies required agent and project files, `build/` and `out/` in `.gitignore`, the three-OS CI matrix, and that `.github/workflows/ci.yml` invokes only `ci.sh` or `ci.cmd` rather than embedding build commands.

There is no separate lint configuration or lint command in the repository specification.

The expected hello executable is `build\Release\hello.exe` on Windows and `build/hello` on Linux/macOS.

## Architecture

The implementation is organized as a Copilot workflow, not as an application framework:

- `.github/agents/build-engineer.agent.md` defines the agent role, allowed scope, forbidden actions, and done criteria.
- `.github/prompts/*.prompt.md` define slash commands such as `/git-init`, `/create-project`, `/create-build`, `/create-actions`, and `/check`.
- `/init` in `.github/prompts/init.prompt.md` runs those commands in order and stops on the first failure.
- `.github/skills/*.SKILL.md` contain the concrete outputs and verification rules for each scaffold stage.
- The generated C++ project uses a static `calc` library (`include/calc/calc.hpp`, `src/calc.cpp`) and a `hello` executable (`src/main.cpp`). `hello` links to `calc`.

The workflow stages exchange state through the filesystem: later stages require and validate artifacts produced by earlier stages. `/check` is read-only and can be rerun safely.

## Generated project conventions

- CMake uses C++20 and `cmake_minimum_required(VERSION 3.21)`.
- Tests are enabled by `HELLO_BUILD_TESTS`, defaulting to `ON`.
- GoogleTest is obtained with `FetchContent` at tag `v1.15.2`; on Windows set `gtest_force_shared_crt ON`.
- `CMakePresets.json` defines configure, build, and test presets named `ci`; the build type is `Release`, and test failure output is enabled.
- Register tests with `gtest_discover_tests(calc_tests)`.
- `calc::add(int, int)` is the public library API. `main()` prints `Hello, World!`.
- `ci.cmd` and `ci.sh` must stop on the first failed command and perform only configure, build, and test.
- `.github/workflows/ci.yml` uses one `build-test` job with `ubuntu-latest`, `windows-latest`, and `macos-latest`, `fail-fast: false`, and runner-specific invocation of `ci.sh` or `ci.cmd`. It must not duplicate build/test commands.
- Generated binaries and CMake directories are excluded by Git; keep `build/`, `out/`, `.cache/`, `CMakeUserPresets.json`, `*.o`, `*.obj`, and `*.exe` ignored.

## Editing conventions

- Read a relevant file before changing it, and follow the stage skill that owns the change.
- Use repository-relative paths with `/` separators in instructions and configuration.
- Keep changes within the scope defined by `build-engineer.agent.md`. Do not add build commands to CI YAML outside the OS-specific script entry points.
- Do not commit secrets or binaries, force-push, rewrite history, or use `git reset --hard`.
- Preserve idempotency: rerunning project-scaffold or build-scaffold steps must not overwrite an already valid result.
- On build or test failure, report the failing command and its output and stop the orchestration at that point.
