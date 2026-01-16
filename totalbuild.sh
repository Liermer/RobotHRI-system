#!/usr/bin/env bash
set -euo pipefail

# Always run relative to the script location (repo root)
SCRIPT_DIR="$(cd "$(dirname "${BASH_SOURCE[0]}")" && pwd)"
cd "$SCRIPT_DIR"

echo "[1/5] Remove old build directory..."
rm -rf build

echo "[2/5] Create build directory..."
mkdir -p build

echo "[3/5] Enter build directory..."
cd build

echo "[4/5] Configure with CMake toolchain..."
cmake .. -DCMAKE_TOOLCHAIN_FILE=../cmake_config.cmake

echo "[5/5] Build..."
make -j"$(nproc)"

echo "[OK] Done."
