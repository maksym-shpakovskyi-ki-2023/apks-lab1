---
name: build-and-test
description: Build system and unit test (CMake, GoogleTest / CTest), тест BasicAddition.
---

## When to use
After project-scaffold (called by /create-build).

## Inputs
Каркас проєкту від `project-scaffold`.

## Outputs
- `CMakeLists.txt` (cmake_minimum_required 3.21, C++20): статична бібліотека `calc` (src/calc.cpp, include/),
  виконуваний файл `hello`, що лінкується з `calc`; тести вмикаються опцією `HELLO_BUILD_TESTS` (ON за замовчуванням).
- GoogleTest підключається через `FetchContent` з `GIT_REPOSITORY https://github.com/google/googletest.git`, `GIT_TAG v1.15.2`;
  на Windows обов'язково `set(gtest_force_shared_crt ON CACHE BOOL "" FORCE)`.
- `tests/calc_test.cpp`: `TEST(Calculator, BasicAddition)` (`calc::add(2, 3) == 5`) і `TEST(Calculator, NegativeNumbers)`;
  реєстрація через `gtest_discover_tests(calc_tests)`.
- `CMakePresets.json`: configurePreset `ci` (binaryDir `build`, CMAKE_BUILD_TYPE Release), buildPreset і testPreset `ci`
  (`configuration: Release`, `output.outputOnFailure: true`).
- `ci.sh` / `ci.cmd`: `cmake --preset ci` → `cmake --build --preset ci` → `ctest --preset ci`.
- Скрипт перевірки `cmake -P cmake/check.cmake`: нічого не змінює; FAIL, якщо бракує файлів проєкту/агента, рядків `build/`, `out/` у `.gitignore`, однієї з трьох ОС у `ci.yml` або якщо `ci.yml` містить власні команди складання; друкує PASS/FAIL на кожен пункт.

## Verification
1. `ci.sh` (Windows: `ci.cmd`) завершується з кодом 0
2. є виконуваний файл: build/hello (Windows: build\Release\hello.exe)
3. тест `Calculator.BasicAddition` – passed
4. `build/` ігнорується Git

## Example
Run build script → tests pass, hello binary is produced.

## Failure scenario
Build fails because a dependency is not downloaded – show the error and retry, do not remove tests.
