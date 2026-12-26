---
name: github-actions
description: CI workflow with OS matrix; workflow запускає лише скрипти збірки.
---

## When to use
Після того як `ci.sh` і `ci.cmd` працюють локально.

## Inputs
Робочі скрипти збірки.

## Outputs
`.github/workflows/ci.yml`:
- `on`: push і pull_request у `develop`, `master`;
- одна job `build-test`, `strategy.matrix.os: [ubuntu-latest, windows-latest, macos-latest]`, `fail-fast: false`;
- кроки: `actions/checkout@v4`; середовище – вбудовані CMake і компілятор раннерів (додаткових дій не потрібно); запуск `bash ./ci.sh` (Linux/macOS) або `.\ci.cmd` (Windows) за умовою `runner.os`;
- `actions/upload-artifact@v4` з виконуваним файлом hello; `permissions: contents: read`; без секретів.

## Verification
1. YAML коректний
2. є всі три ОС
3. немає власних команд складання – лише виклик скриптів
4. у GitHub Actions усі job зелені

## Example
Push → 3 green jobs, artifact hello per OS.

## Failure scenario
YAML indentation error – workflow is ignored by GitHub.
