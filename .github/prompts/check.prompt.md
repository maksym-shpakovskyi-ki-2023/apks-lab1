---
mode: agent
description: Read-only verification.
---
# /check

**Preconditions:** проєкт створено попередніми командами.

**Steps:**
1. Перевірити наявність manifest, 3 skills, 6 commands.
2. Виконати `cmake -P cmake/check.cmake`.
3. Виконати `ci.sh` / `ci.cmd`: тест BasicAddition passed, файл hello створено.
4. `git status --ignored --short`: `build/` ігнорується.

**Files:** нічого не змінює.

**Verify:** усі пункти PASS.

**On error:** перелік пунктів FAIL і ненульовий результат.

Idempotent: safe to re-run.
