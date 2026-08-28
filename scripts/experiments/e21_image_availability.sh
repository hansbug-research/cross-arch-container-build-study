#!/usr/bin/env bash
# E21 镜像可得性普查。「能不能编译」和「有没有镜像可编译」是两个独立问题，
# loongarch 的真实短板在后者。这里逐个探测，把成功与失败的原文都留下。
source "$(dirname "${BASH_SOURCE[0]}")/../lib.sh"

run_exp e21_image_availability "各架构镜像可得性普查（manifest 探测）" <<'BODY'
# 必须用 --verbose：单平台镜像的 manifest 不是 manifest list，不带顶层 architecture 字段，
# 普通 inspect 会把 quay.io/pypa/manylinux_2_28_aarch64 这类镜像报成「架构未知」
# （首轮实验即因此把 ghcr.io/loong64/manylinux_2_38_loongarch64 误判为不含 loong64，
# 见 audit/corrections.md C9）。--verbose 会输出 Descriptor.platform，单平台镜像同样适用。
probe() {
  printf '=== %s\n' "$1"
  out=$(timeout 120 docker manifest inspect --verbose "$1" 2>&1)
  rc=$?
  if [ $rc -ne 0 ]; then
    printf '  RESULT=UNAVAILABLE  rc=%s\n  %s\n' "$rc" "$(printf '%s' "$out" | head -2)"
  else
    archs=$(printf '%s' "$out" | grep -oE '"architecture": "[a-z0-9_]+"' | sed 's/.*: "//; s/"//' | sort -u | tr '\n' ' ')
    printf '  RESULT=AVAILABLE    architectures: %s\n' "$archs"
    printf '  has_loong64: %s\n' "$(printf '%s' "$archs" | grep -qw loong64 && echo YES || echo NO)"
  fi
}
echo "########## 官方 manylinux（pypa）"
for i in quay.io/pypa/manylinux_2_28_x86_64:latest quay.io/pypa/manylinux_2_28_aarch64:latest \
         quay.io/pypa/manylinux2014_aarch64:latest quay.io/pypa/manylinux_2_28_loongarch64:latest \
         quay.io/pypa/manylinux_2_38_loongarch64:latest quay.io/pypa/manylinux_2_34_riscv64:latest; do probe "$i"; done
echo
echo "########## Docker 官方镜像的多架构覆盖"
for i in debian:trixie-slim alpine:3.20 gcc:14 rust:1-slim python:3.12-slim; do probe "$i"; done
echo
echo "########## Docker Hub 上的 loongarch64 命名空间"
for i in loongarch64/debian:latest loongarch64/alpine:latest loongarch64/ubuntu:latest; do probe "$i"; done
echo
echo "########## loongnix / loongson 自建 registry（网上常被引用）"
for i in lcr.loongnix.cn/repository/pypa/manylinux_2_38_loongarch64:latest \
         cr.loongnix.cn/library/debian:trixie; do probe "$i"; done
echo
echo "########## loong64 GitHub 组织（实际可用的一组）"
for i in ghcr.io/loong64/debian:trixie ghcr.io/loong64/manylinux_2_38_loongarch64:latest \
         ghcr.io/loong64/manylinux_2_36_loongarch64:latest ghcr.io/loong64/alpine:latest; do probe "$i"; done
BODY
