#!/usr/bin/env bash
# E16 cibuildwheel 端到端。这是 PyPI 生态实际使用的封装层，它自己会检查
# 宿主的 binfmt 可用性，因此它能跑通，说明本方案与标准工具链兼容而非只在手工路径下成立。
source "$(dirname "${BASH_SOURCE[0]}")/../lib.sh"
VENV="$REPO_ROOT/.venv-cibw"
OUT="$REPO_ROOT/raw/artifacts/arm64_cibuildwheel"; mkdir -p "$OUT"
ensure_cibuildwheel "$VENV" || exit 1

run_exp e16_arm64_cibuildwheel "aarch64：cibuildwheel 端到端（含容器内测试步骤）" <<BODY
export CIBW_ARCHS=aarch64
export CIBW_BUILD='cp311-manylinux*'
export CIBW_MANYLINUX_AARCH64_IMAGE=$IMG_ML_ARM64
export CIBW_TEST_COMMAND='python -c "import _fastsum;print(\"CIBW_TEST_OK\",_fastsum.fastsum(1000),_fastsum.zlib_ver())"'
echo "--- cibuildwheel 版本与宿主 Python"
"$VENV/bin/pip" show cibuildwheel 2>/dev/null | grep -E '^(Name|Version)'
"$VENV/bin/python" -V
echo "--- cibuildwheel 自己识别到的构建标识"
"$VENV/bin/cibuildwheel" --platform linux --archs aarch64 --print-build-identifiers "$FIX/cext_whitelisted"
echo "--- 执行"
rm -rf "$OUT"/*
"$VENV/bin/cibuildwheel" --platform linux --output-dir "$OUT" "$FIX/cext_whitelisted"
echo "--- 产物"
ls -l "$OUT"
# 硬判据：没有产出 wheel 即实验失败，不允许以 rc=0 结束
ls "$OUT"/*.whl >/dev/null 2>&1 || { echo "FAIL: 未产出任何 wheel"; exit 1; }
BODY
