#!/usr/bin/env bash
# 从 Ubuntu 的 qemu-user-static 二进制包里取出静态 emulator 与 binfmt 注册模板，放进构建上下文。
# 全程不需要 root：apt-get download 只下载不安装，dpkg-deb -x 只解包不触碰系统。
# 这正是「无宿主 root 也能用 keeper 方案」这一论断的实现基础。
set -euo pipefail
HERE="$(cd "$(dirname "${BASH_SOURCE[0]}")" && pwd)"
ARCHES="${ARCHES:-aarch64 arm loongarch64 riscv64 ppc64le s390x}"
WORK="$(mktemp -d)"
trap 'rm -rf "$WORK"' EXIT

mkdir -p "$HERE/qemu" "$HERE/conf"
cd "$WORK"
apt-get download qemu-user-static
dpkg-deb -x qemu-user-static_*.deb ext

for a in $ARCHES; do
    src="ext/usr/bin/qemu-$a-static"
    conf="ext/usr/lib/binfmt.d/qemu-$a.conf"
    [ -f "$src" ]  || { echo "缺少 emulator: $a" >&2; exit 1; }
    [ -f "$conf" ] || { echo "缺少注册模板: $a" >&2; exit 1; }
    cp "$src" "$HERE/qemu/"
    cp "$conf" "$HERE/conf/"
done

echo "--- 取回的 emulator 与校验和"
( cd "$HERE" && sha256sum qemu/* )
echo "--- 包版本"
dpkg-deb -f "$WORK"/qemu-user-static_*.deb Package Version
