#!/usr/bin/env bash
# E17 loongarch64 基础镜像与软件源。loong64 至今不是 Debian 的官方架构，
# 因此这里要把「源是谁、keyring 叫什么、能不能 apt update」逐项落盘，
# 因为这决定了 loongarch 路径的生态可靠性等级。
source "$(dirname "${BASH_SOURCE[0]}")/../lib.sh"

run_exp e17_loong_base "loongarch64：基础镜像、软件源与 apt 可用性" <<BODY
docker run --rm --platform linux/loong64 \
  -e http_proxy= -e https_proxy= -e HTTP_PROXY= -e HTTPS_PROXY= \
  "$IMG_DEB_LOONG" bash -c '
echo "container arch: \$(uname -m)"
echo "--- Debian 版本"; cat /etc/debian_version
cat /etc/os-release | head -3
echo "--- dpkg 架构"; dpkg --print-architecture
echo "--- apt 源（注意 keyring 名称：是否官方）"
cat /etc/apt/sources.list /etc/apt/sources.list.d/* 2>/dev/null | grep -v "^#" | grep .
echo "--- keyring 文件"
ls -l /usr/share/keyrings/ 2>/dev/null
echo "--- apt update"
apt-get update 2>&1 | tail -8
echo "--- 可用包数量"
apt-cache stats 2>/dev/null | grep -i "total package names" || true
echo "--- 关键工具链包是否有 loong64 构建"
for p in build-essential gcc g++ rustc cargo python3 patchelf; do
  printf "  %-18s " "\$p"; apt-cache policy "\$p" 2>/dev/null | awk "/候选|Candidate/{print \$2; found=1} END{if(!found) print \"N/A\"}"
done
' 2>&1
BODY
