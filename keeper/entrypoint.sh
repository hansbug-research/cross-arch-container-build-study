#!/bin/sh
# Register qemu-user handlers into the CURRENT user namespace's binfmt_misc
# instance (Linux >= 5.19 makes binfmt_misc per-userns), then stay alive so the
# instance's mount refcount never drops to zero.
set -e
BM=/proc/sys/fs/binfmt_misc
mountpoint -q $BM || mount -t binfmt_misc binfmt_misc $BM
for c in /conf/*.conf; do
    name=$(basename "$c" .conf)            # e.g. qemu-aarch64
    arch=${name#qemu-}                      # e.g. aarch64
    [ -e "$BM/$name" ] && continue
    # rewrite interpreter path to the qemu binary shipped in THIS image, force flags OCF
    line=$(sed -e "s#/usr/libexec/qemu-binfmt/[^:]*#/qemu/qemu-$arch-static#" \
               -e 's#:[A-Z]*$#:OCF#' "$c" | tr -d '\n')
    printf '%s' "$line" > "$BM/register" && echo "registered $name"
done
echo "--- active handlers: $(ls $BM | grep -v -e register -e status | tr '\n' ' ')"
exec sleep infinity
