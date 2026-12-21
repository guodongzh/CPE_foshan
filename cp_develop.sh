#!/bin/bash
#===============================================================================
# cp_develop.sh
# 用途：将 CPEMC_APP 下各核心（R5F0~R5F3）编译产物 .appimage.hs_fs
#       拷贝到调试工具（RX_DebugTool）对应的 MU 目录，供 PSCODE/调试使用。
#
# 用法：
#   ./cp_develop.sh                 # 默认拷贝 Release 版本的 R5F0、R5F1
#   ./cp_develop.sh Debug           # 拷贝 Debug 版本
#   ./cp_develop.sh Release all     # 拷贝 Release 版本的全部核心（R5F0~R5F3）
#
# 参数：
#   $1 : 编译模式 Release | Debug，默认 Release
#   $2 : 核心选择 default | all，默认 default（仅 R5F0/R5F1 业务核）
#
# 设计说明：
#   - R5F0（管理核）、R5F1（业务核）为当前产品主运行链路，默认拷贝；
#     R5F2、R5F3 仅保留扩展框架，使用 all 时才拷贝。
#   - 路径统一使用正斜杠，兼容 Git Bash / WSL；Windows 目标盘（E:）在
#     bash 下可直接识别。
#===============================================================================

set -euo pipefail

# ---------- 1. 解析参数 ----------
COMPILER_MODE="${1:-Release}"
CORE_SELECT="${2:-default}"

case "$COMPILER_MODE" in
    Release|Debug) ;;
    *)
        echo "[ERROR] 无效的编译模式: $COMPILER_MODE"
        echo "        可选值: Release | Debug"
        exit 1
        ;;
esac

# ---------- 2. 配置源/目标路径 ----------
# 源根目录（相对脚本所在位置，保证任意工作目录下执行均有效）
SRC_ROOT="$(cd "$(dirname "$0")" && pwd)/CPEMC_APP"

# 目标目录：调试工具 MU 挂载路径
DEST_DIR="E:/Tools/RXHK_Tools/RX_DebugTool/Debug_tool-6151/H0019/MU_1/MU_dong_260717/statcom-lite"

# ---------- 3. 选择需要拷贝的核心 ----------
if [ "$CORE_SELECT" = "all" ]; then
    CORES=(R5F0 R5F1 R5F2 R5F3)
else
    CORES=(R5F0 R5F1)
fi

# ---------- 4. 准备目标目录 ----------
if ! mkdir -p "$DEST_DIR"; then
    echo "[ERROR] 无法创建目标目录: $DEST_DIR"
    exit 1
fi

echo "================================================================"
echo " 编译模式    : $COMPILER_MODE"
echo " 拷贝核心    : ${CORES[*]}"
echo " 源根目录    : $SRC_ROOT"
echo " 目标目录    : $DEST_DIR"
echo "================================================================"

# ---------- 5. 逐个拷贝 ----------
failed=0
for core in "${CORES[@]}"; do
    src_file="${SRC_ROOT}/${core}/${COMPILER_MODE}/${core}.appimage.hs_fs"
    dest_file="${DEST_DIR}/${core}.appimage.hs_fs"

    if [ ! -f "$src_file" ]; then
        echo "[SKIP] ${core} 源文件不存在: $src_file"
        failed=1
        continue
    fi

    if cp -f "$src_file" "$dest_file"; then
        echo "[OK]   ${core}.appimage.hs_fs  ->  ${dest_file}"
    else
        echo "[FAIL] ${core}.appimage.hs_fs 拷贝失败"
        failed=1
    fi
done

# ---------- 6. 汇总退出 ----------
echo "================================================================"
if [ "$failed" -eq 0 ]; then
    echo " 全部拷贝完成。"
    exit 0
else
    echo " 部分核心拷贝失败或被跳过，请检查上方日志。"
    exit 1
fi
