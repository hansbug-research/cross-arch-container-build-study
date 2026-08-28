# x86_64 上的跨架构容器编译：binfmt_misc 的 per-user-namespace 语义、rootless Docker 的失效与恢复，与 aarch64 / loongarch64 工具链实测

> 实验日 **2026-08-28** ｜ 实验 **25 个**（全部可独立重跑，原始输出逐字落盘）｜ 图 **8 张** ｜ 可复算表 **10 张** ｜ 机器核对断言 **192 条**（`python3 scripts/verify.py`）｜ 一手资料 **25 项**（内核源码与提交、QEMU 源码、上游工具源码，逐字引文见 `sources/quotes.md`）｜ 自查并记录的自身错误 **10 条**（`audit/corrections.md`）

---

## 摘要

问题很具体：在一台 x86_64 机器上，能不能跑 aarch64 与 loongarch64 的容器，并在里面完成 C、C++、Rust 与 PyPI manylinux wheel 的完整构建？答案是能，两条路径都在本机跑通了，判据不是「命令没报错」而是产物的 `readelf` 机器类型、架构宏、运行结果数值、wheel 平台标签与安装后 import 是否成功。

但真正值得写成报告的不是这个答案，而是通往答案途中撞上的一堵墙，以及这堵墙背后被广泛误述的机制。探索阶段遇到的现象是：宿主机装好 `qemu-user-static`、`/proc/sys/fs/binfmt_misc` 里明明白白躺着 29 个 handler，rootless 容器里跑 aarch64 二进制却是 `exec format error`（**那一次失败的触发原因最终没能查明，见 §10**；下文 E05 会说明这并非 rootless 的默认状态）。社区对这类现象的标准解释是「`binfmt_misc` 是全局资源，容器和宿主共用一份」，标准处方是 `docker run --privileged --rm tonistiigi/binfmt --install all`。**这个解释在 Linux 6.7 之后不再准确，而这个处方在 rootless Docker 上不但不解决问题，它本身就会制造问题。**

我们把机制追到了内核源码。自 Linux **v6.7** 起（逐版本二分见 §4.1，v5.18 至 v6.6 的 `fs/binfmt_misc.c` 内 `current_user_ns` 出现次数恒为 0），`binfmt_misc` 的实例按 user namespace 归属。查找函数 `load_binfmt_misc()` **会**沿父 namespace 链向上遍历并回退到初始命名空间的静态实例——所以「不回退父 ns」这个流行推断是错的，我们自己也曾这样推断（`audit/corrections.md` C1）。真正的机制是：**它找的是「第一个非 NULL 的实例」，不是「第一个非空的实例」**。而实例在某个 user namespace 内**第一次挂载** `binfmt_misc` 时惰性分配，此后只随该 namespace 一起消亡；条目（handler）却在超级块拆除时就被释放。两者寿命不同，缝隙就在这里：**任何一次「挂载—注册—退出」之后，该 namespace 会留下一个永不释放的空实例，它让父链从此不再被访问。**

四个受控实验把这条因果链钉死，宿主机的 29 个 handler 全程一个没变（§5、图 2）。E05：全新的 RootlessKit user namespace 上，只靠宿主装包，aarch64 与 loongarch64 都能跑，嵌套 exec 正常——**宿主注册本来就是有效的**。E06：在同一个 namespace 里挂载一次 `binfmt_misc`、**一个 handler 都不注册**、容器退出，此后两个架构全部 `ENOEXEC`，重试三次均失败。E07：把 E06 的「挂载」换成社区标准命令 `tonistiigi/binfmt --install`，它自报 `installing: arm64 OK`，容器退出后立刻再查，同一个守护进程报 `"emulators": null`，两个架构同样全部 `ENOEXEC`——**这条被到处引用的命令，在 rootless Docker 上把一个可用的环境变成了不可用的环境**。E08：重启 rootless dockerd（RootlessKit 的 user namespace 随之重建，inode 由 `user:[4026532675]` 变为另一个值），两个架构恢复可用。

据此给出两条路径与选择依据（§6）：有宿主 root 且 namespace 未被遮蔽时，`apt install qemu-user-static` 就够了，什么容器都不用起；没有宿主 root、或遮蔽已发生而不便重启 dockerd 时，用一个常驻的 privileged 容器持有挂载引用并自行注册（本仓库 `keeper/`，emulator 由 `dpkg-deb -x` 解包取得，全程不需要 root）。keeper 的三项韧性都做了实测：删除它注册即消失、`docker restart` 后自动重注册、`systemctl --user restart docker` 导致 namespace 重建后由 `--restart always` 拉起并重注册（§6.2、图 8）。

另一条被证伪的绕路值得单独记一笔：不注册 binfmt，直接把 `qemu-aarch64-static` 当解释器显式调用。单个进程可行（`uname -m` 输出 `aarch64`），但被模拟的 shell 一旦 fork+exec 子进程就断——QEMU v8.2 的 `do_execv()` 把 guest 的 `execve` 参数翻译后**直接交给宿主内核**（`safe_execve`），不会为 guest ELF 重新拉起一份 qemu，源码注释写着 "at the point of execve the process leaves QEMU's control"。编译过程完全建立在 fork+exec 上，因此这条路对本报告的目标是死路（§4.3、E11）。

工具链侧，两个架构的能力矩阵（§7、图 6）在「能不能编译」这一维上完全一致：C（`__aarch64__` / `__loongarch64`，ELF 机器类型 AArch64 / LoongArch）、C++20、Rust（含从 crates.io 拉取依赖后编译）、manylinux wheel（`auditwheel repair` 打出 `manylinux2014_aarch64.manylinux_2_17_aarch64.manylinux_2_28_aarch64` 与 `manylinux_2_36_loongarch64.manylinux_2_38_loongarch64`，安装后 import 成功）全部通过；`auditwheel` 对**白名单外**共享库的 graft 也验证过，删除宿主侧的 `.so` 之后 import 仍然成功，扩展模块的 `RUNPATH` 被改写为 `$ORIGIN/extbundle.libs`——这说明 `patchelf` 这类重度 ELF 操作在模拟环境下同样可靠。

差距全在生态：官方 `quay.io/pypa` 至今没有 loongarch64 镜像；Docker 官方镜像（debian / alpine / gcc / rust / python）全部覆盖 arm64、无一覆盖 loong64；cibuildwheel **4.2.0** 与上游 `main` 的架构枚举里有 `riscv64` 而**没有** loongarch64，直接请求会被拒绝为 `Invalid architecture 'loongarch64'`（而 auditwheel 上游策略里 `loongarch64` 已作为架构键存在）。loongarch64 可用的镜像只有 4 个，来自 `ghcr.io/loong64` 与 `loongarch64` 两个非官方命名空间；网上常被引用的 loongnix 自建 registry 在本次探测中全部返回 `no such manifest`。

性能上，QEMU user-mode 的代价按负载类型分化明显，不能用一个倍率概括：编译（翻译编译器自身）aarch64 慢 **11.66×**、loongarch64 慢 **8.32×**；运行编译产物 aarch64 慢 **4.29×**、loongarch64 慢 **7.78×**（各 5 次重复取中位数，三平台串行、同为 RHEL 系 manylinux 镜像、gcc 大版本一致；图 4、图 5）。

最后是关于本报告自身可靠性的一句话：我们在成文过程中推翻了自己的 2 条结论、查出了自己 7 处脚本与测量缺陷、订正了 1 处对外部事实的误述，全部记录在 `audit/corrections.md`；其中包括一个「永远返回 YES 因而不具备任何证伪能力」的检查。有一件事没能查明并明确写在 §10：探索阶段那次最初的失败，触发遮蔽的具体事件没有留下记录，本报告不声称知道它是什么。

---

## 目录

| 章节 | 内容 |
|---|---|
| [§1 问题](#1-问题) | 要回答什么、判据是什么、边界在哪 |
| [§2 环境](#2-环境) | 宿主、内核、Docker 形态、emulator 版本 |
| [§3 方法](#3-方法) | 实验框架、证据链、复现方式、网络前提 |
| [§4 机制：一手来源](#4-机制一手来源) | 内核版本二分、查找与寿命语义、QEMU 的 execve 处理 |
| [§5 机制：四态受控实验](#5-机制四态受控实验) | E05–E08，遮蔽的产生与消解 |
| [§6 两条可用路径与选择依据](#6-两条可用路径与选择依据) | 宿主装包 / keeper，含可直接照抄的操作步骤 |
| [§7 工具链实测](#7-工具链实测) | C、C++、Rust、manylinux、cibuildwheel、buildx |
| [§8 生态可得性](#8-生态可得性) | 镜像普查与上游工具支持状态 |
| [§9 性能](#9-性能) | 编译与运行两个维度的代价 |
| [§10 局限与未查明事项](#10-局限与未查明事项) | 适用范围、偏差方向、证据缺口 |
| [§11 结论](#11-结论) | |
| [附录](#附录-a实验索引) | 实验索引、图目录、复现清单 |

---

## 1. 问题

### 1.1 要回答什么

委托方的问题是三句话：x86_64 上能不能跑 arm/aarch64 的 Docker 镜像并在里面完成 C/C++/Rust/PyPI manylinux 的编译；有哪些相关技术能做到；loongarch64 是否也能达到类似效果。

这三句话里，「能不能跑镜像」和「能不能完成编译」是两个不同强度的命题，而后者远比前者难。跑一个 `uname -m` 只需要一次 `execve` 成功；跑一次编译需要成千上万次 fork+exec 成功，还需要文件系统、线程、信号、`mmap`、以及 `patchelf` 这类直接改写 ELF 的操作在模拟层下都正确。本报告把判据定在后者，并且刻意不接受「命令返回 0」作为证据。

### 1.2 判据

每一项能力的成立都要求产物层面的硬证据：

| 能力 | 判据 |
|---|---|
| 容器可运行 | `uname -m` 返回目标架构，**且**由 shell 再 fork+exec 一个子进程也成功（嵌套 exec 是分水岭，见 §4.3） |
| C / C++ 编译 | 架构宏正确（`__aarch64__` / `__loongarch64`）、`readelf -h` 的 Machine 字段正确、产物运行后算出的数值正确 |
| Rust | `rustc` 单文件与 `cargo` 含依赖两条路径都通过，产物 ELF 架构正确、运行结果正确 |
| manylinux wheel | `auditwheel show` 判定的平台标签、`repair` 后写入的 WHEEL tags、安装后 `import` 成功并能调用扩展中的 C 函数 |
| auditwheel 真实 graft | 链一个**白名单外**的库，repair 后删除宿主侧的 `.so`，`import` 仍然成功，且 `RUNPATH` 已被改写 |

### 1.3 边界

本报告只研究 **QEMU user-mode 模拟 + binfmt_misc** 这一条技术路线，不研究整机虚拟化（`qemu-system-*`）与交叉编译。理由是这两者都不满足题目里「跑 arm/aarch 的 docker image 并在里面完成编译」这个形式——整机虚拟化跑的不是容器，交叉编译不在目标架构的运行时环境里。§10 会说明什么时候应该改用它们。

全部结论只在 §2 描述的这一台机器上取得，单机、单次配置。凡是可能随环境变化的量，都在 §10 标注了变化方向。

---

## 2. 环境

| 项 | 值 | 来源 |
|---|---|---|
| 内核 | `Linux 6.8.0-137-generic #137-Ubuntu SMP PREEMPT_DYNAMIC Fri Jul 17 20:28:23 UTC 2026 x86_64 GNU/Linux` | E01 |
| 发行版 | Ubuntu 24.04.3 LTS | E01 |
| CPU / 内存 | 11th Gen Intel(R) Core(TM) i7-11700 @ 2.50GHz，16 线程 / 62.6 GiB | E01 |
| binfmt_misc | `CONFIG_BINFMT_MISC=m` | E01 |
| 非特权 userns 限制 | `kernel.apparmor_restrict_unprivileged_userns = 1` | E01 |
| Docker | 29.7.1，**rootless**，存储驱动 overlayfs | E01 |
| 系统级 `docker.service` | masked（本机是 rootless-only，这不是可选配置） | E01 |
| emulator | `qemu-user-static` `1:8.2.2+ds-0ubuntu1.18`，qemu-user 自述版本 8.2.2，42 个 `qemu-<arch>-static` 入口，其中 7 个是别名符号链接（如 `qemu-arm64-static -> qemu-aarch64-static`），不同 emulator 35 个 | E02 |
| loongarch64 emulator | 包内**已提供** | E02 |

两点需要单独说明，因为它们决定了后面所有实验的形态。

**这台机器只有 rootless Docker。** 系统级 `docker.service` 处于 masked 状态。这不是为了做实验而人为制造的条件，而是本机既有配置。rootful Docker 下容器运行在初始 user namespace 里，宿主注册直接可见，本报告 §5 描述的整套现象都不会出现——**这一条是从 §4.2 的源码语义推出的，本机没有 rootful 环境可供对照实测**。所以本报告的核心内容只对 rootless 场景成立，§10 会重申这条边界。

**注册模板带 `F` 标志。** Ubuntu 的 `qemu-user-static` 在 `/usr/lib/binfmt.d/qemu-aarch64.conf` 里给出的 flags 是 `OPF`，实际注册进内核后读回是 `POF`（内核按自己的顺序输出）。`F` 是关键：它让内核**在注册时刻**就打开 interpreter 并持有该文件，因此容器内不需要存在 qemu 二进制。内核文档对此的表述是 "the ``F`` mode opens the binary as soon as the emulation is installed and uses the opened image to spawn the emulator, meaning it is always available once installed, regardless of how the environment changes"（逐字原文见 `sources/quotes.md` §1.7）。另外，Debian 打包把注册用的 interpreter 路径指向 `/usr/libexec/qemu-binfmt/aarch64-binfmt-P`，我们确认了它是一个指向静态 ELF 的符号链接而不是包装脚本（E02）——如果它是脚本，`F` 标志持有的就会是脚本文件，容器内没有 `/bin/sh` 可用时会再次失败。

---

## 3. 方法

### 3.1 实验框架

25 个实验，每个是 `scripts/experiments/eNN_*.sh` 下一个可独立运行的脚本，经 `scripts/lib.sh` 的 `run_exp` 执行。每个实验的完整 stdout+stderr 逐字落到 `raw/eNN_*.log`（含实验 ID、标题、开始/结束时间、执行的脚本正文、退出码、耗时），元数据与日志的 SHA-256 落到 `raw/meta/eNN_*.json`。本次运行 25 个实验全部以 0 退出，累计耗时 1223 秒。

`scripts/analyze.py` 只允许从 `raw/` 解析，产出 `derived/stats.json`（223 个统计量）与 `derived/tables/*.csv`（10 张表）；任何必需模式缺失都会抛异常退出，而不是回落到默认值。`scripts/verify.py` 再把正文里的每个数字与 `stats.json` 逐条比对。这条链上任何一环断裂都会让 CI 变红。

### 3.2 实验必须自带对照

只报「成功了」没有价值。本报告的核心章节 §5 是四个实验对同一个变量取四种值，其余每个实验也都在自己的日志里打印前提状态（例如宿主 handler 数量、当前是否已被遮蔽）。这不是形式主义：E05 与 E06 的差别只有「有没有挂载过一次」，如果不做 E05，E06 的失败会被自然而然地误读成「rootless Docker 用不了宿主注册」——那正是我们自己最初犯的错（`audit/corrections.md` C1）。

### 3.3 顺序依赖

B 组（E05–E08）通过重启 rootless dockerd 来控制 RootlessKit user namespace 的生死，必须严格串行，且 E05 必须跑在任何 privileged 挂载之前，否则遮蔽会污染对照。`scripts/run_all.sh` 里的 `ORDER` 数组固定了这个顺序，注释写明了理由。E09（keeper）排在 B 组最后，使其结束后 keeper 处于运行状态，供后续工具链实验使用。

重启 dockerd 还有一个陷阱：systemd 对单个 unit 有启动频率限额，短时间内多次重启会把 unit 打成 `start-limit-hit`。首轮运行确实撞上了，导致 E11 在 docker 不可用的状态下跑完并以 rc=0 结束（`audit/corrections.md` C3）。现在 `docker_restart()` 每次重启前清计数器、失败后重试、返回前确认守护进程真的起来了。

### 3.4 一手来源

关于内核语义、QEMU 行为、上游工具支持状态的每一条断言，都要能追到源码、提交说明或官方文档，二手博客不算。`scripts/fetch_sources.py` 取回 25 项资料并记录 URL / 字节数 / SHA-256 / 取回日期到 `sources/manifest.csv`；逐字引文在 `sources/quotes.md`，其中 §9 登记了 3 条已撤销的引用。全文不随仓库分发。

### 3.5 网络前提（会影响可复现性）

本机 Docker 客户端会把 `~/.docker/config.json` 里的代理注入容器。两处需要注意，否则照抄命令会失败：

- **loongarch64 容器里的 apt 必须绕开代理。** `mirrors.loong64.com` 直连可达，而 apt 的并发下载会把本地代理压垮（首轮实验里出现过整批 `Unable to connect to <proxy>` 的失败）。相关实验统一用 `-e http_proxy= -e https_proxy= -e HTTP_PROXY= -e HTTPS_PROXY=` 清空代理变量。
- **loongarch64 的 cargo 走国内 crates 镜像。** 挂载 `fixtures/cargo-config-cn-mirror.toml` 到容器的 `/root/.cargo`。aarch64 的 `rust:1-slim` 实验则直接走注入的代理访问 crates.io，实测可用。

这两条是本机网络环境的产物，不是 loongarch64 或 aarch64 的固有属性。在别的网络下应按实际情况调整。

---

## 4. 机制：一手来源

### 4.1 per-user-namespace 语义落在 v6.7

`scripts/experiments/e04_kernel_source.sh` 取回 `fs/binfmt_misc.c` 的 11 个版本并统计其中 `user_namespace` 与 `current_user_ns` 的出现次数。结果（图 3、`derived/tables/t03_kernel_version_bisect.csv`）：v5.18 至 v6.6 的该文件内 `current_user_ns` 出现次数**恒为 0**，文件长度稳定在 835–836 行；v6.7 起跳到 1089 行，`user_namespace` 引用出现。因此 per-userns 语义**自 v6.7 起生效**。

引入它的提交是 `21ca59b365c0`（`binfmt_misc: enable sandboxed mounts`，Christian Brauner），**作者日期 2021-10-28**——这个日期与合入主线的版本相差很远，是「5.19」这类误记的来源之一，我们自己也这样误记过（`audit/corrections.md` C2）。该提交对键控模型的表述是：

> We use the user namespace of the mount as key. This means a new binfmt_misc superblock is created once per user namespace creation. Subsequent mounts of binfmt_misc in the same user namespace will mount the same binfmt_misc instance.

以及对查找方式的表述：

> This also allows us to retrieve the relevant binfmt_misc instance based on the caller's user namespace which can be done in a simple (bounded to 32 levels) loop.

**这台机器运行的是 6.8.0-137-generic，落在语义生效的一侧。**

### 4.2 查找找的是「非 NULL」，不是「非空」

`load_binfmt_misc()` 的函数体（逐字原文见 `sources/quotes.md` §1.2）：

```c
static struct binfmt_misc *load_binfmt_misc(void)
{
	const struct user_namespace *user_ns;
	struct binfmt_misc *misc;

	user_ns = current_user_ns();
	while (user_ns) {
		/* Pairs with smp_store_release() in bm_fill_super(). */
		misc = smp_load_acquire(&user_ns->binfmt_misc);
		if (misc)
			return misc;

		user_ns = user_ns->parent;
	}

	return &init_binfmt_misc;
}
```

父链遍历确实存在，链尾回退到 `init_binfmt_misc`；而 `init_user_ns` 的字段初值就是 `.binfmt_misc = &init_binfmt_misc`（`kernel/user.c`），所以宿主注册总能被找到——**只要遍历真的走到了那里**。

关键在于终止条件是 `if (misc)`。一个已分配但条目列表为空的实例同样是非 NULL，于是查找在第一层就返回，父链再也不被访问，`get_binfmt_handler()` 在空列表里找不到匹配，`load_misc_binary()` 返回 `-ENOEXEC`——用户看到的就是 `exec format error`。这就是本报告所说的**遮蔽**（图 1）。

两条寿命规则让遮蔽变成**不可逆**（在该 namespace 的余生内）：

- **实例在第一次挂载时诞生，随 user namespace 消亡。** `bm_fill_super()` 惰性分配 `user_ns->binfmt_misc`；`bm_put_super()` 只归还 user namespace 的引用，**不释放实例**；真正的 `kfree(ns->binfmt_misc)` 在 `kernel/user_namespace.c` 的 `free_user_ns()` 里。
- **条目随超级块拆除而释放。** 提交 `79055d82772b`（2026-07-28）的原文：「An entry registered with 'F' opens its interpreter at registration time and holds that file until the entry is freed. Any entry nobody removes by hand only gets closed once the binfmt_misc superblock is shut down.」

**实例的寿命长于条目的寿命，缝隙就在这里。** 挂载—注册—退出之后，条目没了，实例还在，父链被永久遮蔽，直到该 user namespace 本身消失。

### 4.3 qemu-user 不会为 guest ELF 重新拉起自己

「不注册 binfmt，把 qemu 静态二进制挂进容器显式当解释器调用」是一条看起来很省事的绕路。它对单个进程有效，对编译无效，原因在 QEMU 源码里。

QEMU v8.2.0 `linux-user/syscall.c` 的 `do_execv()` 把 guest 的 argv/envp 翻译之后，发起的是**宿主的** `execve`：

```c
    ret = is_execveat
        ? safe_execveat(dirfd, exe, argp, envp, flags)
        : safe_execve(exe, argp, envp);
```

唯一的特例是把 `/proc/self/exe` 改写成 `exec_path`。同一函数里的注释直说了这件事的性质：「at the point of execve the process leaves QEMU's control」。也就是说，被模拟进程 exec 一个 guest 架构的 ELF 时，接手的是宿主内核；宿主内核不认识这个 ELF，若没有可用的 binfmt handler 就返回 `ENOEXEC`。

E11 在一个已被遮蔽（因而 binfmt 不可用）的 namespace 里实测了三层：

| 场景 | 结果 |
|---|---|
| T1 显式 `qemu-aarch64-static /bin/busybox uname -m` | 输出 `aarch64`，**成功** |
| T2 显式启动 `sh`，由 sh 再 exec 一个 aarch64 子进程 | `/bin/sh: uname: Exec format error`，子进程失败（父 shell 活到最后） |
| T3 sh 连续 exec 多个工具并接管道 | 观察到 **4 次 `Segmentation fault (core dumped)`**，无一个子进程成功 |

T2 与 T3 的失败形态不同（前者是 ENOEXEC 文本，后者是段错误），本报告如实分别记录，不把它们归并成同一种表述——两者都是失败，但成因链条不完全相同，而我们没有对段错误做进一步溯因。结论只需要 T2 就足够成立：**编译过程建立在 fork+exec 上，因此这条绕路不可用。**

---

## 5. 机制：四态受控实验

四个实验，同一个变量（容器 user namespace 里有没有 `binfmt_misc` 实例）取四种值。**宿主机初始命名空间里的 29 个 qemu handler 全程一个没变**，这一点在每个实验里都现场复核过——它排除了「宿主被改坏了」这一整类解释。

![四态对照](figures/fig02_four_state_experiment.png)

| 实验 | user namespace 前提 | 容器内实例状态 | aarch64 | loongarch64 |
|---|---|---|---|---|
| **E05** | 全新 userns，从未挂载过 binfmt_misc | 无实例（回退父 ns） | OK | OK |
| **E06** | 同一 userns 内挂载一次、不注册、退出 | 空实例（`register` `status`） | ENOEXEC | ENOEXEC |
| **E07** | 同一 userns 内跑 `tonistiigi/binfmt --install` 后退出 | 空实例（`register` `status`） | ENOEXEC | ENOEXEC |
| **E08** | 重启 dockerd，userns 重建 | 无实例（回退父 ns） | OK | OK |

### 5.1 E05：宿主注册本来就是有效的

停掉 keeper、重启 dockerd 得到一个从未挂载过 `binfmt_misc` 的 RootlessKit user namespace，此时宿主有 29 个 qemu handler。`docker run --platform linux/arm64 arm64v8/alpine:3.20 sh -c 'uname -m; echo NESTED_EXEC_OK'` 输出 `aarch64` 与 `NESTED_EXEC_OK`，loongarch64 同样通过。

**这一条直接否证了「rootless Docker 无法使用宿主注册」。** 它也是本报告修正自身最初结论的转折点：如果没有做这个对照，后面所有实验都会被组织成「如何绕过一个并不存在的限制」。

### 5.2 E06：一次挂载就够了，不需要注册任何东西

在 E05 的状态上，起一个 privileged 容器，只做一件事：`mount -t binfmt_misc binfmt_misc /proc/sys/fs/binfmt_misc`，列出内容，退出。列出的内容是 `register status`——**空实例**，一个 handler 都没有，印证了 §4.2 的惰性分配。

容器退出之后：宿主 handler 仍是 29 个；aarch64 与 loongarch64 全部 `exec format error`；连测三次均失败，排除瞬时因素。

**变量只有「挂载过一次」，没有注册、没有卸载失败、没有触碰宿主。** 这把遮蔽的成因锁定在实例的存在本身。

### 5.3 E07：社区标准命令的净效果是把可用变成不可用

重启 dockerd 回到干净状态，确认 aarch64 可用，然后执行到处被引用的那条命令：

```bash
docker run --rm --privileged tonistiigi/binfmt --install arm64,loong64
```

它自报成功，列出 `linux/arm64`、`linux/loong64` 与两个 emulator。容器退出后**立刻**向同一个守护进程查询：

```json
{ "supported": [ "linux/amd64", "linux/amd64/v2", "linux/amd64/v3", "linux/amd64/v4", "linux/386" ],
  "emulators": null }
```

`emulators` 变成 `null`。再测两个架构，全部 `ENOEXEC`。再挂载一次观察遗留实例，内容是 `register status`——空的。

这条命令在 rootful Docker 上应当是对的——它写进的是初始命名空间的实例，宿主全局生效（**按 §4.2 的源码语义推出，本机无 rootful 环境可实测**）。在 rootless Docker 上，它写进的是 RootlessKit user namespace 的实例，而它自己是 `--rm` 的一次性容器，退出即释放最后一个挂载引用，条目随超级块拆除而消失，只留下空实例。**净效果是负的**：执行前 aarch64 可用（靠宿主注册的父链回退），执行后不可用。

值得一提的是，`tonistiigi/binfmt` 的官方 README 在 Docker-Compose 一节明确建议「Only use container `restart-policy` as `no`, otherwise docker will keep restarting the container.」这个建议在它自己的语境里是对的（`--install` 型容器本就该跑完即退），但在 rootless 场景下需要的恰恰相反——需要一个长期存活的挂载持有者，见 §6.2。

### 5.4 E08：遮蔽的寿命等于 user namespace 的寿命

`systemctl --user restart docker` 之后，`dockerd` 进程所在的 user namespace inode 发生变化（重启前为 `user:[4026532675]`，与初始命名空间 `user:[4026531837]` 明确不同——这两个值都打印在日志里，供读者判断读到的确实是隔离层）。两个架构恢复可用，嵌套 exec 正常。

这与 §4.2 的第一条寿命规则一致：实例随 user namespace 消亡，新建的 namespace 没有实例，父链回退恢复。

> 这个实验的第一版是错的。它读的是 RootlessKit 的**父进程**（留在初始命名空间里），而且在重启**之后**才去读旧 pid，`readlink` 返回空串，使得「userns 是否改变」的比较**恒为真**——一个永远返回 YES 的检查比没有检查更糟，因为它看起来像证据。修正过程见 `audit/corrections.md` C4。

---

## 6. 两条可用路径与选择依据

先做判断，再选路径。下面这条命令不改变任何状态，可以安全地反复执行：

```bash
docker run --rm --platform linux/arm64 arm64v8/alpine:3.20 uname -m
# aarch64            → 已经可用，什么都不用做
# exec format error  → 不可用，按下面两条路径之一处理
```

### 6.1 路径 A：宿主装包（有 root 时的首选）

```bash
sudo apt-get install -y qemu-user-static binfmt-support
# 验证宿主侧注册（应看到 qemu-aarch64、qemu-loongarch64 等，flags 含 F）
cat /proc/sys/fs/binfmt_misc/qemu-aarch64
# 验证容器侧
docker run --rm --platform linux/arm64 arm64v8/alpine:3.20 sh -c 'uname -m; echo OK'
```

**前提是 dockerd 所在的 user namespace 没有被遮蔽过。** 如果装完仍然 `exec format error`，最可能是遮蔽已经发生（也应顺带排除另外两种情况：宿主 `/proc/sys/fs/binfmt_misc/qemu-aarch64` 根本不存在，或它的 flags 不含 `F`）。确认宿主侧正常后，`systemctl --user restart docker` 即可解除遮蔽（E08）；此后要避免任何在容器内挂载 `binfmt_misc` 的操作——**尤其不要执行 `docker run --privileged tonistiigi/binfmt --install ...`**（E07）。

这条路径最简单，也是本报告推荐的默认选择。它不需要任何常驻容器。

### 6.2 路径 B：keeper 常驻容器（无宿主 root，或不便重启 dockerd 时）

思路直接：既然条目随最后一个挂载消失，那就让一个容器一直挂着不退出。

```bash
cd keeper
./fetch-qemu.sh                       # apt-get download + dpkg-deb -x，全程不需要 root
docker build --platform linux/amd64 -t xarch-binfmt-keeper:1 .
docker run -d --name xarch-binfmt --restart always --privileged xarch-binfmt-keeper:1
docker logs xarch-binfmt              # 应看到 registered qemu-aarch64 等 6 行
```

keeper 的入口脚本做三件事：挂载 `binfmt_misc`（若尚未挂载）；把镜像内自带的注册模板改写为指向镜像内的 emulator 路径、以 `OCF` 标志写入 `register`；然后 `sleep infinity` 攥住引用计数。注册指向的是 `/qemu/qemu-aarch64-static` 这样的**镜像内路径**，因此这条路径**不依赖宿主机安装任何东西**——`F` 标志保证注册时刻打开的文件在其他挂载命名空间里依然可用。

emulator 的取得方式是 `apt-get download qemu-user-static` 加 `dpkg-deb -x`，两者都不需要 root：E10 在 `id -u` 非 0 的身份下解出 42 个 emulator 入口（含 loongarch64），并核对其 `qemu-aarch64-static` 的 SHA-256 与宿主已安装的那份**一致**。

本次注册了 6 个架构，`smoke test` 6/6 通过：

| `--platform` | 容器内 `uname -m` |
|---|---|
| `linux/arm64` | `aarch64` |
| `linux/arm/v7` | `armv7l` |
| `linux/loong64` | `loongarch64` |
| `linux/riscv64` | `riscv64` |
| `linux/ppc64le` | `ppc64le` |
| `linux/s390x` | `s390x` |

韧性做了三项实测（图 8）：

![keeper 韧性](figures/fig08_keeper_resilience.png)

**`--restart always` 不是可选项。** 第三项场景是关键：重启 rootless dockerd 会重建 RootlessKit 的 user namespace，实例与条目一起消失；靠 `--restart always` 把 keeper 拉起来，入口脚本重新挂载并重新注册，恢复可用。

### 6.3 两条路径的取舍

| | 路径 A：宿主装包 | 路径 B：keeper |
|---|---|---|
| 需要宿主 root | 是 | 否 |
| 需要常驻容器 | 否 | 是（privileged） |
| 遮蔽已发生时 | 需重启 dockerd | 直接生效，无需重启 |
| 影响范围 | 宿主上所有容器运行时 | 仅本 dockerd 实例 |
| 内核要求 | 无（≤6.6 亦可，且不会遇到遮蔽） | ≥6.7（更早的内核不允许在非初始 userns 挂载 binfmt_misc） |

---

## 7. 工具链实测

![能力矩阵](figures/fig06_support_matrix.png)

### 7.1 C 与 C++

| | aarch64（`gcc:14`） | loongarch64（`ghcr.io/loong64/debian:trixie` + `build-essential`） |
|---|---|---|
| gcc 版本 | 14.4.0 | 14.2.0 |
| 架构宏 | `__aarch64__` | `__loongarch64` |
| `readelf -h` Machine | AArch64 | LoongArch |
| C++ 标准 | `__cplusplus = 202002`（C++20，用到 `<atomic>` 与 `<numeric>`） | 同左 |
| 产物运行结果 | 正确 | 正确 |

### 7.2 Rust

| | aarch64（`rust:1-slim`） | loongarch64（Debian 移植源的 `rustc` / `cargo`） |
|---|---|---|
| rustc / cargo | 1.98.0 | 1.85.0 |
| `rustc` 单文件 | 通过 | 通过 |
| `cargo build --release`（含 `libc v0.2.189` 依赖） | 19.51 秒 | 14.76 秒 |
| 产物 ELF | ARM aarch64 | LoongArch |

loongarch64 侧不需要 rustup：Debian loong64 移植源里有 `rustc` 与 `cargo`。两侧的依赖都是真从网络拉取后编译的（aarch64 走 crates.io，loongarch64 走国内镜像，见 §3.5）。

### 7.3 manylinux wheel

被测包是一个刻意写小的 C 扩展，链 `zlib` 以便产生真实的 `DT_NEEDED`。

| | aarch64 | loongarch64 |
|---|---|---|
| 镜像 | `quay.io/pypa/manylinux_2_28_aarch64`（AlmaLinux 8.10 (Cerulean Leopard)） | `ghcr.io/loong64/manylinux_2_38_loongarch64`（Anolis OS 23.5） |
| auditwheel | 6.8.0 | 6.7.0 |
| CPython | 3.11.16 | 3.12.13 |
| `pip wheel` 直接产出（不可上传 PyPI） | `fastsum-0.1.0-cp311-cp311-linux_aarch64.whl` | `fastsum-0.1.0-cp312-cp312-linux_loongarch64.whl` |
| `auditwheel show` 判定的最低平台标签 | `manylinux_2_17_aarch64` | `manylinux_2_36_loongarch64` |
| 所需 glibc 符号版本 | `GLIBC_2.17` | `GLIBC_2.36` |
| `repair` 后写入的 WHEEL tags | `cp311-cp311-manylinux_2_17_aarch64, cp311-cp311-manylinux2014_aarch64, cp311-cp311-manylinux_2_28_aarch64` | `cp312-cp312-manylinux_2_36_loongarch64, cp312-cp312-manylinux_2_38_loongarch64` |
| 安装后 import | 成功，扩展中的 zlib 调用返回正确结果 | 成功，同左 |

loongarch64 的 manylinux 镜像内提供 9 个 CPython（`cp39` 至 `cp315`，含两个 free-threading 变体），规格上与官方镜像对齐。

**一个容易读错的输出。** 两侧的 `auditwheel show` 都报告 "The wheel requires no external shared libraries!"，这**不表示没有链上 zlib**，而是 `libz.so.1` 在 manylinux 策略白名单内因而无需打包。为了证明 graft 路径本身可用，E15 单独做了一遍。

### 7.4 auditwheel 对白名单外库的 graft

构造一个白名单外的 `libmycompute.so.1`，让扩展链它，然后：

- `auditwheel show` 如实报告缺少外部库 `libmycompute.so.1`；
- `LD_LIBRARY_PATH=/opt/mylib auditwheel repair` 后，wheel 内出现 `extbundle.libs/libmycompute-c42a5221.so.1`（文件名带哈希后缀，这是 auditwheel 的防冲突改名）；
- **删除宿主侧的 `/opt/mylib` 之后**安装并 import，仍然成功；
- 扩展模块的 `RUNPATH` 已被改写为 `$ORIGIN/extbundle.libs`。

`patchelf` 这类直接改写 ELF 的操作在 QEMU 模拟下正常工作，这是 manylinux 流程里最容易出问题的一环。

### 7.5 cibuildwheel 与 buildx

**cibuildwheel 4.2.0** 在 aarch64 上端到端跑通：识别出构建标识 `cp311-manylinux_aarch64`，在模拟容器内建 venv、安装 wheel、执行测试命令并输出 `CIBW_TEST_OK`，产出 1 个 wheel。它自身会检查宿主的 binfmt 可用性，因此这条通过说明本方案与标准工具链兼容，而不只是手工路径能走通。

**buildx v0.36.0** 三项：`linux/amd64,linux/arm64` 多架构构建成功并导出 manifest list；官方 base 加 `linux/loong64` 失败，失败原因是 `no match for platform in manifest: not found`——**是 base image 没有该平台，不是模拟不可用**，这个区分很重要，否则容易误判成 loongarch64 跑不了；换成有 loong64 的 base 后（关闭构建缓存，确保 `RUN` 步骤真实执行）成功，构建过程中容器内的 gcc 真的编译出了 `__loongarch64` 的产物，`docker image inspect` 自述架构为 `loong64`。

---

## 8. 生态可得性

两条路径在「能不能编译」上没有差别，差别全在这一节。

![镜像可得性](figures/fig07_image_availability.png)

普查 20 个镜像，12 个可得。要点：

- **官方 `quay.io/pypa` 没有 loongarch64 镜像。** `manylinux_2_28_loongarch64` 与 `manylinux_2_38_loongarch64` 均返回 `no such manifest`；顺带一提，`manylinux_2_34_riscv64` 同样不存在。
- **Docker 官方镜像无一覆盖 loong64。** 探测的 5 个（`debian:trixie-slim`、`alpine:3.20`、`gcc:14`、`rust:1-slim`、`python:3.12-slim`）全部覆盖 arm64，全部不含 loong64。这正是 §7.5 里 buildx 那次失败的直接原因。
- **网上常被引用的 loongnix 自建 registry 已失效。** `lcr.loongnix.cn/repository/pypa/manylinux_2_38_loongarch64` 与 `cr.loongnix.cn/library/debian:trixie` 均返回 `no such manifest`。
- **含 loong64 的可用镜像共 4 个**，来自 `ghcr.io/loong64` 与 `loongarch64` 两个非官方命名空间。

上游工具的支持状态则是分裂的：

| 工具 | loongarch64 | 证据 |
|---|---|---|
| qemu-user（Ubuntu 24.04 包） | 支持 | E02，包内含 `qemu-loongarch64-static` |
| auditwheel | 支持 | E22，上游 manylinux 策略里 `loongarch64` 作为架构键出现，全文命中 6 处 |
| cibuildwheel | **不支持** | E22，4.2.0 与上游 `main` 的枚举成员里有 `riscv64` 而无 loongarch64；直接请求报 `Invalid architecture 'loongarch64'` |

也就是说，loongarch64 的 wheel 今天**可以手工构建**（`pip wheel` + `auditwheel repair`，§7.3 已证），但**接不进 cibuildwheel 的标准 CI 流程**，只能自己写构建脚本。（是否存在可用的第三方 cibuildwheel 分支，不在本报告的核查范围内，因此不做推荐。）

关于 loongarch64 的基础设施还有一条需要如实写出的观察：`ghcr.io/loong64/debian:trixie` 的 apt 源是 `mirrors.loong64.com`，其 keyring 文件名为 `debian-loong64-non-official-archive-keyring.pgp`——**「non-official」是这个移植自己的用词**。

---

## 9. 性能

三个平台串行测量，均使用 RHEL 系 manylinux 镜像、gcc 大版本一致，尽量控制变量。每项重复 5 次取中位数，图中空心点是每一次的单次测量。

![编译耗时](figures/fig04_compile_slowdown.png)

![运行耗时](figures/fig05_runtime_slowdown.png)

| 指标 | native x86_64 | QEMU aarch64 | QEMU loongarch64 |
|---|---|---|---|
| `gcc -O2` 编译 3204 行数学密集源文件（中位） | 1748 ms | 20378 ms（**11.66×**） | 14536 ms（**8.32×**） |
| 编译产物热循环运行（中位） | 122 ms | 523 ms（**4.29×**） | 949 ms（**7.78×**） |

**倍率不能用一个数概括。** 两个维度量的是不同的东西：编译一列量的是模拟层翻译**编译器自身**的代价，运行一列量的是翻译**编译产物**的代价。两者在两个架构上的排序甚至是相反的——aarch64 编译更慢而运行更快，loongarch64 反之。整体落在 4.29× 到 11.66× 之间。

离散度值得一提：loongarch64 的运行耗时样本跨度最大（919–1155 ms），其余各组的极差都在中位数的 5% 以内。本报告只报告中位数与极差，不做统计推断。

**这些数字的偏差方向。** 工作负载是刻意构造的两个极端（编译端是数学密集的单文件编译，运行端是定长整数/浮点混合热循环），真实项目的构成不同，倍率会随之变化；I/O 密集的构建步骤（解包、链接大量目标文件）受模拟层影响更小，倍率会低于此处；系统调用密集的负载则会更高，因为 qemu-user 对每个系统调用都要做参数翻译。

---

## 10. 局限与未查明事项

**适用范围限于 rootless Docker + 内核 ≥ 6.7。** §5 的整套现象在 rootful Docker 上不会出现（容器运行在初始 user namespace 里），在 6.6 及更早的内核上也不会出现（那时不允许在非初始 user namespace 挂载 `binfmt_misc`，遮蔽无从谈起）。本机系统级 `docker.service` 处于 masked 状态，因此**本报告没有在同一台机器上做 rootful 对照**——「rootful 不受影响」这一条是从 §4.2 的源码语义推出的，不是实测的。

**单机、单次配置。** 全部数据来自 §2 描述的一台机器。性能数字尤其如此：CPU 型号、内存带宽、存储驱动都会影响绝对值。

**性能倍率随负载类型变化**，方向已在 §9 末尾标注。

**镜像可得性是一次时间截面。** 20 个镜像的探测结果绑定在实验日 2026-08-28。上游随时可能发布 loongarch64 的官方 manylinux 镜像，cibuildwheel 也随时可能合入支持——本报告的结论是「截至该日尚无」，不是「不会有」。

**未查明：探索阶段那次最初失败的触发原因。** 在成文前的探索会话中，宿主装完 `qemu-user-static` 后的第一次 aarch64 测试就失败了；按 E05，在干净的 user namespace 上它本应成功。最可能的解释是那个已运行很久的 dockerd 实例，其 user namespace 在此前某时刻已被某次 `binfmt_misc` 挂载遮蔽过。**但触发那次挂载的具体事件没有记录，本报告不声称知道它是什么。** 我们能证明的是：遮蔽机制存在、能被人为触发、能被恢复；不能证明的是那一次失败就是由它造成的。

**未做溯因：E11 的 T3 段错误。** §4.3 的 T3 观察到 4 次 `Segmentation fault` 而非 `Exec format error`。两者都是失败，但我们没有对段错误做进一步溯因，因此报告只陈述观察，不给成因。

**遗留项。** 以下未处理，也不构成本报告任何结论的前提：未测试 musllinux（Alpine）路径下的 wheel 构建；未测试多线程/大内存工程（如 numpy、torch）在模拟下的表现，那正是模拟层最可能暴露问题的地方；未验证 loongarch64 社区镜像的构建可复现性；未与交叉编译方案做对照性能测量。

---

## 11. 结论

1. **问题的答案是能。** aarch64 与 loongarch64 都可以在 x86_64 主机上完成 C、C++、Rust 与 manylinux wheel 的完整构建，判据是产物层面的硬证据而非命令退出码。
2. **「binfmt_misc 是全局资源」这句话需要按内核版本分段。** 自 v6.7 起它按 user namespace 归属；查找会回退父链，但只回退到「第一个非 NULL 的实例」为止。
3. **失效的真正机制是遮蔽，不是缺少注册。** 容器 user namespace 内任何一次挂载都会留下一个永不释放的空实例，使宿主注册从此不可见；实例随 namespace 消亡，因此重启 dockerd 即可恢复。
4. **在 rootless Docker 上不要执行 `docker run --privileged tonistiigi/binfmt --install ...`。** 实测它把一个可用的环境变成不可用的环境，且自报成功。
5. **有 root 就装宿主包，没 root 才用 keeper。** 两条路径的适用条件见 §6.3。
6. **两个架构的差距不在能不能编译，而在生态。** loongarch64 没有官方 manylinux 镜像、没有任何 Docker 官方镜像覆盖、cibuildwheel 上游不支持；能用的镜像来自两个非官方命名空间，Debian 移植源自称 non-official。
7. **模拟的代价在 4.29× 到 11.66× 之间，且随负载类型分化**，不能用单一倍率概括。

---

## 附录 A：实验索引

25 个实验的完整清单（ID、标题、耗时、退出码、日志 SHA-256）见 [`derived/tables/t09_experiment_index.csv`](derived/tables/t09_experiment_index.csv)，原始日志在 `raw/`。

| 组 | 实验 | 作用 |
|---|---|---|
| A 环境 | E01–E03 | 宿主指纹、emulator 包指纹、宿主 binfmt 状态与直接执行对照 |
| B 机制 | E04 | 内核源码版本二分与关键函数 |
| B 机制 | **E05–E08** | 四态受控实验：父 ns 回退 / 挂载即遮蔽 / 社区命令的净效果 / 重启恢复 |
| B 机制 | E09 | keeper 方案与三项韧性检验 |
| B 机制 | E10–E11 | 无 root 取 emulator；显式解释器路径为何不可用 |
| C aarch64 | E12–E16 | C/C++、Rust、manylinux wheel、auditwheel graft、cibuildwheel |
| D loongarch64 | E17–E20 | 基础镜像与软件源、C/C++、Rust、manylinux wheel |
| E 生态 | E21–E22 | 镜像可得性普查、cibuildwheel 与 auditwheel 的支持状态 |
| F 构建与性能 | E23–E25 | buildx 多架构构建、性能基准、镜像 digest 固化 |

## 附录 B：图目录

| 图 | 内容 | 依据 |
|---|---|---|
| [图 1](figures/fig01_binfmt_lookup_mechanism.png) | `load_binfmt_misc()` 的三种查找结局 | §4.2、E05/E06/E09 |
| [图 2](figures/fig02_four_state_experiment.png) | 四态对照：宿主注册数不变而可用性翻转两次 | §5、E05–E08 |
| [图 3](figures/fig03_kernel_version_bisect.png) | per-userns 语义的内核版本二分 | §4.1、E04 |
| [图 4](figures/fig04_compile_slowdown.png) | 编译耗时与模拟倍率 | §9、E24 |
| [图 5](figures/fig05_runtime_slowdown.png) | 运行耗时与模拟倍率 | §9、E24 |
| [图 6](figures/fig06_support_matrix.png) | 两个架构的能力矩阵 | §7、§8 |
| [图 7](figures/fig07_image_availability.png) | 镜像可得性普查 | §8、E21 |
| [图 8](figures/fig08_keeper_resilience.png) | keeper 的三项韧性 | §6.2、E09 |

## 附录 C：复现

见 [`README.md` 的复现一节](README.md#复现)。离线重算（不需要 Docker）：

```bash
python3 scripts/analyze.py    # raw/ → derived/
python3 scripts/plot.py       # derived/ → figures/
python3 scripts/verify.py     # 正文 × derived/ 的 192 条断言
```

重跑实验（需要 rootless Docker、网络、以及 §3.5 的网络前提）：

```bash
./scripts/run_all.sh          # 全部 25 个，约 20 分钟
./scripts/run_all.sh e05      # 只跑 ID 匹配 e05 的实验（幂等）
```
