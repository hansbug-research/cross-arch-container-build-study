# 修正记录

本文件登记本项目在成文过程中**被自己推翻的结论**与**被自己查出的脚本缺陷**。它们留在这里不是因为无关紧要，恰恰相反：本报告的核心结论与广泛流传的说法相冲突，读者有理由要求看到「作者也曾相信那个说法、后来是被什么证据推翻的」。

每条记录包含：错误的表述、错误的来源、推翻它的证据、以及现在的表述。

---

## C1 机制解释错误：「binfmt_misc 是 per-userns 的，且不回退父命名空间」

**错误表述。** 探索阶段观察到「宿主注册了 29 个 handler，rootless 容器里仍然 `exec format error`」，据此推断内核在查找 handler 时只看当前 user namespace 的实例，不回退父命名空间；并把这一点作为「rootless Docker 必须自建注册」的理由，写进了给委托方的第一版口头汇报。

**错误来源。** 从现象反推机制，没有读源码。这个推断能解释当时看到的全部现象，因而显得自洽——但自洽不等于正确。

**推翻它的证据。** 两条，互相独立：

1. `fs/binfmt_misc.c` 的 `load_binfmt_misc()` 明确沿 `user_ns->parent` 向上遍历，并在链尾回退到 `init_binfmt_misc`；函数上方的 kernel-doc 注释逐字写着 "If a user namespace doesn't have its own binfmt_misc mount it can make use of its ancestor's binfmt_misc handlers."（原文见 `sources/quotes.md` §1.2）
2. 实验 E05：在一个刚重启 dockerd、从未挂载过 binfmt_misc 的 RootlessKit user namespace 里，**只靠宿主的 `apt install qemu-user-static`**，aarch64 与 loongarch64 容器都能运行，且嵌套 exec 正常。

**现在的表述。** 回退是存在的。真正起作用的是**遮蔽**：`load_binfmt_misc()` 的终止条件是「找到第一个非 NULL 的实例」而不是「找到第一个非空的实例」，因此一个已分配但条目为空的实例会让父链永远不被访问。见报告 §4.2、§5.1。

---

## C2 版本号错误：「per-userns 语义自 Linux 5.19 起生效」

**错误表述。** 声称该语义在 Linux 5.19 引入。

**错误来源。** 记忆。引入该特性的提交 `21ca59b365c0`（`binfmt_misc: enable sandboxed mounts`）**作者日期是 2021-10-28**，容易让人以为它很早就合入了；实际合入主线要晚得多。

**推翻它的证据。** 实验 E04 对 `fs/binfmt_misc.c` 做逐版本二分：v5.18 至 v6.6 的该文件内 `current_user_ns` 出现次数恒为 0，首次出现在 **v6.7**。

**现在的表述。** 语义自 v6.7 起生效。这个差别不是学究：它决定了「本报告的结论适用于哪些机器」——6.6 及更早的内核上，容器内挂载 binfmt_misc 根本不被允许，遮蔽现象不存在。见报告 §4.1、§10。

---

## C3 脚本缺陷：`docker_restart` 未处理 systemd 的启动频率限额

**现象。** 首轮全量运行中，实验 E11 之前的一次 `systemctl --user restart docker` 失败，报 `Job for docker.service failed`，`systemctl --user status` 显示 `Result: start-limit-hit`。此后 E11 在 docker 不可用的状态下执行完毕并以 rc=0 结束（脚本内的 docker 命令各自失败，但整体退出码被最后一条命令掩盖），**其日志内容全部无效**。

**成因。** B 组实验需要在很短时间内多次重启 dockerd 以控制 user namespace 的生死，撞上了 systemd 对单个 unit 的默认启动频率限额（`StartLimitBurst=5` / `StartLimitIntervalSec=10s`）。

**修法。** `scripts/lib.sh` 的 `docker_restart()` 在每次重启前执行 `systemctl --user reset-failed docker` 清空计数器，失败时等待后重试一次，并在返回前用 `docker_wait` 确认守护进程真的起来了。E11 已重跑。

**遗留风险。** 若在别的机器上 `StartLimitIntervalSec` 被调得更长，仍可能撞限额。此时应手动 `systemctl --user reset-failed docker` 后重跑该实验。

---

## C4 测量缺陷：E08 的 user namespace 识别与比较都是错的

**现象。** 首轮 E08 输出 `rootlesskit pid=1272462 userns=user:[4026531837]` 与 `rootlesskit pid=1273586 userns=user:[4026531837]`——两个 inode 相同，脚本却打印 `userns 是否改变: YES`。

**成因。** 两个独立的错误叠加：

1. `pgrep -f 'rootlesskit.*dockerd'` 匹配到的是 RootlessKit 的**父进程**，它留在初始 user namespace 里（inode `4026531837` 与 `/proc/self/ns/user` 相同），因此读到的根本不是隔离层。真正处在新 namespace 里的是 RootlessKit 的子进程与其下的 `dockerd`。
2. 脚本在**重启之后**才去读旧 pid 的 `/proc/<pid>/ns/user`，此时该进程已不存在，`readlink` 返回空串，于是 `"" != "user:[...]"` 恒成立，比较结果永远是 YES——**这是一个恒为真的断言，不具备任何证伪能力**。

**修法。** 改读 `pgrep -u "$USER" -x dockerd` 的 namespace，并在重启**之前**把值存进变量；同时打印 `/proc/self/ns/user` 作为初始 namespace 的对照基准，使读者能自行判断读到的是不是隔离层。

**教训。** 一个永远返回 YES 的检查比没有检查更糟，因为它看起来像证据。

---

## C5 版本选择缺陷：测到的是过旧的 cibuildwheel

**现象。** 首轮 E16 / E22 建 venv 时用了 `python3`，而本机 `python3` 由 pyenv 指向 3.10.1；cibuildwheel 3.x 要求 Python ≥ 3.11，于是 pip 回落安装了 2.23.4。

**为什么这重要。** E22 要回答的是「**上游当前**是否支持 loongarch64」。用一个旧版本得出的「不支持」是弱证据——完全可能只是本机版本过旧。

**修法。** `scripts/lib.sh` 增加 `pick_python()`，显式挑选可用的最新（≥3.11）解释器；同时 E22 直接抓取上游 `main` 分支的 `cibuildwheel/architecture.py` 并统计枚举成员，使结论不依赖于本机装了哪一版。

---

## C6 方案表述错误：把 keeper 说成唯一方案

**错误表述。** 第一版汇报的结论是「rootless Docker 上必须自建常驻 keeper 容器」。

**推翻它的证据。** E05。在干净的 user namespace 上，宿主 `apt install qemu-user-static` 本来就够用，keeper 完全没有必要。

**现在的表述。** 两条路径各有适用条件：**有宿主 root 且 userns 未被遮蔽**时装宿主包最简单；**没有宿主 root**，或**遮蔽已经发生且不便重启 dockerd** 时才需要 keeper。见报告 §6。这一修正同时改变了给读者的第一条建议。

---

## C7 脚本缺陷：管道吞掉退出码，导致 loongarch64 Rust 被误判

**现象。** 首轮 loongarch64 Rust 实验写成 `(cargo build --release --offline 2>&1 | tail -3 || cargo build --release 2>&1 | tail -5)`。管道的退出码取自 `tail`，恒为 0，因此 `||` 后的联网构建分支**从未执行**；日志里只留下离线解析失败的报错，看上去像是「loongarch64 上 cargo 构建失败」。

**修法。** 去掉这层无效的兜底，改为直接联网构建，并通过挂载 `fixtures/cargo-config-cn-mirror.toml` 指定国内 crates 镜像（本机到 crates.io 的直连不稳定，见报告 §3.5）。修正后 loongarch64 上 `cargo build --release` 正常完成。

**教训。** 在 `set -e` 与管道并存的脚本里，任何依赖退出码的分支都要先确认退出码没有被管道末端吞掉。

---

## 未能查明的事项

**探索阶段的首次失败，触发原因不明。** 在成文前的探索会话中，安装完宿主 `qemu-user-static` 之后的第一次 aarch64 容器测试就失败了。按 E05，在一个干净的 user namespace 上它本应成功。最可能的解释是：那个已经运行了很久的 dockerd 实例，其 user namespace 在此前某个时刻已经被某次 binfmt_misc 挂载遮蔽过（该 daemon 的历史不在本项目的记录范围内）。**但触发那次挂载的具体事件没有记录，本报告不声称知道它是什么。** 报告 §10 把这一点列为已知的证据缺口：本报告能证明遮蔽机制存在、能被人为触发、也能被恢复，但不能证明探索阶段那一次失败就是由它造成的。

---

## C8 脚本缺陷：venv 建不起来却让实验以 rc=0 结束

**现象。** 为了改用较新的解释器重测 cibuildwheel（见 C5），删掉旧 venv 后重跑 E16 / E22。两个实验都在 1 秒内以 **rc=0** 结束，日志内容却全是 `.../.venv-cibw/bin/cibuildwheel: 没有那个文件或目录`。

**成因。** 两处叠加。其一，`/usr/bin/python3.12 -m venv` 在本机失败（Ubuntu 把 `venv` 拆在 `python3.12-venv` 包里，未安装），而建 venv 的代码在 `run_exp` 之外、输出被丢弃，失败没有被看见。其二，`run_exp` 记录的退出码来自实验脚本的**最后一条命令**，而 E16 的最后一条是 `ls -l "$OUT"`——它总会成功，于是把前面所有失败都掩盖了。

**修法。** `scripts/lib.sh` 新增 `ensure_cibuildwheel()`，建 venv 失败时打印可操作的提示并返回非 0；E16 末尾补一条硬判据：没有产出 `.whl` 就 `exit 1`。宿主补装 `python3.12-venv` 后两个实验重跑通过，测到的是 cibuildwheel 4.2.0。

**教训。** 「最后一条命令成功」不等于「实验成功」。凡是有明确产物的实验，都要在末尾对产物本身做断言。

---

## C9 测量缺陷：单平台镜像被误判为「架构未知」

**现象。** E21 的首版用 `docker manifest inspect` 探测镜像，`ghcr.io/loong64/manylinux_2_38_loongarch64`、`loongarch64/debian`、`quay.io/pypa/manylinux_2_28_aarch64` 这些镜像都被记成「可得但架构为空」，因而 `has_loong64` 全部为 NO——**其中两个恰恰是 loongarch64 镜像**。

**成因。** 单平台镜像的 manifest 不是 manifest list，没有顶层 `architecture` 字段，普通 `inspect` 输出里根本没有可解析的架构信息。

**修法。** 改用 `docker manifest inspect --verbose`，它会输出 `Descriptor.platform`，对单平台镜像同样适用。重跑后 `loongarch64/debian:latest` 与 `ghcr.io/loong64/manylinux_2_38_loongarch64:latest` 正确显示为含 loong64。

**影响。** 这直接改变了报告的一个事实陈述：含 loong64 的可用镜像不止 `ghcr.io/loong64` 一个命名空间，`loongarch64/debian` 也在其中。首版汇报里「`loongarch64/debian` 不可用」的说法据此撤销。

---

## C10 证据缺口：aarch64 的 Rust 产物架构其实没被验证过

**现象。** 报告表格里写着两侧 Rust 产物的 ELF 架构分别是 ARM aarch64 与 LoongArch，但 `verify.py` 的断言在 aarch64 一侧失败。回看日志，`rust:1-slim` 容器里那行 `file target/release/rsdemo` 的输出是 `file: command not found`——**该判据从未真正执行过**，表格里的那一格是想当然写上去的。

**成因。** 实验脚本假设容器里有 `file`。`gcc:14` 与 Debian 系镜像有，`rust:1-slim` 没有。

**修法。** 在 `scripts/lib.sh` 里加一个只依赖 coreutils `od` 的 `elf_machine()`，直接读 ELF 头偏移 0x12 处的 `e_machine`（0xB7 = AArch64，0x102 = LoongArch），两个 Rust 实验都改用它，`file` 存在时仍打印作为旁证。重跑后 aarch64 侧为 `EM_AARCH64(0xB7)`、loongarch64 侧为 `EM_LOONGARCH(0x102)`。

**过程中还踩了两次 heredoc 的坑**，一并记下：第一次把片段变量写成了不会展开的形式，第二次忘了转义 `$(...)`——未加引号的 heredoc 会**在宿主机上**执行命令替换，于是 `RUST_ELF_MACHINE=` 被提前求值成空串。

**教训。** 这一条是 `verify.py` 抓出来的，不是人看出来的。它正好说明了为什么「正文里的每个数字都必须有一条机器断言」不是形式主义——没有这条断言，一个从未执行过的判据会以「已验证」的形式留在报告里。
