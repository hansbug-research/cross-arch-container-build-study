#!/usr/bin/env bash
# E14 aarch64 manylinux wheel。链 zlib —— 注意 libz.so.1 在 manylinux policy 白名单内，
# 因此 auditwheel 不会打包它。这个实验证明的是「打 tag + 通过策略校验 + 装得上 + import 得动」，
# 真正的库 graft 由 E15 单独证明。
source "$(dirname "${BASH_SOURCE[0]}")/../lib.sh"
OUT="$REPO_ROOT/raw/artifacts/arm64_whitelisted"; mkdir -p "$OUT"

run_exp e14_arm64_manylinux "aarch64：manylinux wheel 构建与 auditwheel repair" <<BODY
docker run --rm --platform linux/arm64 -v "$FIX/cext_whitelisted":/src:ro -v "$OUT":/out -w /io \
  "$IMG_ML_ARM64" bash -c '
set -e
echo "container arch: \$(uname -m)"
cat /etc/os-release | head -2
gcc --version | head -1
auditwheel --version
PY=/opt/python/cp311-cp311/bin
\$PY/python -V
mkdir -p /io && cp -r /src/. /io/
\$PY/pip wheel . -w wheelhouse --no-deps -q
echo "--- 未修复的 wheel（平台 tag 是 linux_aarch64，不可上传 PyPI）"
ls wheelhouse/
echo "--- auditwheel show"
auditwheel show wheelhouse/*.whl
echo "--- auditwheel repair"
auditwheel repair wheelhouse/*.whl -w repaired
ls repaired/
echo "--- 修复后 wheel 内文件清单"
\$PY/python - <<PYEOF
import zipfile, glob
z = zipfile.ZipFile(glob.glob("repaired/*.whl")[0])
for n in sorted(z.namelist()): print("  ", n)
PYEOF
echo "--- 安装并 import（真正执行 aarch64 扩展模块的代码）"
\$PY/pip install -q --force-reinstall repaired/*.whl
\$PY/python -c "import _fastsum; print(\"IMPORT_OK\", _fastsum.fastsum(1000), _fastsum.zlib_ver())"
cp repaired/*.whl /out/ 2>/dev/null || true
' 2>&1
echo "--- 落盘产物"; ls -l "$OUT"
BODY
