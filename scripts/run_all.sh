#!/usr/bin/env bash
# 按固定顺序执行全部实验。顺序不是随意的：
#   * B 组（e05–e11）通过重启 rootless dockerd 来控制 RootlessKit user namespace 的生死，
#     必须严格串行，且 e05 必须在任何 privileged 挂载之前跑，否则遮蔽效应会污染对照。
#   * e09（keeper）放在 B 组最后，使其结束后 keeper 处于运行状态，供 C–F 组使用。
#   * e25（镜像 digest）放在最后，此时全部镜像都已落到本地。
set -uo pipefail
HERE="$(cd "$(dirname "${BASH_SOURCE[0]}")" && pwd)"
REPO_ROOT="$(cd "$HERE/.." && pwd)"

ORDER=(
  e01_host_env e02_qemu_pkg e03_binfmt_host_state          # A 环境与前提
  e04_kernel_source                                        # B 机制：内核一手证据
  e05_fresh_userns e06_mount_only_shadow                   # B 机制：父 ns 回退 / 遮蔽
  e07_tonistiigi_shadow e08_restart_recovery               # B 机制：社区做法的净效果 / 恢复
  e10_no_root_extract e11_explicit_interp                  # B 机制：无 root 前提 / 绕路为何不行
  e09_keeper                                               # B 机制：可用方案（结束后 keeper 常驻）
  e12_arm64_c_cpp e13_arm64_rust                           # C aarch64 工具链
  e14_arm64_manylinux e15_arm64_bundle e16_arm64_cibuildwheel
  e17_loong_base e18_loong_c_cpp e19_loong_rust e20_loong_manylinux   # D loongarch64 工具链
  e21_image_availability e22_cibuildwheel_loong            # E 生态可得性
  e23_buildx e24_bench                                     # F 构建与性能
  e25_image_digests
)

# 每个实验的元数据写在 raw/meta/<id>.json，因此重跑单个实验是幂等的，
# 不会破坏其他实验的记录。带参数时只跑 ID 匹配该子串的实验。
ONLY="${1:-}"
[ -n "$ONLY" ] && echo "只执行 ID 匹配 '$ONLY' 的实验"

fail=0
for e in "${ORDER[@]}"; do
    [ -n "$ONLY" ] && [[ "$e" != *"$ONLY"* ]] && continue
    echo "==================== $e"
    bash "$HERE/experiments/$e.sh" || { echo "!!! $e 非零退出（日志已落盘，继续）"; fail=$((fail+1)); }
done
echo "==================== 完成，非零退出的实验数：$fail"
echo "原始日志：$REPO_ROOT/raw/*.log"
echo "记录：    $REPO_ROOT/raw/meta/*.json"
