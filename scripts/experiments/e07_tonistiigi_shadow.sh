#!/usr/bin/env bash
# E07 【核心对照实验 3/4】社区标准做法 `docker run --privileged tonistiigi/binfmt --install`
# 在 rootless Docker 上的实际效果。它自报「installing OK」，但它的注册随容器退出一起消失，
# 只留下一个空实例——即它把 E05 的可用状态转成了不可用状态。
source "$(dirname "${BASH_SOURCE[0]}")/../lib.sh"

docker_restart   # 先清掉 E06 留下的遮蔽，回到干净 userns

run_exp e07_tonistiigi_shadow "tonistiigi/binfmt 在 rootless Docker 上的净效果" <<'BODY'
echo "--- 步骤 0：dockerd 已重启，确认干净 userns 下 aarch64 可用"
docker run --rm --platform linux/arm64 arm64v8/alpine:3.20 uname -m 2>&1
echo
echo "--- 步骤 1：执行社区标准命令"
docker run --rm --privileged tonistiigi/binfmt --install arm64,loong64 2>&1
echo
echo "--- 步骤 2：容器已退出，立刻向同一个 daemon 查询它自报的 emulator 列表"
docker run --rm --privileged tonistiigi/binfmt 2>&1
echo
echo "--- 步骤 3：宿主 initial userns 未被改动"
ls /proc/sys/fs/binfmt_misc/ | grep -c '^qemu-'
echo
echo "--- 步骤 4：测 aarch64（预期：本来可用，现在 ENOEXEC）"
docker run --rm --platform linux/arm64 arm64v8/alpine:3.20 uname -m 2>&1
echo "--- 步骤 5：测 loongarch64"
docker run --rm --platform linux/loong64 ghcr.io/loong64/debian:trixie uname -m 2>&1
echo
echo "--- 步骤 6：观察被遗留的实例内容（再 mount 一次拿到的是同一个实例，因此可安全观察）"
docker run --rm --privileged alpine:3.20 sh -c '
  mount -t binfmt_misc binfmt_misc /proc/sys/fs/binfmt_misc
  echo "条目： $(ls /proc/sys/fs/binfmt_misc/ | tr "\n" " ")"' 2>&1
BODY
