#!/usr/bin/env python3
"""derived/ → figures/。

出图规范（与 audit/palette_validation.md 一并构成本仓库的可视化纪律）：
分类色按固定槽位顺序取用、从不循环生成；绝不使用双 y 轴；细标记 + 发丝实线网格；
系列数 ≥2 时图例必备；因调色板在浅色画布上有 3 个槽位低于 3:1 对比度，校验器要求
「relief」——因此每个标记都直接标注数值，并且 derived/tables/ 提供等价的表格视图。
图表标题写结论，不写「XX 分布图」。
"""
from __future__ import annotations

import csv
import json
from pathlib import Path

import matplotlib
matplotlib.use("Agg")
import matplotlib.pyplot as plt
from matplotlib.patches import FancyArrowPatch, FancyBboxPatch

ROOT = Path(__file__).resolve().parent.parent
DER = ROOT / "derived"
TAB = DER / "tables"
FIG = ROOT / "figures"
FIG.mkdir(exist_ok=True)

# ---- 设计令牌（浅色画布；PNG 在 GitHub 深色主题下作为浅色卡片呈现）----
SURFACE = "#fcfcfb"
INK = "#0b0b0b"
INK2 = "#52514e"
MUTED = "#898781"
GRID = "#e1e0d9"
BASE = "#c3c2b7"
C = ["#2a78d6", "#eb6834", "#1baf7a", "#eda100"]   # 分类槽位，固定顺序
OK = "#1baf7a"
BAD = "#d03b3b"
SEQ = ["#86b6ef", "#3987e5", "#1c5cab", "#0d366b"]

plt.rcParams.update({
    "font.family": "sans-serif",
    "font.sans-serif": ["Noto Sans CJK SC", "Noto Sans CJK JP", "Droid Sans Fallback", "DejaVu Sans"],
    "axes.unicode_minus": False,
    "figure.facecolor": SURFACE, "axes.facecolor": SURFACE, "savefig.facecolor": SURFACE,
    "axes.edgecolor": BASE, "axes.labelcolor": INK2, "axes.titlecolor": INK, "text.color": INK,
    "xtick.color": MUTED, "ytick.color": MUTED, "xtick.labelcolor": INK2, "ytick.labelcolor": INK2,
    "grid.color": GRID, "grid.linewidth": 0.7, "grid.linestyle": "-",
    "axes.grid": False, "axes.spines.top": False, "axes.spines.right": False,
    "legend.frameon": False, "figure.dpi": 160, "savefig.dpi": 160,
    "savefig.bbox": "tight", "font.size": 10.5,
})

S = json.loads((DER / "stats.json").read_text(encoding="utf-8"))


def table(name: str) -> list[dict]:
    with (TAB / name).open(encoding="utf-8") as f:
        return list(csv.DictReader(f))


def save(fig, name: str) -> None:
    fig.savefig(FIG / name)
    plt.close(fig)
    print(f"  {name}")


def wrap(text: str, width: int) -> str:
    """按显示宽度折行（CJK 字符计 2）。matplotlib 不折行，长标签必须自己拆。

    以词元为单位：CJK 与空白各自成元，连续的 ASCII 串（标识符、镜像名、路径）作为
    一个整体，避免把 `tonistiigi/binfmt` 从中间劈开。
    """
    tokens: list[str] = []
    buf = ""
    for ch in text:
        if ord(ch) > 0x2E80 or ch.isspace():
            if buf:
                tokens.append(buf); buf = ""
            tokens.append(ch)
        else:
            buf += ch
    if buf:
        tokens.append(buf)

    # 避头尾：收尾标点不能起一行（并进前一元），起始标点不能收一行（并进后一元）
    TAIL = "、。，；：）】」』》？！%"
    HEAD = "（【「『《"
    merged: list[str] = []
    pending = ""
    for tk in tokens:
        if len(tk) == 1 and tk in TAIL and merged:
            merged[-1] += tk
            continue
        if len(tk) == 1 and tk in HEAD:
            pending += tk
            continue
        merged.append(pending + tk)
        pending = ""
    if pending:
        merged.append(pending) if not merged else merged.__setitem__(-1, merged[-1] + pending)
    tokens = merged

    def dw(t: str) -> int:
        return sum(2 if ord(c) > 0x2E80 else 1 for c in t)

    lines: list[str] = []
    line, w = "", 0
    for tk in tokens:
        tw = dw(tk)
        if w + tw > width and line.strip():
            lines.append(line.rstrip()); line, w = "", 0
            if tk.isspace():
                continue
        line += tk; w += tw
    if line.strip():
        lines.append(line.rstrip())
    return "\n".join(lines)


def box(ax, x, y, w, h, text, fc, ec, tc=INK, fs=9.5, lw=1.2, ls="-"):
    ax.add_patch(FancyBboxPatch((x, y), w, h, boxstyle="round,pad=0.012,rounding_size=0.02",
                                linewidth=lw, edgecolor=ec, facecolor=fc, linestyle=ls))
    ax.text(x + w / 2, y + h / 2, text, ha="center", va="center", fontsize=fs, color=tc, linespacing=1.45)


def arrow(ax, p0, p1, color=INK2, lw=1.6, style="-|>", rad=0.0):
    ax.add_patch(FancyArrowPatch(p0, p1, arrowstyle=style, mutation_scale=13,
                                 linewidth=lw, color=color,
                                 connectionstyle=f"arc3,rad={rad}", shrinkA=2, shrinkB=2))


# ══════════════════════════════════════════ 图 1：查找机制
def fig01() -> None:
    fig, axes = plt.subplots(1, 3, figsize=(13.6, 4.6))
    # kind: "walk" 向上回退命中父链；"shadow" 空实例遮蔽；"hit" 在本层命中
    scenes = [
        ("A. 容器 userns 从未挂载过 binfmt_misc\n→ 向上回退，命中宿主注册（E05）",
         None, "walk", OK, "handler 命中\n外架构可运行"),
        ("B. 容器 userns 里挂载过一次 binfmt_misc\n→ 空实例立即返回，父链不再被访问（E06/E07）",
         "空实例（0 个 handler）", "shadow", BAD, "ENOEXEC\nexec format error"),
        ("C. keeper 常驻持有挂载并注册\n→ 在本层命中，不需要上溯（E09）",
         "keeper 实例（%d 个 handler）" % len(S["e09_registered_arches"]), "hit", OK, "handler 命中\n外架构可运行"),
    ]
    for ax, (title, child_inst, kind, verdict, verdict_txt) in zip(axes, scenes):
        ax.set_xlim(0, 1); ax.set_ylim(0, 1); ax.axis("off")
        ax.set_title(title, fontsize=10, color=INK, pad=12, linespacing=1.5)
        edge = BASE if child_inst is None else (BAD if kind == "shadow" else OK)
        box(ax, 0.06, 0.58, 0.88, 0.21,
            "容器 / dockerd 所在 user namespace\n" + (child_inst if child_inst else "（无 binfmt_misc 实例）"),
            "#ffffff", edge, fs=9)
        box(ax, 0.06, 0.10, 0.88, 0.21,
            "init_user_ns → init_binfmt_misc\n宿主 qemu-user-static 的 %d 个 handler"
            % S["host_binfmt_qemu_handler_count"], "#ffffff", BASE, fs=9)
        if kind == "walk":
            arrow(ax, (0.30, 0.58), (0.30, 0.315), color=INK2)
            ax.text(0.345, 0.445, "user_ns = user_ns->parent\n沿父链上溯（最多 32 层）",
                    fontsize=8.4, color=INK2, va="center", linespacing=1.4)
        elif kind == "shadow":
            arrow(ax, (0.30, 0.58), (0.30, 0.315), color=MUTED, lw=1.3, style="-")
            ax.plot([0.245, 0.355], [0.49, 0.40], color=BAD, lw=2.2)
            ax.plot([0.245, 0.355], [0.40, 0.49], color=BAD, lw=2.2)
            ax.text(0.385, 0.445, "遍历在第一层就返回，\n父链永不被访问",
                    fontsize=8.4, color=BAD, va="center", linespacing=1.4)
        else:  # hit
            ax.text(0.30, 0.445, "父链不参与：本层实例非 NULL，\n查找到此为止",
                    fontsize=8.4, color=MUTED, va="center", ha="left", linespacing=1.4)
            ax.plot([0.10, 0.28], [0.445, 0.445], color=BASE, lw=1.2, linestyle=(0, (4, 3)))
        box(ax, 0.06, 0.845, 0.88, 0.12, verdict_txt, "#ffffff", verdict, tc=verdict, fs=9.5, lw=1.6)
    fig.suptitle("load_binfmt_misc() 找的是「第一个非 NULL 的实例」而不是「第一个非空的实例」——"
                 "一次挂载就足以永久遮蔽宿主注册",
                 fontsize=12.5, color=INK, y=1.045)
    save(fig, "fig01_binfmt_lookup_mechanism.png")


# ══════════════════════════════════════════ 图 2：四态对照
def fig02() -> None:
    rows = table("t02_binfmt_mechanism.csv")
    fig, ax = plt.subplots(figsize=(13.2, 3.9))
    ax.set_xlim(0, len(rows)); ax.set_ylim(0, 3.10); ax.axis("off")
    for i, r in enumerate(rows):
        ok = r["aarch64_result"] == "OK"
        col = OK if ok else BAD
        box(ax, i + 0.045, 2.02, 0.91, 0.90,
            f'{r["experiment"]}\n' + wrap(r["user_namespace_precondition"], 30),
            "#ffffff", BASE, fs=8.6)
        box(ax, i + 0.045, 1.10, 0.91, 0.80,
            '容器 userns 实例状态\n' + wrap(r["container_instance_state"], 30),
            "#ffffff", MUTED, tc=INK2, fs=8.6)
        box(ax, i + 0.045, 0.12, 0.91, 0.86,
            f'aarch64: {r["aarch64_result"]}\nloongarch64: {r["loongarch64_result"]}\n'
            f'宿主 handler: {r["host_qemu_handlers"]} 个（全程未变）',
            "#ffffff", col, tc=col, fs=8.8, lw=1.7)
        if i < len(rows) - 1:
            arrow(ax, (i + 0.97, 0.55), (i + 1.03, 0.55), color=MUTED, lw=1.3)
    ax.set_title("宿主注册数全程不变，可用性却在四态间翻转两次——变量是容器 user namespace 里有没有实例，"
                 "不是宿主装没装 qemu", fontsize=12, color=INK, pad=16)
    save(fig, "fig02_four_state_experiment.png")


# ══════════════════════════════════════════ 图 3：内核版本二分
def fig03() -> None:
    rows = table("t03_kernel_version_bisect.csv")
    tags = [r["kernel_tag"] for r in rows]
    refs = [int(r["user_ns_references"]) for r in rows]
    lines = [int(r["file_lines"]) for r in rows]
    first = S["kernel_perusrns_first_tag"]
    fig, (a1, a2) = plt.subplots(2, 1, figsize=(9.6, 5.6), sharex=True,
                                 gridspec_kw={"hspace": 0.18})
    cols = [C[0] if r == 0 else C[1] for r in refs]
    a1.bar(tags, refs, color=cols, width=0.62)
    for x, v in zip(tags, refs):
        a1.text(x, v + 0.16, str(v), ha="center", va="bottom", fontsize=9, color=INK2)
    a1.set_ylabel("fs/binfmt_misc.c 中\n`user_namespace` 引用次数", fontsize=9, linespacing=1.5, labelpad=8)
    a1.set_ylim(0, max(refs) * 1.34)
    a1.yaxis.grid(True)
    a1.set_axisbelow(True)
    a2.plot(tags, lines, marker="o", markersize=5.5, linewidth=2.0, color=C[0])
    for x, v in zip(tags, lines):
        a2.annotate(str(v), (x, v), textcoords="offset points", xytext=(0, 7),
                    ha="center", fontsize=8.6, color=INK2)
    a2.set_ylabel("文件行数", fontsize=9.5)
    a2.set_ylim(min(lines) * 0.94, max(lines) * 1.09)
    a2.yaxis.grid(True); a2.set_axisbelow(True)
    for ax in (a1, a2):
        ax.axvline(tags.index(first) - 0.5, color=BAD, linewidth=1.6, linestyle="-", zorder=0, alpha=0.85)
    a1.text(tags.index(first) - 0.66, max(refs) * 1.13, f"per-userns 语义自 {first} 起  →",
            fontsize=9.5, color=BAD, va="center", ha="right")
    fig.suptitle(f"per-user-namespace 的 binfmt_misc 落在 {first}，不是社区文章常说的 5.19——"
                 f"v5.18 至 v6.6 的该文件内引用数恒为 0",
                 fontsize=12, color=INK, y=0.985)
    save(fig, "fig03_kernel_version_bisect.png")


# ══════════════════════════════════════════ 图 4/5：性能
def _bench_fig(metric: str, fname: str, ylabel: str, title: str) -> None:
    b = S["bench"]
    order = ["native_x86_64", "qemu_aarch64", "qemu_loong64"]
    labels = ["native x86_64\n(manylinux_2_28_x86_64)", "QEMU aarch64\n(manylinux_2_28_aarch64)",
              "QEMU loongarch64\n(manylinux_2_38_loongarch64)"]
    med = [b[k][f"{metric}_median_ms"] for k in order]
    raw = [b[k][f"{metric}_ms"] for k in order]
    slow = [b[k][f"{metric}_slowdown"] for k in order]
    fig, ax = plt.subplots(figsize=(8.8, 4.7))
    xs = range(len(order))
    ax.bar(xs, med, color=[C[0], C[1], C[2]], width=0.5, zorder=2)
    for i, samples in enumerate(raw):
        ax.scatter([i] * len(samples), samples, s=17, facecolor="#ffffff",
                   edgecolor=INK2, linewidth=1.0, zorder=4)
    top = max(max(r) for r in raw)
    for i, (m, s_, samples) in enumerate(zip(med, slow, raw)):
        # 标签放在该平台最高的一次测量之上，避免压住散点
        ax.text(i, max(samples) + top * 0.035, f"中位 {m} ms\n{s_}×", ha="center", va="bottom",
                fontsize=10, color=INK, linespacing=1.35)
    ax.set_xticks(list(xs)); ax.set_xticklabels(labels, fontsize=9, linespacing=1.4)
    ax.set_ylabel(ylabel, fontsize=9.5)
    ax.set_ylim(0, top * 1.34)
    ax.yaxis.grid(True); ax.set_axisbelow(True)
    ax.set_title(title, fontsize=12, color=INK, pad=14)
    ax.text(0.995, 0.965, f"空心点为 {S['bench_repeats']} 次重复的单次测量", transform=ax.transAxes,
            ha="right", va="top", fontsize=8.6, color=MUTED)
    save(fig, fname)


def fig04() -> None:
    _bench_fig("compile", "fig04_compile_slowdown.png", "gcc -O2 编译 3204 行源文件耗时（毫秒，越低越好）",
               f'模拟层翻译编译器自身的代价：aarch64 慢 {S["bench_compile_slowdown_arm64"]}×、'
               f'loongarch64 慢 {S["bench_compile_slowdown_loong64"]}×')


def fig05() -> None:
    _bench_fig("runtime", "fig05_runtime_slowdown.png", "编译产物热循环运行耗时（毫秒，越低越好）",
               f'模拟层翻译编译产物的代价：aarch64 慢 {S["bench_runtime_slowdown_arm64"]}×、'
               f'loongarch64 慢 {S["bench_runtime_slowdown_loong64"]}×')


# ══════════════════════════════════════════ 图 6：能力矩阵
def fig06() -> None:
    rows = table("t01_arch_support_matrix.csv")
    fig, ax = plt.subplots(figsize=(11.4, 0.52 * len(rows) + 1.9))
    n = len(rows)
    ax.set_xlim(0, 3.4); ax.set_ylim(0, n + 0.9); ax.axis("off")
    ax.text(0.02, n + 0.42, "能力项", fontsize=10, color=INK2, va="center")
    ax.text(2.10, n + 0.42, "aarch64", fontsize=10.5, color=INK, va="center", ha="center")
    ax.text(2.78, n + 0.42, "loongarch64", fontsize=10.5, color=INK, va="center", ha="center")
    ax.text(3.26, n + 0.42, "证据", fontsize=10, color=INK2, va="center", ha="center")
    for i, r in enumerate(rows):
        y = n - i - 0.5
        ax.text(0.02, y, r["capability"], fontsize=9.6, color=INK, va="center")
        for x, key in ((2.10, "aarch64"), (2.78, "loongarch64")):
            yes = r[key] == "YES"
            col = OK if yes else BAD
            ax.add_patch(FancyBboxPatch((x - 0.30, y - 0.185), 0.60, 0.37,
                                        boxstyle="round,pad=0.008,rounding_size=0.05",
                                        linewidth=1.3, edgecolor=col, facecolor="#ffffff"))
            ax.text(x, y, "可用" if yes else "不可用", fontsize=9.2, color=col, ha="center", va="center")
        ax.text(3.26, y, r["evidence"], fontsize=8.6, color=MUTED, ha="center", va="center")
        if i < n - 1:
            ax.plot([0.0, 3.4], [y - 0.5, y - 0.5], color=GRID, lw=0.7, zorder=0)
    ax.set_title("两条路径的差距不在能不能编译，而在生态是否提供官方镜像与上游工具支持",
                 fontsize=12, color=INK, pad=16)
    save(fig, "fig06_support_matrix.png")


# ══════════════════════════════════════════ 图 7：镜像可得性
def fig07() -> None:
    rows = table("t05_image_availability.csv")
    fig, ax = plt.subplots(figsize=(11.8, 0.42 * len(rows) + 1.8))
    n = len(rows)
    ax.set_xlim(0, 1); ax.set_ylim(-0.6, n + 0.4); ax.axis("off")
    for i, r in enumerate(rows):
        y = n - i - 1
        avail = r["result"] == "AVAILABLE"
        col = OK if avail else BAD
        ax.plot([0.012], [y], marker="o", markersize=8, color=col, zorder=3)
        ax.text(0.035, y, r["image"], fontsize=9.1, color=INK, va="center", family="monospace")
        if avail:
            archs = r["architectures"].split()
            has_loong = r["has_loong64"] == "YES"
            txt = f'{len(archs)} 个架构' + ('，含 loong64' if has_loong else '')
            ax.text(0.985, y, txt, fontsize=8.8, color=(OK if has_loong else INK2),
                    va="center", ha="right")
        else:
            ax.text(0.985, y, r["error_head"][:52] or "不可得", fontsize=8.4, color=BAD,
                    va="center", ha="right")
    ax.set_title(f'探测 {S["image_probe_count"]} 个镜像：官方 pypa 没有 loongarch64 镜像、'
                 f'loongnix 自建 registry 已失效；含 loong64 的可用镜像共 {S["image_with_loong64_count"]} 个，'
                 f'全部来自 {" 与 ".join(S["image_loong64_namespaces"])}',
                 fontsize=11.5, color=INK, pad=16)
    save(fig, "fig07_image_availability.png")


# ══════════════════════════════════════════ 图 8：keeper 韧性
def fig08() -> None:
    rows = table("t08_keeper_resilience.csv")
    n = len(rows)
    fig, ax = plt.subplots(figsize=(12.4, 0.98 * n + 1.9))
    ax.set_xlim(-0.012, 1.018)            # 留出圆角框的 pad，否则最右一列会被裁掉
    ax.set_ylim(-0.25, n + 0.75)          # 顶部留出表头行
    ax.axis("off")
    COLS = ((0.005, 0.335), (0.375, 0.245), (0.645, 0.350))   # (x, width)
    for label, (x, w) in zip(("场景", "预期", "实测（绿＝与预期一致）"), COLS):
        ax.text(x + w / 2, n + 0.40, label, fontsize=9.8, color=INK2, ha="center", va="center")
    for i, r in enumerate(rows):
        y = n - i - 1
        passed = r["pass"] == "True"
        col = OK if passed else BAD
        box(ax, COLS[0][0], y + 0.10, COLS[0][1], 0.66, wrap(r["scenario"], 34),
            "#ffffff", BASE, fs=9.2)
        arrow(ax, (COLS[0][0] + COLS[0][1] + 0.004, y + 0.43),
              (COLS[1][0] - 0.004, y + 0.43), color=MUTED, lw=1.3)
        box(ax, COLS[1][0], y + 0.10, COLS[1][1], 0.66, wrap(r["expectation"], 26),
            "#ffffff", MUTED, tc=INK2, fs=9.0)
        arrow(ax, (COLS[1][0] + COLS[1][1] + 0.004, y + 0.43),
              (COLS[2][0] - 0.004, y + 0.43), color=MUTED, lw=1.3)
        box(ax, COLS[2][0], y + 0.10, COLS[2][1], 0.66, wrap(r["observed"], 32),
            "#ffffff", col, tc=col, fs=9.2, lw=1.6)
    ax.set_title("keeper 的注册随引用计数消亡，也随 --restart always 自动重建——"
                 "包括 dockerd 重启导致 user namespace 重建的情形",
                 fontsize=12, color=INK, pad=26)
    save(fig, "fig08_keeper_resilience.png")


def main() -> None:
    print("出图：")
    for fn in (fig01, fig02, fig03, fig04, fig05, fig06, fig07, fig08):
        fn()
    print(f"完成，共 {len(list(FIG.glob('*.png')))} 张 → figures/")


if __name__ == "__main__":
    main()
