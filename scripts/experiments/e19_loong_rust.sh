#!/usr/bin/env bash
# E19 loongarch64 下的 Rust。Debian loong64 移植源里有 rustc/cargo，因此不需要 rustup。
# crates.io 走国内镜像：直连在本机网络下不稳定（见 report.md §3.5 的网络前提说明）。
source "$(dirname "${BASH_SOURCE[0]}")/../lib.sh"

run_exp e19_loong_rust "loongarch64：rustc 与 cargo（含依赖）" <<BODY
CARGO_HOME_TMP=\$(mktemp -d)
cp "$FIX/cargo-config-cn-mirror.toml" "\$CARGO_HOME_TMP/config.toml"
docker run --rm --platform linux/loong64 \
  -e http_proxy= -e https_proxy= -e HTTP_PROXY= -e HTTPS_PROXY= \
  -v "$FIX":/fix:ro -v "\$CARGO_HOME_TMP":/root/.cargo -w /tmp "$IMG_DEB_LOONG" bash -c '
set -e
echo "container arch: \$(uname -m)"
apt-get update -qq
DEBIAN_FRONTEND=noninteractive apt-get install -y -qq rustc cargo file >/dev/null 2>&1
rustc -vV | head -3
cargo -V
cp /fix/standalone.rs .
echo "--- rustc 单文件"
rustc -O standalone.rs -o standalone && ./standalone
echo "--- cargo（含 libc 依赖）"
cp -r /fix/rsdemo . && cd rsdemo && rm -rf target Cargo.lock
cargo build --release 2>&1 | tail -6
./target/release/rsdemo
echo "--- 产物 ELF 架构（读 e_machine，不依赖 file/readelf）"
$ELF_MACHINE_SNIPPET
echo "RUST_ELF_MACHINE=\$(elf_machine target/release/rsdemo)"
command -v file >/dev/null 2>&1 && file target/release/rsdemo | cut -c1-110 || echo "(容器内无 file 命令，以 e_machine 为准)"
' 2>&1
rm -rf "\$CARGO_HOME_TMP"
BODY
