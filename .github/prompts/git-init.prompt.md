---
mode: agent
description: Check Git repo and .gitignore.
---
# /git-init

**Preconditions:** немає.

**Steps:**
1. Якщо `.git` немає – `git init -b develop`, інакше нічого не змінювати.
2. Доповнити `.gitignore` рядками: `build/`, `out/`, `.cache/`, `CMakeUserPresets.json`, `*.o`, `*.obj`, `*.exe`.
3. Показати `git status --short --branch`.

**Files:** `.gitignore`.

**Verify:** git status без помилок, .gitignore повний.

**On error:** репозиторій недоступний – зупинка.

Idempotent: safe to re-run.
