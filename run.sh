#!/usr/bin/env bash
set -euo pipefail

# Always run relative to the script location (repo root)
SCRIPT_DIR="$(cd "$(dirname "${BASH_SOURCE[0]}")" && pwd)"
cd "$SCRIPT_DIR"

echo "[1/6] Remove old build directory..."
rm -rf build

echo "[2/6] Create build directory..."
mkdir -p build

echo "[3/6] Enter build directory..."
cd build

echo "[4/6] Configure with CMake toolchain..."
cmake .. -DCMAKE_TOOLCHAIN_FILE=../cmake_config.cmake

echo "[5/6] Build..."
make -j"$(nproc)"

echo "[6/6] Run..."
BIN="./robotHRI"
if [[ ! -x "$BIN" ]]; then
  echo "[ERR] Executable not found or not executable: $BIN"
  echo "      Check build output and target name."
  exit 1
fi

# (Optional) run with sudo if needed for EtherCAT raw socket access
# Use: USE_SUDO=1 ./rebuild_and_run.sh
if [[ "${USE_SUDO:-0}" == "1" ]]; then
  exec sudo -E "$BIN"
else
  exec "$BIN"
fi
