#!/usr/bin/env bash
# E03 宿主 initial user namespace 中的 binfmt_misc 状态，以及宿主直接执行外架构 ELF 的对照。
source "$(dirname "${BASH_SOURCE[0]}")/../lib.sh"

run_exp e03_binfmt_host_state "宿主 binfmt_misc 状态与直接执行对照" <<'BODY'
echo "--- 挂载点"; mount | grep binfmt_misc || echo "(未挂载)"
echo "--- status"; cat /proc/sys/fs/binfmt_misc/status
echo "--- 全部 handler"; ls /proc/sys/fs/binfmt_misc/ | grep -v -e '^register$' -e '^status$' | sort | tr '\n' ' '; echo
echo "--- qemu handler 计数"; ls /proc/sys/fs/binfmt_misc/ | grep -c '^qemu-'
echo "--- aarch64 handler 明细（flags 中的 F 决定容器内是否需要 qemu 二进制）"
cat /proc/sys/fs/binfmt_misc/qemu-aarch64
echo "--- loongarch64 handler 明细"
cat /proc/sys/fs/binfmt_misc/qemu-loongarch64
echo "--- 对照：宿主 initial userns 里直接执行一个 aarch64 ELF"
mkdir -p /tmp/xarch-e03
cid=$(docker create --platform linux/arm64 arm64v8/alpine:3.20 true) \
  && docker cp "$cid:/bin/busybox" /tmp/xarch-e03/busybox-arm64 >/dev/null \
  && docker rm "$cid" >/dev/null
file /tmp/xarch-e03/busybox-arm64 | cut -c1-100
echo "预期：binfmt 触发后由 qemu 接手，因缺少 aarch64 动态装载器而报错——报错来自 qemu 本身即证明 handler 生效"
/tmp/xarch-e03/busybox-arm64 uname -m 2>&1 | head -2
BODY
