#!/usr/bin/env python3
"""抓取 GitHub 上的渲染结果，核对锚点与图片是否真的可用。

为什么需要这一步。本地 Markdown 预览器与 GitHub 的渲染管线不同：GitHub 生成标题锚点时
会把编号一并计入（`### 5.2 E06：…` 的锚点是 `52-e06…` 而不是 `e06…`），因此在本地看起来
完好的跨文件链接，发布后可能全是死链——本仓库首次发布时就有 3 条这样的链接
（`audit/self_review_log.csv` 第 6 轮）。静态检查看不出来，只能抓真实渲染结果。

这一步不进 CI：CI 跑的时候当前提交往往还没被 GitHub 渲染出来。发布后手动跑一次。

用法：
    python3 scripts/check_rendered.py [owner/repo] [branch]
"""
from __future__ import annotations

import re
import subprocess
import sys
from pathlib import Path

ROOT = Path(__file__).resolve().parent.parent
REPO = sys.argv[1] if len(sys.argv) > 1 else "hansbug-research/cross-arch-container-build-study"
BRANCH = sys.argv[2] if len(sys.argv) > 2 else "main"
DOCS = ["report.md", "README.md", "keeper/README.md", "audit/corrections.md", "sources/quotes.md"]


def fetch(url: str) -> str:
    r = subprocess.run(["curl", "-sL", "--max-time", "60", url], capture_output=True, text=True)
    return r.stdout


def main() -> int:
    problems: list[str] = []

    rendered_ids: dict[str, set[str]] = {}
    for doc in DOCS:
        html = fetch(f"https://github.com/{REPO}/blob/{BRANCH}/{doc}")
        if not html:
            problems.append(f"{doc}: 抓取失败")
            continue
        rendered_ids[doc] = set(re.findall(r'id="user-content-([^"]+)"', html))
        if "Unable to render" in html:
            problems.append(f"{doc}: GitHub 报告渲染失败")
        print(f"{doc}: 渲染出 {len(rendered_ids[doc])} 个标题锚点")

    # 跨文件与同文件锚点
    for doc in DOCS:
        src = (ROOT / doc).read_text(encoding="utf-8")
        for m in re.finditer(r'\]\(([^)\s]*?)#([^)\s]+)\)', src):
            target, anchor = m.group(1), m.group(2)
            key = target if target else doc
            if key.startswith(("http://", "https://")):
                continue
            key = key.lstrip("./")
            if key not in rendered_ids:
                continue
            if anchor not in rendered_ids[key]:
                problems.append(f"{doc} → {key}#{anchor} 锚点不存在")

    # 图片
    for p in sorted((ROOT / "figures").glob("*.png")):
        url = f"https://raw.githubusercontent.com/{REPO}/{BRANCH}/figures/{p.name}"
        code = subprocess.run(["curl", "-s", "-o", "/dev/null", "-w", "%{http_code}",
                               "--max-time", "45", url], capture_output=True, text=True).stdout
        if code != "200":
            problems.append(f"figures/{p.name}: HTTP {code}")
    print(f"figures/: {len(list((ROOT / 'figures').glob('*.png')))} 张图已探测")

    if problems:
        print("\n发现问题：")
        for x in problems:
            print("  -", x)
        return 1
    print("\n全部锚点与图片在 GitHub 渲染结果上均有效")
    return 0


if __name__ == "__main__":
    sys.exit(main())
