#!/usr/bin/env bash
# E08 【核心对照实验 4/4】遮蔽的寿命等于 user namespace 的寿命：重启 rootless dockerd
# 即重建 RootlessKit 的 userns，遮蔽随之消失、父 ns 回退恢复。
source "$(dirname "${BASH_SOURCE[0]}")/../lib.sh"

run_exp e08_restart_recovery "重启 dockerd 后遮蔽消失" <<'BODY'
echo "--- 步骤 1：确认当前处于被遮蔽状态（承接 E07）"
docker run --rm --platform linux/arm64 arm64v8/alpine:3.20 uname -m 2>&1
echo
echo "--- 步骤 2：记录重启前的 user namespace"
# 必须读 dockerd 自身而不是 rootlesskit：rootlesskit 父进程留在初始 userns 里
# （inode 与 /proc/self/ns/user 相同），读它只会得到初始 userns，看不到隔离层。
# 首轮实验正是在这里误判过，见 audit/corrections.md C4。
echo "初始 userns（对照基准）: $(readlink /proc/self/ns/user)"
pid=$(pgrep -u "$USER" -x dockerd | head -1)
before=$(readlink "/proc/$pid/ns/user" 2>/dev/null)
echo "dockerd pid=$pid  userns=$before"
echo
echo "--- 步骤 3：重启 rootless dockerd"
systemctl --user reset-failed docker 2>/dev/null || true
systemctl --user restart docker && sleep 10
pid2=$(pgrep -u "$USER" -x dockerd | head -1)
after=$(readlink "/proc/$pid2/ns/user" 2>/dev/null)
echo "dockerd pid=$pid2 userns=$after"
echo "userns 是否改变: $([ -n "$before" ] && [ -n "$after" ] && [ "$before" != "$after" ] && echo YES || echo "NO_OR_UNDETERMINED(before=$before after=$after)")"
echo
echo "--- 步骤 4：再测 aarch64（预期：恢复可用）"
docker run --rm --platform linux/arm64 arm64v8/alpine:3.20 sh -c 'uname -m; echo NESTED_EXEC_OK' 2>&1
echo "--- 步骤 5：再测 loongarch64"
docker run --rm --platform linux/loong64 ghcr.io/loong64/debian:trixie sh -c 'uname -m; echo NESTED_EXEC_OK' 2>&1
BODY
