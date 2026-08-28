#!/usr/bin/env bash
# E15 aarch64 auditwheel 真实 graft。链一个白名单外的自建共享库，要求 auditwheel
# 把它 graft 进 wheel 并改写 RPATH（patchelf 在模拟环境下运行，这是 manylinux 流程
# 里最容易失败的一环）。判据是删掉宿主侧的 .so 之后 import 仍然成功。
source "$(dirname "${BASH_SOURCE[0]}")/../lib.sh"
OUT="$REPO_ROOT/raw/artifacts/arm64_bundled"; mkdir -p "$OUT"

run_exp e15_arm64_bundle "aarch64：auditwheel graft 非白名单库并改写 RPATH" <<BODY
docker run --rm --platform linux/arm64 -v "$FIX/cext_bundled":/src:ro -v "$OUT":/out -w /io \
  "$IMG_ML_ARM64" bash -c '
set -e
echo "container arch: \$(uname -m)"
patchelf --version || true
mkdir -p /io /opt/mylib && cp -r /src/. /io/
echo "--- 构造一个不在 manylinux 白名单里的共享库"
gcc -O2 -fPIC -shared -Wl,-soname,libmycompute.so.1 -o /opt/mylib/libmycompute.so.1 src/mycompute.c
ln -sf libmycompute.so.1 /opt/mylib/libmycompute.so
sha256sum /opt/mylib/libmycompute.so.1
PY=/opt/python/cp311-cp311/bin
\$PY/pip wheel . -w wh --no-deps -q
echo "--- auditwheel show：应报告缺少外部库"
auditwheel show wh/*.whl
echo "--- auditwheel repair（需要 LD_LIBRARY_PATH 指向该库）"
LD_LIBRARY_PATH=/opt/mylib auditwheel repair wh/*.whl -w rep
ls rep/
echo "--- wheel 内被 graft 的库（文件名带哈希后缀 = auditwheel 的防冲突改名）"
\$PY/python - <<PYEOF
import zipfile, glob
z = zipfile.ZipFile(glob.glob("rep/*.whl")[0])
for n in sorted(z.namelist()):
    if n.endswith(".so") or ".so." in n: print("  ", n)
PYEOF
echo "--- 判据：删除宿主侧的库，再安装并 import"
rm -rf /opt/mylib
\$PY/pip install -q --force-reinstall rep/*.whl
\$PY/python -c "import _ext; print(\"IMPORT_OK_AFTER_HOST_LIB_REMOVED\", _ext.s(1000), _ext.tag())"
echo "--- 确认扩展模块的 RUNPATH 已被改写"
\$PY/python -c "import _ext,os;print(_ext.__file__)" > /tmp/p
patchelf --print-rpath "\$(cat /tmp/p)"
cp rep/*.whl /out/ 2>/dev/null || true
' 2>&1
echo "--- 落盘产物"; ls -l "$OUT"
BODY
