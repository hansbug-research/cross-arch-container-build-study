#!/usr/bin/env bash
# E09 keeper 方案：一个常驻 privileged 容器持有 binfmt_misc 的 mount 引用，并把 handler
# 注册进 dockerd 所在 userns 的实例。这条路径不依赖宿主机 root（emulator 由 dpkg-deb 解包取得），
# 且因为实例被引用计数钉住，注册不会随任何单个容器退出而消失。
# 韧性检验：容器重启、dockerd 重启（userns 重建）两种情况都必须自动恢复。
source "$(dirname "${BASH_SOURCE[0]}")/../lib.sh"

# 构建 keeper 镜像（emulator 若未取回则先取）
[ -d "$REPO_ROOT/keeper/qemu" ] && [ -n "$(ls -A "$REPO_ROOT/keeper/qemu" 2>/dev/null)" ] \
  || "$REPO_ROOT/keeper/fetch-qemu.sh"
docker build -q --platform linux/amd64 -t "$KEEPER_IMAGE" "$REPO_ROOT/keeper" >/dev/null

run_exp e09_keeper "keeper 方案与韧性检验" <<'BODY'
echo "--- 步骤 1：启动 keeper"
docker rm -f xarch-binfmt >/dev/null 2>&1 || true
docker run -d --name xarch-binfmt --restart always --privileged xarch-binfmt-keeper:1 >/dev/null
sleep 5
docker logs xarch-binfmt 2>&1
echo
echo "--- 步骤 2：注册指向的 interpreter 是镜像内路径（证明不依赖宿主 qemu 安装）"
docker run --rm --privileged alpine:3.20 sh -c '
  mount -t binfmt_misc binfmt_misc /proc/sys/fs/binfmt_misc
  cat /proc/sys/fs/binfmt_misc/qemu-aarch64
  echo "---"
  cat /proc/sys/fs/binfmt_misc/qemu-loongarch64' 2>&1
echo
echo "--- 步骤 3：六个架构逐一 smoke test"
for p in arm64 arm/v7 loong64 riscv64 ppc64le s390x; do
  case $p in loong64) img=ghcr.io/loong64/debian:trixie;; arm64) img=arm64v8/alpine:3.20;; *) img=alpine:3.20;; esac
  printf '%-10s ' "$p"
  docker run --rm --platform "linux/$p" "$img" sh -c 'uname -m' 2>&1 | tail -1
done
echo
echo "--- 步骤 4：韧性 A —— 杀掉 keeper，注册应随引用计数归零而消失"
docker update --restart=no xarch-binfmt >/dev/null && docker rm -f xarch-binfmt >/dev/null && sleep 3
docker run --rm --platform linux/arm64 arm64v8/alpine:3.20 uname -m 2>&1
echo
echo "--- 步骤 5：韧性 B —— 重新拉起并加 --restart always，随后 docker restart"
docker run -d --name xarch-binfmt --restart always --privileged xarch-binfmt-keeper:1 >/dev/null && sleep 5
docker restart xarch-binfmt >/dev/null && sleep 6
docker run --rm --platform linux/arm64 arm64v8/alpine:3.20 uname -m 2>&1
echo
echo "--- 步骤 6：韧性 C —— 重启 rootless dockerd（userns 重建），keeper 应被拉起并重注册"
systemctl --user restart docker && sleep 12
docker ps --filter name=xarch-binfmt --format '{{.Names}} {{.Status}}'
docker logs --tail 2 xarch-binfmt 2>&1
docker run --rm --platform linux/arm64 arm64v8/alpine:3.20 sh -c 'uname -m; echo NESTED_EXEC_OK' 2>&1
docker run --rm --platform linux/loong64 ghcr.io/loong64/debian:trixie sh -c 'uname -m; echo NESTED_EXEC_OK' 2>&1
BODY
