#!/usr/bin/env bash
# E10 无 root 取得 emulator。用于支撑「keeper 路径完全不需要宿主机 root」这一论断。
source "$(dirname "${BASH_SOURCE[0]}")/../lib.sh"

run_exp e10_no_root_extract "非 root 用户取出 qemu 静态 emulator" <<'BODY'
echo "--- 当前身份"; id -u; id -un
echo "--- 是否具备 root（用于声明本实验的前提）"; [ "$(id -u)" -eq 0 ] && echo "IS_ROOT=yes" || echo "IS_ROOT=no"
W=$(mktemp -d); cd "$W"
echo "--- apt-get download（只下载，不安装，不需要 root）"
apt-get download qemu-user-static 2>&1 | tail -2
ls -l qemu-user-static_*.deb | awk '{print $5, $9}'
echo "--- dpkg-deb -x 解包（不需要 root）"
dpkg-deb -x qemu-user-static_*.deb ext && echo EXTRACT_OK
echo "--- 解出的 emulator 数量与 loongarch64 是否在内"
ls ext/usr/bin/qemu-*-static | wc -l
ls ext/usr/bin/qemu-loongarch64-static >/dev/null 2>&1 && echo "loongarch64: YES" || echo "loongarch64: NO"
echo "--- 校验和与宿主已安装版本一致（同一个包，可交叉核对 E02）"
sha256sum ext/usr/bin/qemu-aarch64-static ext/usr/bin/qemu-loongarch64-static
cd /; rm -rf "$W"
BODY
