---
name: project-scaffold
description: Scaffold of a Hello World project (C++) з README і .gitignore.
---

## When to use
Repository has no `hello` sources yet (called by /create-project).

## Inputs
- мова: C++; назва: `hello`
- README: Шпаковський Максим Іванович, КІ-408, варіант 25

## Outputs
- `src/main.cpp`
- `README.md`
- `.gitignore`
- `.gitignore` з рядками: `build/`, `out/`, `.cache/`, `CMakeUserPresets.json`, `*.o`, `*.obj`, `*.exe`

## Verification
1. усі файли з переліку існують
2. `./build/hello (після складання)` друкує `Hello, World!` (якщо потрібне складання – перевірка в build-and-test)
3. повторне застосування не змінює наявні файли

## Example
Input: language C++, name hello → Output: files listed above.

## Failure scenario
`.gitignore` missing build directory – artifacts get committed; add the lines above.
