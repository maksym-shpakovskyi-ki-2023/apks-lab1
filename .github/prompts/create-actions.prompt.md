---
mode: agent
description: Create CI workflow.
---
# /create-actions

**Preconditions:** успішно виконана попередня команда сценарію.

**Steps:**
1. Застосувати skill `github-actions`.

**Files:** `.github/workflows/ci.yml`.

**Verify:** перевірки 1–3 skill github-actions.

**On error:** вказати рядок YAML з помилкою.

Idempotent: safe to re-run.
