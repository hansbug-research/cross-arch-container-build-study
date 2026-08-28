#!/usr/bin/env bash
# E20 loongarch64 manylinux wheel。使用社区镜像 ghcr.io/loong64/manylinux_2_38_loongarch64
# （官方 quay.io/pypa 下没有 loongarch64 镜像，见 E21）。
source "$(dirname "${BASH_SOURCE[0]}")/../lib.sh"
OUT="$REPO_ROOT/raw/artifacts/loong64_wheel"; mkdir -p "$OUT"

run_exp e20_loong_manylinux "loongarch64：manylinux wheel 构建与 auditwheel repair" <<BODY
docker run --rm --platform linux/loong64 -v "$FIX/cext_whitelisted":/src:ro -v "$OUT":/out -w /io \
  "$IMG_ML_LOONG" bash -c '
set -e
echo "container arch: \$(uname -m)"
echo "--- 基础发行版（官方 manylinux 用 AlmaLinux，这个社区镜像用什么？）"
cat /etc/os-release | head -3
gcc --version | head -1
auditwheel --version
echo "--- 镜像内提供的 CPython 版本"
ls /opt/python/ | tr "\n" " "; echo
PY=/opt/python/cp312-cp312/bin
\$PY/python -V
mkdir -p /io && cp -r /src/. /io/
\$PY/pip wheel . -w wheelhouse --no-deps -q
echo "--- 未修复的 wheel"
ls wheelhouse/
echo "--- auditwheel show（关键：它认到哪个 manylinux 平台 tag）"
auditwheel show wheelhouse/*.whl
echo "--- auditwheel repair"
auditwheel repair wheelhouse/*.whl -w repaired
ls repaired/
echo "--- 安装并 import"
\$PY/pip install -q --force-reinstall repaired/*.whl
\$PY/python -c "import _fastsum; print(\"IMPORT_OK\", _fastsum.fastsum(1000), _fastsum.zlib_ver())"
cp repaired/*.whl /out/ 2>/dev/null || true
' 2>&1
echo "--- 落盘产物"; ls -l "$OUT"
BODY
