---
mode: agent
description: Build config and tests via build-and-test.
---
# /create-build

**Preconditions:** успішно виконана попередня команда сценарію.

**Steps:**
1. Застосувати skill `build-and-test`.
2. Запустити `ci.sh` (Windows: `ci.cmd`).

**Files:** `CMakeLists.txt`, `CMakePresets.json`, `include/calc/calc.hpp`, `src/calc.cpp`, `tests/calc_test.cpp`, `ci.sh`, `ci.cmd`.

**Verify:** скрипт збірки – код 0, BasicAddition passed.

**On error:** показати вивід компілятора/тестів і зупинитися.

Idempotent: safe to re-run.
