@echo off
setlocal

cmake --preset ci || exit /b 1
cmake --build --preset ci || exit /b 1
ctest --preset ci || exit /b 1
