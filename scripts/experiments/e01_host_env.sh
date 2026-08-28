#!/usr/bin/env bash
# E01 环境指纹。后续所有结论都只在这个环境上成立，因此先把它固定下来。
source "$(dirname "${BASH_SOURCE[0]}")/../lib.sh"

run_exp e01_host_env "宿主环境指纹" <<'BODY'
echo "--- uname"; uname -srvmo
echo "--- distro"; (lsb_release -a 2>/dev/null || cat /etc/os-release)
echo "--- cpu"; nproc; grep -m1 'model name' /proc/cpuinfo
echo "--- mem(GiB)"; awk '/MemTotal/{printf "%.1f\n",$2/1048576}' /proc/meminfo
echo "--- kernel binfmt config"
for f in /boot/config-$(uname -r) /proc/config.gz; do
  [ -r "$f" ] || continue
  case "$f" in *.gz) zgrep -E 'BINFMT_MISC|CONFIG_USER_NS' "$f";; *) grep -E 'BINFMT_MISC|CONFIG_USER_NS' "$f";; esac
done
echo "--- apparmor unprivileged userns restriction"
sysctl kernel.apparmor_restrict_unprivileged_userns 2>&1 || echo "(sysctl 不存在)"
echo "--- docker version"; docker version
echo "--- docker info (节选)"
docker info 2>/dev/null | grep -iE 'server version|storage driver|cgroup|rootless|docker root dir|http proxy|https proxy|no proxy|username'
echo "--- rootless 判定"; docker info 2>/dev/null | grep -q rootless && echo "ROOTLESS=yes" || echo "ROOTLESS=no"
echo "--- systemd user docker unit"; systemctl --user is-active docker; systemctl --user is-enabled docker 2>&1
echo "--- system-level docker.service 状态（rootful 是否可用）"; systemctl is-enabled docker.service 2>&1 || true
BODY
cp "$RAW/e01_host_env.log" "$ENVDIR/host.txt"
