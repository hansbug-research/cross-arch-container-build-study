#!/usr/bin/env bash
# E13 aarch64 下的 Rust。分两层：rustc 单文件（不依赖网络），以及 cargo 拉取 crates.io
# 依赖后编译（覆盖真实工程路径，也顺带检验模拟容器内的 TLS/网络栈）。
source "$(dirname "${BASH_SOURCE[0]}")/../lib.sh"

run_exp e13_arm64_rust "aarch64：rustc 与 cargo（含 crates.io 依赖）" <<BODY
docker run --rm --platform linux/arm64 -v "$FIX":/fix:ro -w /tmp \
  "$IMG_RUST_ARM64" bash -c '
set -e
echo "container arch: \$(uname -m)"
rustc -vV | head -3
cargo -V
cp /fix/standalone.rs .
echo "--- rustc 单文件"
rustc -O standalone.rs -o standalone && ./standalone
echo "--- cargo（含 libc 依赖，需要访问 crates.io）"
cp -r /fix/rsdemo . && cd rsdemo && rm -rf target Cargo.lock
cargo build --release 2>&1 | tail -6
./target/release/rsdemo
echo "--- 产物 ELF 架构（读 e_machine，不依赖 file/readelf）"
$ELF_MACHINE_SNIPPET
echo "RUST_ELF_MACHINE=\$(elf_machine target/release/rsdemo)"
command -v file >/dev/null 2>&1 && file target/release/rsdemo | cut -c1-110 || echo "(容器内无 file 命令，以 e_machine 为准)"
' 2>&1
BODY
