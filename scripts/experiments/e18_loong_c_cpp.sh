#!/usr/bin/env bash
# E18 loongarch64 下的 C / C++。判据与 E12 相同。
source "$(dirname "${BASH_SOURCE[0]}")/../lib.sh"

run_exp e18_loong_c_cpp "loongarch64：C 与 C++20 编译并运行" <<BODY
docker run --rm --platform linux/loong64 \
  -e http_proxy= -e https_proxy= -e HTTP_PROXY= -e HTTPS_PROXY= \
  -v "$FIX":/fix:ro -w /tmp "$IMG_DEB_LOONG" bash -c '
set -e
echo "container arch: \$(uname -m)"
apt-get update -qq
DEBIAN_FRONTEND=noninteractive apt-get install -y -qq build-essential file binutils >/dev/null
gcc --version | head -1
cp /fix/hello.c /fix/hello.cpp .
gcc -O2 -o hello_c hello.c && ./hello_c
g++ -O2 -std=c++20 -o hello_cpp hello.cpp && ./hello_cpp
echo "--- 产物 ELF 架构"
file hello_c hello_cpp | cut -c1-120
echo "--- readelf 机器类型"
readelf -h hello_c | grep -E "Class|Machine"
' 2>&1
BODY
