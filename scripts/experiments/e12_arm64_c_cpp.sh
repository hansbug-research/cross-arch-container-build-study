#!/usr/bin/env bash
# E12 aarch64 下的 C / C++ 编译。判据不是「编译器能启动」，而是产物架构正确、
# 架构宏正确、且产物在同一个模拟容器里能跑出正确结果。
source "$(dirname "${BASH_SOURCE[0]}")/../lib.sh"

run_exp e12_arm64_c_cpp "aarch64：C 与 C++20 编译并运行" <<BODY
docker run --rm --platform linux/arm64 -v "$FIX":/fix:ro -w /tmp \
  "$IMG_GCC_ARM64" bash -c '
set -e
echo "container arch: \$(uname -m)"
gcc --version | head -1
cp /fix/hello.c /fix/hello.cpp .
gcc -O2 -o hello_c hello.c && ./hello_c
g++ -O2 -std=c++20 -o hello_cpp hello.cpp && ./hello_cpp
echo "--- 产物 ELF 架构"
file hello_c hello_cpp | cut -c1-120
echo "--- readelf 机器类型（比 file 更硬的判据）"
readelf -h hello_c | grep -E "Class|Machine"
' 2>&1
BODY
