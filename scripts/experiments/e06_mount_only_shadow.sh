#!/usr/bin/env bash
# E06 【核心对照实验 2/4】只在容器 userns 里 mount 一次 binfmt_misc（不注册任何 handler），
# 容器退出后再测外架构。这一步把「遮蔽」效应与「注册内容」彻底分离：
# 若仅 mount 就足以让 E05 的成功变成失败，则遮蔽来自实例的存在本身。
source "$(dirname "${BASH_SOURCE[0]}")/../lib.sh"

run_exp e06_mount_only_shadow "仅 mount 一次即遮蔽父 ns 回退" <<'BODY'
echo "--- 步骤 1：确认当前 aarch64 可用（承接 E05 的状态）"
docker run --rm --platform linux/arm64 arm64v8/alpine:3.20 uname -m 2>&1
echo
echo "--- 步骤 2：privileged 容器内 mount binfmt_misc，只看内容，不注册，然后退出"
docker run --rm --privileged alpine:3.20 sh -c '
  mount -t binfmt_misc binfmt_misc /proc/sys/fs/binfmt_misc && echo MOUNT_OK
  echo "本 userns 实例里的条目："; ls /proc/sys/fs/binfmt_misc/ | tr "\n" " "; echo
  echo "status: $(cat /proc/sys/fs/binfmt_misc/status)"
' 2>&1
echo
echo "--- 步骤 3：宿主 initial userns 的注册没有任何变化（反证不是宿主被改坏）"
ls /proc/sys/fs/binfmt_misc/ | grep -c '^qemu-'
echo
echo "--- 步骤 4：再测 aarch64（预期：ENOEXEC = exec format error）"
docker run --rm --platform linux/arm64 arm64v8/alpine:3.20 uname -m 2>&1
echo "--- 步骤 5：再测 loongarch64"
docker run --rm --platform linux/loong64 ghcr.io/loong64/debian:trixie uname -m 2>&1
echo "--- 步骤 6：遮蔽是否持续（多次重试，排除瞬时因素）"
for i in 1 2 3; do printf 'retry%s: ' "$i"; docker run --rm --platform linux/arm64 arm64v8/alpine:3.20 uname -m 2>&1 | tail -1; done
BODY
