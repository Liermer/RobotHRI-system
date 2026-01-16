#!/usr/bin/env bash
# =============================================================================
# FASTBUILD 使用说明（fastbuild.sh）
# =============================================================================
#
# 1) fastbuild.sh 是干什么的？
# --------------------------
# fastbuild.sh 是一个“增量编译”脚本：
# - 默认不删除 build/ 目录，从而利用 CMake 的增量构建机制（只重编你改动影响到的部分）
# - 只有在你明确指定时才会 clean 或重新 configure
# - 支持并行编译（默认使用 nproc）
# - 支持只编某一个 target（避免全工程构建）
#
# 适用场景：
# - 你只改了少量 .c/.cpp 文件，希望尽快编译并运行
# - 你不想每次都 rm -rf build 导致全量重编译
#
#
# 2) 放置位置与权限
# ----------------
# 把 fastbuild.sh 放到仓库根目录（和 totalbuild.sh 同级）：
#   repo_root/
#     fastbuild.sh
#     totalbuild.sh
#     CMakeLists.txt
#     cmake_config.cmake
#     build/    (首次运行会自动创建)
#
# 首次使用请给执行权限：
#   chmod +x fastbuild.sh
#
#
# 3) 最常用的命令
# --------------
# (1) 默认：最快的增量编译（推荐日常使用）
#   ./fastbuild.sh
#
# (2) 指定并行编译线程数（例如 16 线程）
#   ./fastbuild.sh --jobs 16
# 或
#   ./fastbuild.sh -j 16
#
# (3) 只编译一个 target（例如可执行文件/库名）
#   ./fastbuild.sh --target <target_name>
#
# target_name 是 CMake 里的目标名（add_executable/add_library 的名字）。
# 如果不知道有哪些 target，可用：
#   cmake --build build --target help
#
#
# 4) 什么时候要 --reconfigure？
# ----------------------------
# 默认情况下，脚本会跳过 cmake 配置阶段（只要 build/CMakeCache.txt 存在）。
#
# 需要 --reconfigure 的典型情况：
# - 你修改了 cmake_config.cmake（toolchain）
# - 你新增/删除了源码文件并且 CMakeLists.txt 发生变化
# - 你改了依赖/路径/编译选项，导致 CMake 需要重新探测
# - 你怀疑 build 配置缓存“脏了”
#
# 命令：
#   ./fastbuild.sh --reconfigure
#
#
# 5) 什么时候要 --clean？
# ----------------------
# --clean 会删除整个 build/，等价于“完全重建”，最慢。
#
# 只有在这些情况下才建议用：
# - build 目录状态混乱（例如切换了不兼容的工具链/编译器版本）
# - CMakeCache.txt 或生成文件损坏
# - 你需要确认一个“从零开始”可复现的构建结果
#
# 命令：
#   ./fastbuild.sh --clean
#
#
# 6) 常见问题与排查
# ----------------
# Q1: 我只改了一点点代码，为什么还是很慢？
# A: 常见原因：
# - 你改的是公共头文件（.h），导致很多源文件都要重编
# - 链接阶段很慢（尤其 C++ 大项目）
# - 某些“生成步骤/代码生成”每次都会跑
#
# 排查方法（看是谁在耗时）：
#   cmake --build build -j --verbose
#
# 观察输出：
# - 如果大量 .o 都在重编：多数是头文件触发全量编译
# - 如果最后一步链接命令耗时很久：考虑更快的链接器（lld/mold）
# - 如果每次都有自定义命令在跑：检查 add_custom_command/add_custom_target
#
# Q2: fastbuild.sh 和 totalbuild.sh 的区别是什么？
# A:
# - totalbuild.sh：每次 rm -rf build → 全量编译（慢但“干净”）
# - fastbuild.sh：默认保留 build → 增量编译（快，日常推荐）
#
# Q3: 我改了 CMakeLists.txt 但没生效？
# A: 你需要重新配置：
#   ./fastbuild.sh --reconfigure
# 或者最保险：
#   ./fastbuild.sh --clean
#
#
# 7) 推荐的使用习惯（简明版）
# --------------------------
# - 日常改代码：
#     ./fastbuild.sh
# - 改了 CMake/toolchain：
#     ./fastbuild.sh --reconfigure
# - 真的构建出问题/大切换：
#     ./fastbuild.sh --clean
#
# （可选）只想跑某个可执行程序：
#     ./fastbuild.sh --target <target>
#
#
# 8) 文件依赖说明
# --------------
# fastbuild.sh 默认使用：
# - build/ 作为构建目录
# - cmake_config.cmake 作为 toolchain 文件（路径固定为 repo_root/cmake_config.cmake）
#
# 如果你的工程 toolchain 文件不叫这个名字，需要在脚本里修改：
#   TOOLCHAIN_FILE="${SCRIPT_DIR}/cmake_config.cmake"
#
# =============================================================================

set -euo pipefail

SCRIPT_DIR="$(cd "$(dirname "${BASH_SOURCE[0]}")" && pwd)"
cd "$SCRIPT_DIR"

BUILD_DIR="${SCRIPT_DIR}/build"
TOOLCHAIN_FILE="${SCRIPT_DIR}/cmake_config.cmake"

CLEAN=0
RECONF=0
TARGET=""
JOBS="$(nproc)"

usage() {
  echo "Usage:"
  echo "  $0 [--clean] [--reconfigure] [--target <name>] [--jobs <N>]"
}

while [[ $# -gt 0 ]]; do
  case "$1" in
    --clean)
      CLEAN=1
      shift
      ;;
    --reconfigure)
      RECONF=1
      shift
      ;;
    --target)
      TARGET="${2:-}"
      [[ -n "$TARGET" ]] || { echo "[ERR] --target needs a name"; usage; exit 2; }
      shift 2
      ;;
    --jobs|-j)
      JOBS="${2:-}"
      [[ -n "$JOBS" ]] || { echo "[ERR] --jobs needs a number"; usage; exit 2; }
      shift 2
      ;;
    -h|--help)
      usage
      exit 0
      ;;
    *)
      echo "[ERR] Unknown arg: $1"
      usage
      exit 2
      ;;
  esac
done

if [[ "$CLEAN" -eq 1 ]]; then
  echo "[1/6] Clean build directory..."
  rm -rf "$BUILD_DIR"
fi

echo "[2/6] Ensure build directory..."
mkdir -p "$BUILD_DIR"

NEED_CONFIG=0
if [[ ! -f "$BUILD_DIR/CMakeCache.txt" ]]; then
  NEED_CONFIG=1
fi
if [[ "$RECONF" -eq 1 ]]; then
  NEED_CONFIG=1
fi

if [[ "$NEED_CONFIG" -eq 1 ]]; then
  echo "[3/6] Configure with CMake toolchain..."
  cmake -S "$SCRIPT_DIR" -B "$BUILD_DIR" -DCMAKE_TOOLCHAIN_FILE="$TOOLCHAIN_FILE"
else
  echo "[3/6] Skip configure (incremental build)..."
fi

echo "[4/6] Build..."
if [[ -n "$TARGET" ]]; then
  cmake --build "$BUILD_DIR" --target "$TARGET" -j "$JOBS"
else
  cmake --build "$BUILD_DIR" -j "$JOBS"
fi

echo "[OK] Done."
