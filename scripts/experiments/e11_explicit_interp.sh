#!/usr/bin/env bash
# E11 「不注册 binfmt，直接把 qemu 当解释器调用」这条绕路为什么不能用于编译。
# qemu-user 把 guest 的 execve 透传给宿主内核，宿主内核不认识 guest ELF，于是
# 第一个 fork+exec 就断。编译过程（make → cc1 → as → collect2、cargo → rustc）
# 完全建立在 fork+exec 上，所以这条路对本报告的目标是死路。
source "$(dirname "${BASH_SOURCE[0]}")/../lib.sh"

keeper_stop; docker_restart   # 必须在「无任何 binfmt handler 可用」的 userns 下测
# 制造遮蔽：mount 一次拿到空实例，从而屏蔽宿主 handler，模拟「没有 binfmt」的环境
docker run --rm --privileged alpine:3.20 sh -c 'mount -t binfmt_misc binfmt_misc /proc/sys/fs/binfmt_misc' >/dev/null 2>&1

W=$(mktemp -d)
( cd "$W" && apt-get download qemu-user-static >/dev/null 2>&1 && dpkg-deb -x qemu-user-static_*.deb ext )
QEMU="$W/ext/usr/bin/qemu-aarch64-static"

run_exp e11_explicit_interp "显式解释器路径：单进程可行、嵌套 exec 断裂" <<BODY
QEMU="$QEMU"
echo "--- 前提：本 userns 已被空实例遮蔽，binfmt 不可用（对照）"
docker run --rm --platform linux/arm64 arm64v8/alpine:3.20 uname -m 2>&1
echo
echo "--- T1：显式把 qemu 当解释器，执行单个 aarch64 进程"
docker run --rm --platform linux/arm64 -v "\$QEMU":/qemu-aarch64:ro arm64v8/alpine:3.20 \\
  /qemu-aarch64 /bin/busybox uname -m 2>&1
echo
echo "--- T2：同样方式启动 sh，再由 sh fork+exec 一个 aarch64 子进程"
docker run --rm --platform linux/arm64 -v "\$QEMU":/qemu-aarch64:ro arm64v8/alpine:3.20 \\
  /qemu-aarch64 /bin/sh -c 'uname -m; echo REACHED_END' 2>&1
echo
echo "--- T3：更贴近编译的场景——让 sh 连续 exec 多个工具"
docker run --rm --platform linux/arm64 -v "\$QEMU":/qemu-aarch64:ro arm64v8/alpine:3.20 \\
  /qemu-aarch64 /bin/sh -c 'for c in uname id date; do \$c 2>&1 | head -1; done; echo REACHED_END' 2>&1
echo
echo "--- qemu 版本（execve 透传行为与版本相关，故记录）"
"\$QEMU" --version 2>&1 | head -1
BODY
rm -rf "$W"
docker_restart
