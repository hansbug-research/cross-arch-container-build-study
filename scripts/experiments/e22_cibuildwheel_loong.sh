#!/usr/bin/env bash
# E22 cibuildwheel 对 loongarch64 的支持状态。本机装的版本与上游 main 分支都要查，
# 否则「不支持」这个结论可能只是本机版本过旧造成的假象。
source "$(dirname "${BASH_SOURCE[0]}")/../lib.sh"
VENV="$REPO_ROOT/.venv-cibw"
ensure_cibuildwheel "$VENV" || exit 1
SRC="$REPO_ROOT/sources/fulltext"; mkdir -p "$SRC"

run_exp e22_cibuildwheel_loong "cibuildwheel 的 loongarch64 支持状态（本机版本 + 上游 main）" <<BODY
echo "--- 本机 venv 里的 cibuildwheel 版本与解释器"
"$VENV/bin/pip" show cibuildwheel 2>/dev/null | grep -E '^(Name|Version|Requires-Python)'
"$VENV/bin/python" -V
echo "--- 该版本枚举的架构全集"
"$VENV/bin/python" -c "
from cibuildwheel.architecture import Architecture
print(sorted(a.value for a in Architecture))"
echo "--- 直接请求 loongarch64 会发生什么"
"$VENV/bin/cibuildwheel" --platform linux --archs loongarch64 --print-build-identifiers "$FIX/cext_whitelisted" 2>&1 | tail -5
echo
echo "--- 上游 main 分支的 architecture.py（排除「本机版本过旧」这一解释）"
f="$SRC/cibuildwheel_architecture_main.py"
curl -sL --max-time 60 -o "\$f" https://raw.githubusercontent.com/pypa/cibuildwheel/main/cibuildwheel/architecture.py
echo "bytes=\$(stat -c%s "\$f")  sha256=\$(sha256sum "\$f" | cut -d' ' -f1)"
echo "Architecture 枚举成员："
# 到第一个 @classmethod / def 为止；不能用「到空行为止」——上游的枚举体里有按平台分组的空行
awk '/^class Architecture/{f=1} f && /^    (@classmethod|def )/{exit} f' "\$f" \
  | grep -E '^[[:space:]]+[A-Za-z0-9_]+ = ' | sed 's/^/  /'
echo "loongarch 出现次数： \$(grep -ci loong "\$f")"
echo
echo "--- 对照：auditwheel 是否支持 loongarch64（上游 policy）"
g="$SRC/auditwheel_policy_manylinux.json"
curl -sL --max-time 60 -o "\$g" https://raw.githubusercontent.com/pypa/auditwheel/main/src/auditwheel/policy/manylinux-policy.json
echo "bytes=\$(stat -c%s "\$g")  sha256=\$(sha256sum "\$g" | cut -d' ' -f1)"
echo "loongarch 出现次数： \$(grep -ci loong "\$g")"
python3 -c "
import json,sys
d=json.load(open('\$g'))
names=[p['name'] for p in d]
la=sorted({a for p in d for a in p.get('symbol_versions',{}).keys() if 'loong' in a})
print('  policy 数量:', len(d))
print('  含 loongarch 的 symbol_versions 架构键:', la)
" 2>&1 | head -6
BODY
