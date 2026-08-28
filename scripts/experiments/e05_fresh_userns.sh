#!/usr/bin/env bash
# E05 【核心对照实验 1/4】全新 RootlessKit user namespace + 宿主 initial userns 已注册 handler。
# 这一步检验 load_binfmt_misc() 的父 ns 回退在 rootless Docker 上是否真的生效。
# 前置条件：keeper 必须停掉，且重启 dockerd 以确保该 userns 从未 mount 过 binfmt_misc。
source "$(dirname "${BASH_SOURCE[0]}")/../lib.sh"

keeper_stop
docker_restart

run_exp e05_fresh_userns "全新 userns：宿主注册是否经父 ns 回退生效" <<'BODY'
echo "--- 前提确认：宿主 initial userns 的 qemu handler 数量"
ls /proc/sys/fs/binfmt_misc/ | grep -c '^qemu-'
echo "--- 前提确认：keeper 未运行"
docker ps -a --filter name=xarch-binfmt --format '{{.Names}} {{.Status}}' || true
echo "--- 前提确认：本 userns 从未 mount binfmt_misc（dockerd 刚重启，且未运行任何 privileged 挂载）"
echo "--- 测试 aarch64（含嵌套 exec：sh 再 exec uname）"
docker run --rm --platform linux/arm64 arm64v8/alpine:3.20 sh -c 'uname -m; echo NESTED_EXEC_OK' 2>&1
echo "--- 测试 loongarch64"
docker run --rm --platform linux/loong64 ghcr.io/loong64/debian:trixie sh -c 'uname -m; echo NESTED_EXEC_OK' 2>&1
BODY
