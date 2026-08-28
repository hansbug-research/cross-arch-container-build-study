# x86_64 上的跨架构容器编译研究

> 实验日 **2026-08-28** ｜ 实验 **25 个**（全部可独立重跑，原始输出逐字落盘）｜ 图 **8 张** ｜ 可复算表 **10 张** ｜ 机器核对断言 **192 条**（`python3 scripts/verify.py`）｜ 一手资料 **25 项** ｜ 自查并记录的自身错误 **10 条**

在一台 x86_64 机器上跑 aarch64 与 loongarch64 容器，并在里面完成 C、C++、Rust 与 PyPI manylinux wheel 的**完整构建**。判据不是「命令没报错」，而是产物的 `readelf` 机器类型、架构宏、运行结果数值、wheel 平台标签与安装后 import 是否成功。

**完整报告：[`report.md`](report.md)**

---

## 主要结论

| # | 结论 | 证据 |
|---|---|---|
| 1 | **两个架构都能完成完整构建。** C、C++20、Rust（含 crates.io 依赖）、manylinux wheel（含 `auditwheel repair` 与非白名单库 graft）全部通过 | [§7](report.md#7-工具链实测)、图 6 |
| 2 | **「binfmt_misc 是全局资源」这句话需要按内核版本分段。** 自 **v6.7** 起它按 user namespace 归属；v5.18–v6.6 的 `fs/binfmt_misc.c` 内 `current_user_ns` 出现次数恒为 0 | [§4.1](report.md#41-per-user-namespace-语义落在-v67)、图 3 |
| 3 | **查找会回退父命名空间——但只回退到「第一个非 NULL 的实例」为止。** 「不回退父 ns」是流行的误解，我们自己也曾这样推断 | [§4.2](report.md#42-查找找的是非-null不是非空)、图 1 |
| 4 | **失效的真正机制是遮蔽。** 容器 user namespace 内**任何一次挂载**（哪怕不注册任何 handler）都会留下一个永不释放的空实例，使宿主注册从此不可见 | [§5.2](report.md#52-e06一次挂载就够了不需要注册任何东西) |
| 5 | **在 rootless Docker 上不要执行 `docker run --privileged tonistiigi/binfmt --install ...`。** 它自报成功，容器退出后同一守护进程即报 `"emulators": null`，把可用环境变成不可用环境 | [§5.3](report.md#53-e07社区标准命令的净效果是把可用变成不可用) |
| 6 | **遮蔽的寿命等于 user namespace 的寿命。** 重启 rootless dockerd 即可恢复 | [§5.4](report.md#54-e08遮蔽的寿命等于-user-namespace-的寿命) |
| 7 | **有 root 就装宿主包，没 root 才用 keeper。** 宿主装包在干净 namespace 上本来就够用；keeper 用于无宿主 root 或不便重启 dockerd 的情形 | [§6](report.md#6-两条可用路径与选择依据)、图 8 |
| 8 | **显式调用 qemu 当解释器这条绕路不能用于编译。** QEMU 把 guest 的 `execve` 直接交给宿主内核，第一次 fork+exec 就断 | [§4.3](report.md#43-qemu-user-不会为-guest-elf-重新拉起自己) |
| 9 | **两个架构的差距不在能不能编译，而在生态。** 官方 pypa 无 loongarch64 镜像、Docker 官方镜像无一覆盖 loong64、cibuildwheel 上游不支持（而 auditwheel 支持） | [§8](report.md#8-生态可得性)、图 7 |
| 10 | **模拟代价在 4.29× 到 11.66× 之间，且随负载类型分化。** 编译与运行两个维度在两个架构上的排序甚至相反 | [§9](report.md#9-性能)、图 4–5 |

## 三处值得单独看的自我修正

这三处都足以让一个看似干净的结论完全反向，全部由本项目自己的对照实验或源码核对检出，完整清单见 [`audit/corrections.md`](audit/corrections.md)：

- **机制解释曾经完全写反。** 从现象反推出「不回退父 ns」，自洽但错误；被 `load_binfmt_misc()` 源码与实验 E05 双重否证。→ `audit/corrections.md` C1
- **一个永远返回 YES 的检查。** E08 第一版读错了进程、又在重启后才读旧 pid，使「userns 是否改变」的比较恒为真。一个永远通过的检查比没有检查更糟，因为它看起来像证据。→ C4
- **测到的是过旧的工具版本。** cibuildwheel 因解释器版本被静默装成 2.x，用它得出的「上游不支持 loongarch64」是弱证据；改用当前版本并直接核对上游源码后结论才站得住。→ C5

## 快速判断你的机器处于哪种状态

下面这条命令不改变任何状态，可以安全反复执行：

```bash
docker run --rm --platform linux/arm64 arm64v8/alpine:3.20 uname -m
# aarch64            → 已经可用
# exec format error  → 不可用，见 report.md §6 的两条路径
```

## 目录结构

```
report.md                     报告正文（问题 → 环境 → 方法 → 机制 → 实验 → 方案 → 实测 → 生态 → 性能 → 局限）
raw/                          实验原始输出，只写不改
  eNN_*.log                     每个实验的完整 stdout+stderr，含脚本正文、退出码、耗时
  meta/eNN_*.json               实验元数据与日志 SHA-256
  artifacts/                    实验产出的 wheel 文件
derived/
  stats.json                    全部统计量，正文所有数字的唯一来源
  tables/*.csv                  10 张可复算表
figures/*.png                   8 张图
env/                            宿主与 emulator 环境指纹快照
keeper/                         binfmt keeper 的完整可用实现（见 keeper/README.md）
fixtures/                       实验用的被测源码：C / C++ / Rust / 两个 C 扩展 / 基准负载 / Dockerfile
sources/
  manifest.csv                  25 项一手资料的 URL / 字节数 / SHA-256 / 取回日期
  quotes.md                     逐字引文档案 + §9 已撤销的引用 + §10 取了但未引用的资料
audit/
  corrections.md                自查出的 10 条自身错误：错误表述、来源、推翻它的证据、现在的表述
  palette_validation.md         配色校验器输出
  self_review_log.csv           自审各轮的阻塞级发现数
scripts/
  lib.sh                        实验运行库（run_exp / docker_restart / keeper 控制）
  run_all.sh                    按固定顺序执行全部实验；带参数则只跑匹配的实验（幂等）
  experiments/eNN_*.sh          25 个可独立运行的实验脚本
  fetch_sources.py              取回一手资料并记录校验和
  analyze.py                    raw/ → derived/
  plot.py                       derived/ → figures/
  verify.py                     正文 × derived/ 的 192 条断言核对
  check_rendered.py             抓 GitHub 渲染结果核对锚点与图片（发布后手动跑）
CLAUDE.md                       工作约定 + Code Review Rules
AGENTS.md                       → CLAUDE.md 的符号链接（同一份约定，不在两处维护）
REVIEW.md                       本仓库自身的评审规则
CITATION.cff                    引用信息，GitHub 据此渲染 "Cite this repository"
```

## 复现

**离线重算**（不需要 Docker、不需要网络，从落盘的实验日志出发）：

```bash
python3 scripts/analyze.py    # raw/ → derived/stats.json + derived/tables/*.csv
python3 scripts/plot.py       # derived/ → figures/*.png
python3 scripts/verify.py     # 正文里的每个数字 vs 落盘数据
```

依赖：Python 3.10+、`matplotlib`、CJK 字体（`Noto Sans CJK SC` 或等价）。

**重跑实验**（会产生新的实验日，数值将与本文不同）：

```bash
./scripts/run_all.sh          # 全部 25 个，本机约 20 分钟
./scripts/run_all.sh e05      # 只跑 ID 匹配 e05 的实验；元数据按实验分文件，重跑是幂等的
REPEATS=9 ./scripts/run_all.sh e24   # 提高性能基准的重复次数
```

前置条件：

- x86_64 Linux，内核 **≥ 6.7**（更早的内核不会出现本报告 §5 描述的现象）
- **rootless Docker**（本报告的核心内容只对 rootless 场景成立）
- 宿主 `qemu-user-static` 与 `binfmt-support`（E01–E03 会记录其版本；E09 的 keeper 路径不需要它们）
- 能访问 `raw.githubusercontent.com`、`api.github.com`、`quay.io`、`ghcr.io`、`mirrors.loong64.com`
- 注意 [§3.5 的网络前提](report.md#35-网络前提会影响可复现性)：loongarch64 容器内的 apt 需绕开代理，cargo 需走国内镜像

**取回一手资料**（核对引文用）：

```bash
python3 scripts/fetch_sources.py            # 写入 sources/fulltext/（不入库）并更新 manifest.csv
python3 scripts/fetch_sources.py --force    # 强制重新下载，可用于比对校验和是否漂移
```

## 可审计性约定

1. **正文中的每个测量值都必须来自 `derived/stats.json`**，由 `scripts/verify.py` 逐条比对；断言总数本身也被核对（正文声明的条数必须等于实际执行的条数）。
2. **`raw/` 只写不改。** 那是实验的完整原始输出；数据有问题就改实验脚本并重跑该实验，不修补日志。
3. **每条外部事实必须先在 `sources/quotes.md` 登记逐字原文**，来源限于源码、提交说明与官方文档；定位不到的一律撤销并记入该文件 §9（本次撤销 3 条）。
4. **实验必须自带对照。** 只报「成功了」不算证据——[§5](report.md#5-机制四态受控实验) 的四个实验是同一个变量的四种取值，宿主状态全程复核。
5. **被推翻的结论与自身缺陷留在文档里**，见 [`audit/corrections.md`](audit/corrections.md)。这些是可靠性的凭据，不是瑕疵。
6. **未查明的事情写明未查明**，不用似是而非的原因填补，见 [§10](report.md#10-局限与未查明事项)。

## 局限

**全部数据来自单机、单次配置**（Ubuntu 24.04.3 LTS，内核 6.8.0-137-generic，rootless Docker 29.7.1）。§5 的整套现象**只对 rootless Docker 且内核 ≥ 6.7 成立**；本机系统级 `docker.service` 处于 masked 状态，因此没有做 rootful 对照——「rootful 不受影响」是从源码语义推出的，不是实测的。性能倍率随负载类型变化，方向已在 §9 末尾标注。镜像可得性是一次时间截面。探索阶段那次最初失败的触发原因**未能查明**，报告不声称知道它是什么。详见 [§10](report.md#10-局限与未查明事项)。

## 引用

根目录的 `CITATION.cff` 采用 Citation File Format 1.2.0，GitHub 会解析它并在首页右侧渲染 **"Cite this repository"**。

**引用时请注明实验日与提交哈希**：全部数值绑定在一次具体的实验运行上，重新运行 `scripts/run_all.sh` 会得到不同的数值。

## 许可

数据与代码按 MIT 许可提供。第三方源码与文档全文不随本仓库分发，仅提供 URL 与 SHA-256 校验和（`sources/manifest.csv`）。qemu 静态 emulator 二进制同样不分发，用 `keeper/fetch-qemu.sh` 现取。
