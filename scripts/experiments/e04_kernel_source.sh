#!/usr/bin/env bash
# E04 内核一手证据。本报告最核心的机制论断（binfmt_misc 是 per-user-namespace 的、
# 查找会向上遍历父 ns、实例一旦创建就不再释放）必须来自内核源码本身，不能来自二手博客。
# 全文不随仓库分发，只落 SHA-256 与逐字引文（见 sources/quotes.md）。
source "$(dirname "${BASH_SOURCE[0]}")/../lib.sh"
SRC="$REPO_ROOT/sources/fulltext"
mkdir -p "$SRC"

run_exp e04_kernel_source "内核 fs/binfmt_misc.c 的版本二分与关键函数" <<BODY
SRC="$SRC"
echo "--- 下载 fs/binfmt_misc.c 的多个版本（用于定位 per-userns 改动落在哪个版本）"
for v in v5.18 v5.19 v6.0 v6.1 v6.2 v6.3 v6.4 v6.5 v6.6 v6.7 v6.8; do
  f="\$SRC/binfmt_misc_\$v.c"
  [ -s "\$f" ] || curl -sL --max-time 90 -o "\$f" "https://raw.githubusercontent.com/torvalds/linux/\$v/fs/binfmt_misc.c"
  printf "%-6s bytes=%-6s lines=%-5s userns_refs=%-3s sha256=%s\n" "\$v" "\$(stat -c%s "\$f")" "\$(wc -l < "\$f")" \
    "\$(grep -c 'user_namespace\|current_user_ns' "\$f")" "\$(sha256sum "\$f" | cut -c1-64)"
done
echo
echo "--- 二分结论：per-userns 语义首次出现的版本"
prev=0
for v in v5.18 v5.19 v6.0 v6.1 v6.2 v6.3 v6.4 v6.5 v6.6 v6.7 v6.8; do
  n=\$(grep -c 'current_user_ns' "\$SRC/binfmt_misc_\$v.c")
  if [ "\$prev" -eq 0 ] && [ "\$n" -gt 0 ]; then echo "首次引入: \$v"; fi
  prev=\$n
done
echo
echo "--- v6.8 中的 load_binfmt_misc()：查找语义（是否回退父 user namespace）"
sed -n '/^\/\*\*\$/,/^}/p' "\$SRC/binfmt_misc_v6.8.c" | sed -n '/load_binfmt_misc - load the binfmt_misc/,/^}/p'
echo
echo "--- v6.8 中 bm_fill_super() 的实例惰性分配（决定实例何时诞生）"
sed -n '/static int bm_fill_super/,/^}/p' "\$SRC/binfmt_misc_v6.8.c" | grep -nE 'misc = user_ns->binfmt_misc|if \(!misc\)|kzalloc|smp_store_release|WARN_ON|->enabled = true'
echo
echo "--- v6.8 中 bm_put_super()：卸载时是否释放 user_ns->binfmt_misc（决定实例寿命）"
sed -n '/static void bm_put_super/,/^}/p' "\$SRC/binfmt_misc_v6.8.c"
echo
echo "--- v6.8 中 load_misc_binary() 的失败返回码（对应容器里看到的 exec format error = ENOEXEC）"
sed -n '/static int load_misc_binary/,/get_binfmt_handler/p' "\$SRC/binfmt_misc_v6.8.c" | head -16
echo
echo "--- 本机运行内核版本（决定上述哪一版语义生效）"
uname -r
BODY
