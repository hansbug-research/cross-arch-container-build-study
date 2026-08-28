# 引文档案

本文件登记报告正文所依赖的每一条外部事实的**逐字原文**。规则与 `CLAUDE.md` 一致：正文里出现的任何关于内核语义、工具行为、上游支持状态的断言，必须先在此处登记原文；定位不到原文的一律撤销并记入 §9。

全文不随仓库分发。每项的 URL、字节数、SHA-256、取回日期见 [`manifest.csv`](manifest.csv)；用 `python3 scripts/fetch_sources.py` 可重新取回并核对校验和。

---

## 1. binfmt_misc 的 per-user-namespace 语义

### 1.1 引入这一语义的提交

来源：`kernel_commit_21ca59b365c0.json`（Linux 提交 `21ca59b365c0`，Christian Brauner，作者日期 2021-10-28，标题 `binfmt_misc: enable sandboxed mounts`）。该提交同时修改 `fs/binfmt_misc.c`、`include/linux/binfmts.h`、`include/linux/user_namespace.h`、`kernel/user.c`、`kernel/user_namespace.c`。

关于**改动之前**的行为（即广泛流传的「全局」说法所描述的世界）：

> While binfmt_misc can currently only be mounted in the initial user namespace, binary types registered in this binfmt_misc instance are available to all sandboxes (Either by having them installed in the sandbox or by registering the binary type with the F flag causing the interpreter to be opened right away). So binfmt_misc binary types are already delegated to sandboxes implicitly.

关于**改动之后**的键控模型（这是「实例按 user namespace 归属、同一 ns 内重复挂载得到同一实例」的权威表述）：

> Similar to other filesystem such as nfsd, mqueue, and sunrpc we use keyed superblock management. The key determines whether we need to create a new superblock or can reuse an already existing one. We use the user namespace of the mount as key. This means a new binfmt_misc superblock is created once per user namespace creation. Subsequent mounts of binfmt_misc in the same user namespace will mount the same binfmt_misc instance.

关于**查找时的父命名空间遍历**（这是报告 §4.2 结论的直接依据）：

> This also allows us to retrieve the relevant binfmt_misc instance based on the caller's user namespace which can be done in a simple (bounded to 32 levels) loop.

### 1.2 查找函数的源码

来源：`kernel_binfmt_misc_v6.8.c`，函数 `load_binfmt_misc()`。函数上方的 kernel-doc 注释逐字如下：

> ```
> /**
>  * load_binfmt_misc - load the binfmt_misc of the caller's user namespace
>  *
>  * To be called in load_misc_binary() to load the relevant struct binfmt_misc.
>  * If a user namespace doesn't have its own binfmt_misc mount it can make use
>  * of its ancestor's binfmt_misc handlers. This mimicks the behavior of
>  * pre-namespaced binfmt_misc where all registered binfmt_misc handlers where
>  * available to all user and user namespaces on the system.
>  *
>  * Return: the binfmt_misc instance of the caller's user namespace
>  */
> ```

函数体逐字如下（`while` 循环即上文所称的「bounded to 32 levels loop」，末尾回退到静态实例 `init_binfmt_misc`）：

> ```c
> static struct binfmt_misc *load_binfmt_misc(void)
> {
> 	const struct user_namespace *user_ns;
> 	struct binfmt_misc *misc;
>
> 	user_ns = current_user_ns();
> 	while (user_ns) {
> 		/* Pairs with smp_store_release() in bm_fill_super(). */
> 		misc = smp_load_acquire(&user_ns->binfmt_misc);
> 		if (misc)
> 			return misc;
>
> 		user_ns = user_ns->parent;
> 	}
>
> 	return &init_binfmt_misc;
> }
> ```

**这段代码是「遮蔽」现象的全部解释**：回退的终止条件是「找到第一个非 NULL 的实例」，而不是「找到第一个非空的实例」。一个已分配但条目为空的实例会立刻返回，父链上真正装着 handler 的实例再也不会被访问到。

### 1.3 实例何时诞生

来源：`kernel_binfmt_misc_v6.8.c`，函数 `bm_fill_super()`。注释与代码逐字如下：

> ```c
> 	/*
> 	 * Lazily allocate a new binfmt_misc instance for this namespace, i.e.
> 	 * do it here during the first mount of binfmt_misc. We don't need to
> 	 * waste memory for every user namespace allocation. It's likely much
> 	 * more common to not mount a separate binfmt_misc instance than it is
> 	 * to mount one.
> 	 */
> 	misc = user_ns->binfmt_misc;
> 	if (!misc) {
> 		misc = kzalloc(sizeof(struct binfmt_misc), GFP_KERNEL);
> ```

即：**该 user namespace 内的第一次挂载**就会分配实例，与是否注册过任何 handler 无关。

### 1.4 实例何时消亡

来源：`kernel_binfmt_misc_v6.8.c`，`bm_put_super()` 全文——注意它只归还 user namespace 的引用，不释放 `binfmt_misc` 实例：

> ```c
> static void bm_put_super(struct super_block *sb)
> {
> 	struct user_namespace *user_ns = sb->s_fs_info;
>
> 	sb->s_fs_info = NULL;
> 	put_user_ns(user_ns);
> }
> ```

实例的真正释放点在 `kernel/user_namespace.c` 的 `free_user_ns()`（来源 `kernel_user_namespace_v6.8.c`）：

> ```c
> #if IS_ENABLED(CONFIG_BINFMT_MISC)
> 		kfree(ns->binfmt_misc);
> #endif
> ```

因此**实例的寿命等于 user namespace 的寿命**，而不是挂载的寿命。这解释了为什么「卸载后遮蔽仍然存在」，以及为什么「重启 dockerd（重建 userns）能恢复」。

### 1.5 初始命名空间为什么总是有实例

来源：`kernel_user_c_v6.8.c`。静态实例与 `init_user_ns` 的初值：

> ```c
> #if IS_ENABLED(CONFIG_BINFMT_MISC)
> struct binfmt_misc init_binfmt_misc = {
> 	.entries = LIST_HEAD_INIT(init_binfmt_misc.entries),
> 	.enabled = true,
> 	.entries_lock = __RW_LOCK_UNLOCKED(init_binfmt_misc.entries_lock),
> };
> EXPORT_SYMBOL_GPL(init_binfmt_misc);
> #endif
> ```

以及 `init_user_ns` 的字段初始化：

> ```c
> #if IS_ENABLED(CONFIG_BINFMT_MISC)
> 	.binfmt_misc = &init_binfmt_misc,
> #endif
> ```

### 1.6 条目的寿命与 `F` 标志

来源：`kernel_commit_79055d82772b.json`（Linux 提交 `79055d82772b`，Christian Brauner，作者日期 2026-07-28，标题 `binfmt_misc: don't let an 'F' entry pin its own instance`）。该提交本身修的是一个 DoS，但它的第一段是关于「`F` 条目与实例寿命关系」最权威的一段表述：

> An entry registered with 'F' opens its interpreter at registration time and holds that file until the entry is freed. Any entry nobody removes by hand only gets closed once the binfmt_misc superblock is shut down.

**报告只引用这一段用于说明寿命关系**，不引用该提交所修复的漏洞本身——那个漏洞需要把 interpreter 指向实例自身的文件或用作 overlayfs lower layer，与本报告的任何操作都无关。

同一提交中另有一句界定了适用范围，用于说明本报告的结论不适用于 6.7 之前的内核：

> Before sandboxed mounts this needed global root against the single instance everyone shares, and the change doesn't apply to those trees anyway.

### 1.7 `F` 标志的规范定义

来源：`kernel_binfmt_misc_doc.rst`（Linux v6.8 `Documentation/admin-guide/binfmt-misc.rst`）：

> ``F`` - fix binary
>       The usual behaviour of binfmt_misc is to spawn the
>       binary lazily when the misc format file is invoked.  However,
>       this doesn't work very well in the face of mount namespaces and
>       changeroots, so the ``F`` mode opens the binary as soon as the
>       emulation is installed and uses the opened image to spawn the
>       emulator, meaning it is always available once installed,
>       regardless of how the environment changes.

这一段是报告 §5.3「keeper 镜像内的 emulator 路径对容器有效」的依据：注册时刻打开，之后与挂载命名空间无关。

---

## 2. 广泛流传的二手表述（本报告的直接纠正对象）

来源：`multiarch_qemu_user_static_readme.md`（`multiarch/qemu-user-static` 仓库 README，第 98 行）：

> As the `/proc/sys/fs/binfmt_misc` are common between host and inside of container, the register script modifies the file on host.

这句话在 6.7 之前是准确的，在 6.7 及之后对**非初始 user namespace** 不再准确：容器内的挂载会创建属于该 namespace 的独立实例，写入的是那个实例，而不是宿主的文件。报告 §4.1 把这一条列为需要按内核版本分段陈述的表述。

来源：`tonistiigi_binfmt_readme.md`，社区标准安装命令：

> ```bash
> docker run --privileged --rm tonistiigi/binfmt --install all
> docker run --privileged --rm tonistiigi/binfmt --install arm64,riscv64,arm
> ```

同一文件在 Docker-Compose 一节给出的建议与本报告在 rootless 场景下的实测结论方向相反，原文为：

> Only use container `restart-policy` as `no`, otherwise docker will keep restarting the container.

报告 §5.2 说明：在 rootless Docker 上恰恰需要一个**长期存活**的挂载持有者，因此该建议不能照搬（其原意是避免 `--install` 型容器反复重启，而本报告的 keeper 不是 `--install` 型容器）。

---

## 3. qemu-user 对 `execve` 的处理

来源：`qemu_linux_user_syscall.c`（QEMU v8.2.0 `linux-user/syscall.c`），函数 `do_execv()`。关键部分逐字如下：

> ```c
>     /*
>      * Although execve() is not an interruptible syscall it is
>      * a special case where we must use the safe_syscall wrapper:
>      * if we allow a signal to happen before we make the host
>      * syscall then we will 'lose' it, because at the point of
>      * execve the process leaves QEMU's control.
>      */
> ```

以及实际发起的调用：

> ```c
>     ret = is_execveat
>         ? safe_execveat(dirfd, exe, argp, envp, flags)
>         : safe_execve(exe, argp, envp);
> ```

即 qemu-user 把 guest 的 `execve` 翻译参数后**直接交给宿主内核**，唯一的特例是把 `/proc/self/exe` 改写为 `exec_path`：

> ```c
>     const char *exe = p;
>     if (is_proc_myself(p, "exe")) {
>         exe = exec_path;
>     }
> ```

它**不会**为 guest 架构的 ELF 重新拉起一份 qemu。因此在没有可用 binfmt handler 的环境里，被模拟进程的第一次 `execve` 就会拿到宿主内核的 `ENOEXEC`——这正是实验 E11 观察到的现象，也是「显式解释器」这条绕路无法用于编译的根本原因。

---

## 4. loongarch64 在上游工具链中的支持状态

### 4.1 cibuildwheel

来源：`cibuildwheel_architecture_main.py`（`pypa/cibuildwheel` 上游 `main` 分支）。`Architecture` 枚举的成员逐字为：

> ```python
> class Architecture(StrEnum):
>     x86_64 = auto()
>     i686 = auto()
>     aarch64 = auto()
>     ppc64le = auto()
>     s390x = auto()
>     armv7l = auto()
>     riscv64 = auto()
>     universal2 = auto()
>     arm64 = auto()
>     x86 = auto()
>     AMD64 = "AMD64"
>     ARM64 = "ARM64"
>     wasm32 = auto()
>     arm64_v8a = auto()
>     arm64_iphoneos = auto()
>     arm64_iphonesimulator = auto()
>     x86_64_iphonesimulator = auto()
> ```

`riscv64` 在列，`loongarch64` 不在列。全文中 `loong` 的出现次数为 0（由 `scripts/fetch_sources.py` 取回后在 E22 中现场统计，见 `raw/e22_cibuildwheel_loong.log`）。

### 4.2 auditwheel

来源：`auditwheel_manylinux_policy.json`（`pypa/auditwheel` 上游 `main` 分支的 manylinux 策略）。该文件中 `loongarch64` 作为 `symbol_versions` 的架构键出现，即 auditwheel 上游**已支持** loongarch64。逐条统计见 `raw/e22_cibuildwheel_loong.log`。

### 4.3 平台标签的命名依据

来源：`pep0600.rst`（PEP 600）。`manylinux_${GLIBCMAJOR}_${GLIBCMINOR}_${ARCH}` 这一通用方案不需要为每个新架构单独立 PEP，因此 `manylinux_2_36_loongarch64` 这类标签在规范层面是自然成立的；本报告 §7.4 据此区分「规范允许」与「官方镜像存在」这两件不同的事。

---

## 9. 已撤销的引用

- **「binfmt_misc 是 per-user-namespace 的，且不回退父命名空间」** —— 本项目探索阶段曾据此解释 rootless Docker 的失败，并写进了给委托方的第一版口头汇报。核对 `load_binfmt_misc()` 源码后**该表述被证伪**：回退是存在的（§1.2）。修正记录见 `audit/corrections.md` C1。
- **「per-userns 语义自 Linux 5.19 起生效」** —— 同一版汇报中的版本号断言。按 `fs/binfmt_misc.c` 的逐版本二分（E04），v5.18 至 v6.6 的该文件内 `current_user_ns` 出现次数均为 0，首次出现在 **v6.7**。修正记录见 `audit/corrections.md` C2。
- **「rootless Docker 无法使用宿主注册的 handler，必须自行注册」** —— 该表述被 E05 直接否证。修正后的表述见报告 §5.1。

## 10. 取了全文但未在正文引用其内容的资料

- `qemu_docs_user_main.rst`：取回用于交叉核对 user mode emulation 的官方描述，但正文关于 `execve` 的论断直接引用了源码（§3），未使用该文档的任何表述。
- `kernel_commit_b8206f516fe7.json`、`kernel_commit_79fdf39f1a31.json`：取回用于确认 `binfmt_misc` 在 2026 年仍处于活跃维护、以及挂载路径上的已知缺陷范围；正文未引用其内容。
- `kernel_binfmt_misc_v5.18.c` 至 `kernel_binfmt_misc_v6.6.c`：仅用于 E04 的版本二分统计，未逐字引用。
