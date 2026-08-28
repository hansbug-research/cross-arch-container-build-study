#!/usr/bin/env bash
# E24 性能基准。两个维度分开量：
#   COMPILE —— 模拟层翻译「编译器自身」的代价（gcc -O2 编一个 3200 行数学密集文件）
#   RUNTIME —— 模拟层翻译「编译产物」的代价（定长热循环）
# 三个平台都用 RHEL 系 manylinux 镜像、同一 gcc 大版本，尽量控制变量。
# 每项重复 REPEATS 次，报告中位数；单次测量不足以进报告。
source "$(dirname "${BASH_SOURCE[0]}")/../lib.sh"
REPEATS="${REPEATS:-5}"

run_exp e24_bench "性能基准：native / aarch64 / loongarch64（各 $REPEATS 次重复）" <<BODY
REPEATS=$REPEATS
bench_one() {
  label="\$1"; plat="\$2"; img="\$3"
  echo "########## PLATFORM=\$label IMAGE=\$img"
  docker run --rm --platform "\$plat" -v "$FIX/bench":/bench:ro -w /tmp "\$img" bash -c '
    set -e
    echo "ARCH=\$(uname -m)"
    echo "GCC=\$(gcc -dumpversion)"
    echo "NPROC=\$(nproc)"
    cp /bench/bench.c /bench/cpubench.c .
    for i in \$(seq 1 '"\$REPEATS"'); do
      S=\$(date +%s%N); gcc -O2 -c bench.c -o /tmp/bench.o; E=\$(date +%s%N)
      echo "COMPILE_MS=\$(( (E-S)/1000000 ))"
    done
    gcc -O2 -o /tmp/cpubench cpubench.c -lm
    for i in \$(seq 1 '"\$REPEATS"'); do
      S=\$(date +%s%N); /tmp/cpubench >/dev/null; E=\$(date +%s%N)
      echo "RUNTIME_MS=\$(( (E-S)/1000000 ))"
    done
  ' 2>&1
  echo
}
echo "注：串行执行，避免相互争抢 CPU。宿主 nproc=\$(nproc)"
bench_one native_x86_64 linux/amd64   $IMG_ML_X86
bench_one qemu_aarch64  linux/arm64   $IMG_ML_ARM64
bench_one qemu_loong64  linux/loong64 $IMG_ML_LOONG
BODY
