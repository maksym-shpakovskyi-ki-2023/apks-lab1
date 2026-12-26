# Використання

## Агент
- Copilot Chat → агент `build-engineer` → `/init` – повний сценарій;
- `/check` – лише перевірка (нічого не змінює).

## Локальна перевірка
```
./ci.sh   (Windows: ci.cmd)
cmake -P cmake/check.cmake
git status --ignored --short
```

## Запуск програми
build/hello (Windows: build\Release\hello.exe)

[Після виконання /init замінити цей розділ точними командами й виводом, які були використані.]
