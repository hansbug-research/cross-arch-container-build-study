#!/usr/bin/env bash
# E02 qemu-user-static 包指纹。emulator 的版本决定了能力边界（例如 loongarch64 是否可用），
# 必须把版本、目标架构清单、以及实际用到的两个二进制的 SHA-256 落盘。
source "$(dirname "${BASH_SOURCE[0]}")/../lib.sh"

run_exp e02_qemu_pkg "qemu-user-static 包与目标架构清单" <<'BODY'
echo "--- apt policy"; apt-cache policy qemu-user-static binfmt-support 2>&1 | sed 's/^/  /'
echo "--- 已安装版本"; dpkg-query -W -f='${Package} ${Version}\n' qemu-user-static binfmt-support 2>&1
echo "--- qemu-<arch>-static 目标清单"
ls /usr/bin/qemu-*-static 2>/dev/null | sed 's|.*/qemu-||; s|-static$||' | sort | tr '\n' ' '; echo
# 其中若干是别名符号链接（如 qemu-arm64-static -> qemu-aarch64-static），
# 「入口数」与「不同 emulator 数」不是一回事，分开统计以免正文表述含糊
echo "ENTRY_COUNT=$(ls /usr/bin/qemu-*-static | wc -l)"
echo "ALIAS_COUNT=$(find /usr/bin -maxdepth 1 -name 'qemu-*-static' -type l | wc -l)"
echo "DISTINCT_EMULATOR_COUNT=$(find /usr/bin -maxdepth 1 -name 'qemu-*-static' -type f | wc -l)"
echo "--- 别名清单"
find /usr/bin -maxdepth 1 -name 'qemu-*-static' -type l -printf '%f -> %l\n' | sort
echo "--- 其中是否包含 loongarch64"
ls /usr/bin/qemu-loongarch64-static >/dev/null 2>&1 && echo "loongarch64: YES" || echo "loongarch64: NO"
echo "--- qemu 版本自述"
/usr/bin/qemu-aarch64-static --version 2>&1 | head -1
/usr/bin/qemu-loongarch64-static --version 2>&1 | head -1
echo "--- 二进制属性与校验和"
for a in aarch64 loongarch64; do
  file /usr/bin/qemu-$a-static | cut -c1-120
  sha256sum /usr/bin/qemu-$a-static
done
echo "--- binfmt.d 注册模板"
ls /usr/lib/binfmt.d/ | tr '\n' ' '; echo
echo "--- aarch64 / loongarch64 模板内容（注意末尾 flags）"
cat /usr/lib/binfmt.d/qemu-aarch64.conf /usr/lib/binfmt.d/qemu-loongarch64.conf
echo "--- 注册用的 interpreter 是什么（是脚本还是静态 ELF？这一点决定容器内是否需要额外挂载）"
ls -l /usr/libexec/qemu-binfmt/aarch64-binfmt-P
file -L /usr/libexec/qemu-binfmt/aarch64-binfmt-P | cut -c1-120
BODY
cp "$RAW/e02_qemu_pkg.log" "$ENVDIR/qemu_pkg.txt"
