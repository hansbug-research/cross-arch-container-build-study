#!/usr/bin/env bash
# E25 镜像 digest 固化。全部数值绑定在这些 digest 上；tag 会漂移，digest 不会。
source "$(dirname "${BASH_SOURCE[0]}")/../lib.sh"

run_exp e25_image_digests "本报告使用的全部镜像的 digest" <<BODY
for i in $IMG_ALPINE_AMD64 $IMG_ALPINE_ARM64 $IMG_GCC_ARM64 $IMG_RUST_ARM64 \
         $IMG_ML_X86 $IMG_ML_ARM64 $IMG_DEB_LOONG $IMG_ML_LOONG $IMG_BINFMT; do
  d=\$(docker image inspect "\$i" --format '{{index .RepoDigests 0}}' 2>/dev/null || echo "(本地无 digest)")
  a=\$(docker image inspect "\$i" --format '{{.Architecture}}' 2>/dev/null || echo "?")
  printf 'IMAGE=%-55s ARCH=%-12s DIGEST=%s\n' "\$i" "\$a" "\$d"
done
BODY
