#!/usr/bin/env bash
set -e

cmake --preset ci
cmake --build --preset ci
ctest --preset ci
