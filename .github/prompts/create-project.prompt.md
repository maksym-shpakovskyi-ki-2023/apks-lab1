---
mode: agent
description: Create project via project-scaffold.
---
# /create-project

**Preconditions:** успішно виконана попередня команда сценарію.

**Steps:**
1. Застосувати skill `project-scaffold` (мова C++, назва hello).

**Files:** `src/main.cpp`, `README.md`, `.gitignore`.

**Verify:** перевірки skill project-scaffold.

**On error:** назвати відсутній файл і зупинитися.

Idempotent: safe to re-run.
