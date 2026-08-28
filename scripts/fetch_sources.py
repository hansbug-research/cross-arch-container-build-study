#!/usr/bin/env python3
"""取回本报告引用的全部一手资料，记录 URL / 字节数 / SHA-256 / 取回日期。

设计意图。本报告的机制论断（binfmt_misc 的 per-userns 语义、实例寿命、F 标志的含义、
qemu-user 对 execve 的处理、各上游工具对 loongarch64 的支持状态）都必须能追到一手来源，
而不是二手博客——本项目第一版正是因为采信了广泛流传的二手说法而写错了机制（见
audit/corrections.md C1、C2）。

全文不随仓库分发（见 .gitignore），只提交 sources/manifest.csv 与 sources/quotes.md 的逐字引文。
"""
from __future__ import annotations

import csv
import datetime as dt
import hashlib
import json
import subprocess
import sys
from pathlib import Path

ROOT = Path(__file__).resolve().parent.parent
FULL = ROOT / "sources" / "fulltext"
MANIFEST = ROOT / "sources" / "manifest.csv"
FULL.mkdir(parents=True, exist_ok=True)

KERNEL_TAGS = ["v5.18", "v5.19", "v6.0", "v6.1", "v6.2", "v6.3",
               "v6.4", "v6.5", "v6.6", "v6.7", "v6.8"]

# (key, url, 用途)
SOURCES: list[tuple[str, str, str]] = [
    *[(f"kernel_binfmt_misc_{t}.c",
       f"https://raw.githubusercontent.com/torvalds/linux/{t}/fs/binfmt_misc.c",
       f"Linux {t} fs/binfmt_misc.c，用于 per-userns 语义的版本二分")
      for t in KERNEL_TAGS],
    ("kernel_binfmt_misc_doc.rst",
     "https://raw.githubusercontent.com/torvalds/linux/v6.8/Documentation/admin-guide/binfmt-misc.rst",
     "内核 binfmt_misc 管理员文档，F/O/P/C 标志的规范定义"),
    ("kernel_user_c_v6.8.c",
     "https://raw.githubusercontent.com/torvalds/linux/v6.8/kernel/user.c",
     "init_user_ns 的 binfmt_misc 初值，证明初始命名空间指向静态实例"),
    ("kernel_user_namespace_v6.8.c",
     "https://raw.githubusercontent.com/torvalds/linux/v6.8/kernel/user_namespace.c",
     "free_user_ns() 释放 ns->binfmt_misc，界定实例寿命"),
    ("qemu_linux_user_syscall.c",
     "https://raw.githubusercontent.com/qemu/qemu/v8.2.0/linux-user/syscall.c",
     "QEMU 8.2 linux-user 的 execve 实现，用于说明嵌套 exec 为何断裂"),
    ("qemu_docs_user_main.rst",
     "https://raw.githubusercontent.com/qemu/qemu/v8.2.0/docs/user/main.rst",
     "QEMU user mode emulation 官方文档"),
    ("cibuildwheel_architecture_main.py",
     "https://raw.githubusercontent.com/pypa/cibuildwheel/main/cibuildwheel/architecture.py",
     "cibuildwheel 上游 main 的架构枚举，判定 loongarch64 是否受支持"),
    ("auditwheel_manylinux_policy.json",
     "https://raw.githubusercontent.com/pypa/auditwheel/main/src/auditwheel/policy/manylinux-policy.json",
     "auditwheel 的 manylinux 策略，含各架构白名单库与 symbol 版本"),
    ("tonistiigi_binfmt_readme.md",
     "https://raw.githubusercontent.com/tonistiigi/binfmt/master/README.md",
     "tonistiigi/binfmt 官方说明，社区标准安装命令的出处"),
    ("multiarch_qemu_user_static_readme.md",
     "https://raw.githubusercontent.com/multiarch/qemu-user-static/master/README.md",
     "multiarch/qemu-user-static 说明，广泛流传的「binfmt_misc 是全局资源」表述的出处"),
    ("pep0600.rst",
     "https://raw.githubusercontent.com/python/peps/main/peps/pep-0600.rst",
     "PEP 600：manylinux_x_y 平台标签的通用命名方案"),
]

# GitHub API：内核提交信息（机制论断的权威表述在提交说明里）
COMMITS = {
    "21ca59b365c0": "binfmt_misc: enable sandboxed mounts（引入 per-userns 实例与父 ns 遍历）",
    "79055d82772b": "binfmt_misc: don't let an 'F' entry pin its own instance（F 标志与实例寿命的权威描述）",
    "b8206f516fe7": "binfmt_misc: don't leak the user namespace when the mount fails",
    "79fdf39f1a31": "binfmt_misc: don't warn when the mount is completed from another user namespace",
}


def fetch(url: str, dest: Path) -> bool:
    r = subprocess.run(["curl", "-sL", "--max-time", "120", "-o", str(dest), url])
    return r.returncode == 0 and dest.exists() and dest.stat().st_size > 0


def main() -> int:
    today = dt.date.today().isoformat()
    rows: list[dict[str, str]] = []
    failed: list[str] = []

    for key, url, purpose in SOURCES:
        dest = FULL / key
        if not dest.exists() or "--force" in sys.argv:
            if not fetch(url, dest):
                failed.append(key)
                continue
        data = dest.read_bytes()
        rows.append({
            "key": key, "kind": "file", "url": url,
            "bytes": str(len(data)),
            "sha256": hashlib.sha256(data).hexdigest(),
            "fetched_at": today, "purpose": purpose,
        })

    for sha, purpose in COMMITS.items():
        key = f"kernel_commit_{sha}.json"
        dest = FULL / key
        url = f"https://api.github.com/repos/torvalds/linux/commits/{sha}"
        if not dest.exists() or "--force" in sys.argv:
            if not fetch(url, dest):
                failed.append(key)
                continue
        data = dest.read_bytes()
        try:
            obj = json.loads(data)
            subject = obj["commit"]["message"].split("\n")[0]
            author_date = obj["commit"]["author"]["date"][:10]
        except Exception:
            failed.append(key)
            continue
        rows.append({
            "key": key, "kind": "commit", "url": url,
            "bytes": str(len(data)),
            "sha256": hashlib.sha256(data).hexdigest(),
            "fetched_at": today,
            "purpose": f"{purpose}｜作者日期 {author_date}｜标题 {subject}",
        })

    rows.sort(key=lambda r: r["key"])
    with MANIFEST.open("w", newline="", encoding="utf-8") as f:
        w = csv.DictWriter(f, fieldnames=["key", "kind", "url", "bytes", "sha256", "fetched_at", "purpose"])
        w.writeheader()
        w.writerows(rows)

    print(f"已登记 {len(rows)} 项资料 → {MANIFEST.relative_to(ROOT)}")
    if failed:
        print(f"取回失败 {len(failed)} 项：{', '.join(failed)}", file=sys.stderr)
        return 1
    return 0


if __name__ == "__main__":
    sys.exit(main())
