#!/usr/bin/env python3
"""对 report.md 与 README.md 的每一条事实性主张做机器核对。

设计意图。本仓库主张「正文里的每个测量值都可以被追溯到落盘的实验日志」。这个主张本身
必须是可执行的，否则它只是一句自我表扬。本脚本把它变成一个通过/失败的判定：每条断言由
derived/stats.json（或落盘的 CSV / 文件系统）算出一个字符串，再要求该字符串**逐字出现**
在正文中。任何一条不匹配即退出码非 0。

用法：
    python3 scripts/verify.py            # 全量核对，失败时退出码 1
    python3 scripts/verify.py --list     # 只列出全部断言及其期望值
"""
from __future__ import annotations

import json
import re
import sys
from pathlib import Path

ROOT = Path(__file__).resolve().parent.parent
S = json.loads((ROOT / "derived" / "stats.json").read_text(encoding="utf-8"))
REPORT = (ROOT / "report.md").read_text(encoding="utf-8")
README = (ROOT / "README.md").read_text(encoding="utf-8")
CORPUS = REPORT + "\n" + README

CHECKS: list[tuple[str, str, bool]] = []


def a(label: str, needle: str, corpus: str = CORPUS) -> None:
    """断言 needle 逐字出现在正文中。"""
    CHECKS.append((label, needle, needle in corpus))


def t(label: str, cond: bool, note: str = "") -> None:
    """断言一个由落盘数据算出的布尔条件为真（用于结构性检查）。"""
    CHECKS.append((label, note or "(布尔条件)", bool(cond)))


def num(x) -> str:
    f = float(x)
    return str(int(f)) if f == int(f) else str(x)


# ================================================================ 规模与元数据
a("实验个数（抬头）", f'实验 **{S["experiment_count"]} 个**')
a("实验日", f'实验日 **{S["baseline_date"]}**')
a("累计耗时", f'累计耗时 {S["experiment_total_seconds"]} 秒')
a("统计量个数", f'{len(S)} 个统计量')
t("全部实验以 0 退出", S["experiment_nonzero_exit"] == [], "experiment_nonzero_exit == []")
a("全部以 0 退出（正文表述）", f'{S["experiment_count"]} 个实验全部以 0 退出')
a("表数量", f'可复算表 **{len(list((ROOT / "derived" / "tables").glob("*.csv")))} 张**')
a("图数量", f'图 **{len(list((ROOT / "figures").glob("*.png")))} 张**')
a("一手资料数量", f'一手资料 **{sum(1 for _ in (ROOT / "sources" / "manifest.csv").read_text(encoding="utf-8").splitlines()) - 1} 项**')

# ================================================================ E01 环境
a("内核完整版本串", S["host_kernel"])
a("发行版", S["host_distro"])
a("CPU 型号", S["host_cpu_model"])
a("核数与内存", f'{S["host_nproc"]} 线程 / {S["host_mem_gib"]} GiB')
a("CONFIG_BINFMT_MISC", S["kernel_binfmt_misc_config"])
a("apparmor userns 限制", f'kernel.apparmor_restrict_unprivileged_userns = {S["apparmor_userns_restrict"]}')
a("Docker 版本", f'Docker | {S["docker_version"]}')
a("存储驱动", f'存储驱动 {S["docker_storage_driver"]}')
t("确认是 rootless", S["docker_rootless"], "docker_rootless is True")
a("rootful docker 状态", f'系统级 `docker.service` | {S["rootful_docker_state"]}')
a("运行内核落在语义生效侧", f'这台机器运行的是 {S["host_kernel_release"]}')

# ================================================================ E02 emulator
a("qemu 包版本", f'`{S["qemu_pkg_version"]}`')
a("qemu-user 自述版本", f'qemu-user 自述版本 {S["qemu_user_version"]}')
a("emulator 入口/别名/实际数",
  f'{S["qemu_entry_count"]} 个 `qemu-<arch>-static` 入口，其中 {S["qemu_alias_count"]} 个是别名符号链接'
  f'（如 `qemu-arm64-static -> qemu-aarch64-static`），不同 emulator {S["qemu_distinct_emulator_count"]} 个')
t("入口数 = 别名数 + 实际 emulator 数",
  S["qemu_entry_count"] == S["qemu_alias_count"] + S["qemu_distinct_emulator_count"],
  "42 = 7 + 35")
t("包内含 loongarch64 emulator", S["qemu_has_loongarch64"], "qemu_has_loongarch64")
a("注册模板 flags", f'flags 是 `{S["binfmt_conf_aarch64_flags"]}`')
a("内核读回 flags", f'读回是 `{S["host_binfmt_aarch64_flags"]}`')
t("interpreter 是静态 ELF", S["binfmt_interp_is_static_elf"], "binfmt_interp_is_static_elf")

# ================================================================ E03 宿主 binfmt
a("宿主 handler 数（摘要）", f'躺着 {S["host_binfmt_qemu_handler_count"]} 个 handler')
a("宿主 handler 数（§5 表述）", f'**宿主机初始命名空间里的 {S["host_binfmt_qemu_handler_count"]} 个 qemu handler 全程一个没变**')
a("宿主 handler 数（§5.1）", f'此时宿主有 {S["host_binfmt_qemu_handler_count"]} 个 qemu handler')
a("宿主 handler 数（E06 后）", f'宿主 handler 仍是 {S["e06_host_handler_count_after"]} 个')
t("宿主 handler 数三处一致", S["host_binfmt_qemu_handler_count"] == S["e05_host_handler_count"]
  == S["e06_host_handler_count_after"] == S["e07_host_handler_count_after"],
  "E03/E05/E06/E07 观察到的宿主 handler 数相同")

# ================================================================ E04 内核二分
a("per-userns 起始版本（摘要）", f'自 Linux **{S["kernel_perusrns_first_tag"]}** 起')
a("per-userns 起始版本（§4.1）", f'per-userns 语义**自 {S["kernel_perusrns_first_tag"]} 起生效**')
a("二分零引用区间", f'v5.18 至 v6.6 的 `fs/binfmt_misc.c` 内 `current_user_ns` 出现次数恒为 0')
t("二分覆盖 11 个版本", S["kernel_bisect_versions_checked"] == 11, "检查了 11 个内核 tag")
t("v5.18–v6.6 引用数确为 0", S["kernel_bisect_zero_ref_tags"] ==
  ["v5.18", "v5.19", "v6.0", "v6.1", "v6.2", "v6.3", "v6.4", "v6.5", "v6.6"],
  "零引用的 tag 集合")
t("父链遍历存在于源码", S["kernel_parent_walk_present"], "kernel_parent_walk_present")
a("v6.6 及更早行数", "文件长度稳定在 835–836 行")
a("v6.7 行数", "v6.7 起跳到 1089 行")
a("引入提交与日期", "`21ca59b365c0`（`binfmt_misc: enable sandboxed mounts`，Christian Brauner），**作者日期 2021-10-28**")

# ================================================================ E05–E08 四态
t("E05 aarch64 含嵌套 exec 通过", S["e05_arm64_nested_ok"], "e05_arm64_nested_ok")
t("E05 loongarch64 含嵌套 exec 通过", S["e05_loong_nested_ok"], "e05_loong_nested_ok")
t("E06 前置状态可用", S["e06_before_ok"], "e06_before_ok")
t("E06 挂载成功", S["e06_mount_ok"], "e06_mount_ok")
t("E06 容器内实例为空", S["e06_container_instance_is_empty"], "e06_container_instance_is_empty")
a("E06 空实例内容", "列出的内容是 `register status`")
t("E06 后 aarch64 ENOEXEC", S["e06_after_arm64_enoexec"], "e06_after_arm64_enoexec")
t("E06 后 loongarch64 ENOEXEC", S["e06_after_loong_enoexec"], "e06_after_loong_enoexec")
t("E06 重试三次均失败", S["e06_retry_all_failed"] and S["e06_retry_count"] == 3, "3 次重试全部失败")
a("E06 重试表述", "连测三次均失败")
t("E07 前置状态可用", S["e07_before_ok"], "e07_before_ok")
t("E07 自报安装成功", S["e07_install_self_report"] == [["arm64", "OK"], ["loong64", "OK"]]
  or [list(x) for x in S["e07_install_self_report"]] == [["arm64", "OK"], ["loong64", "OK"]],
  "installing: arm64 OK / loong64 OK")
a("E07 自报文本", "它自报 `installing: arm64 OK`")
t("E07 退出后 emulators 为 null", S["e07_emulators_null_after_exit"], "e07_emulators_null_after_exit")
a("E07 emulators null 字段", '"emulators": null')
t("E07 遗留实例为空", S["e07_leftover_is_empty"], "e07_leftover_is_empty")
t("E07 后两架构均 ENOEXEC", S["e07_after_arm64_enoexec"] and S["e07_after_loong_enoexec"],
  "e07_after_{arm64,loong}_enoexec")
t("E08 前置为被遮蔽", S["e08_before_enoexec"], "e08_before_enoexec")
t("E08 userns 确实改变", S["e08_userns_changed"], "e08_userns_changed")
a("E08 重启前 userns inode", f'重启前为 `{S["e08_userns_before"]}`')
a("E08 初始 userns inode", f'与初始命名空间 `{S["e08_init_userns"]}` 明确不同')
t("E08 初始与容器 userns 不同", S["e08_userns_before"] != S["e08_init_userns"],
  "dockerd 的 userns 不是初始 userns")
t("E08 恢复后两架构可用", S["e08_after_arm64_ok"] and S["e08_after_loong_ok"], "e08 恢复")
a("摘要里的 userns inode", f'inode 由 `{S["e08_userns_before"]}` 变为另一个值')

# ================================================================ E09 keeper
t("keeper 注册 6 个架构", len(S["e09_registered_arches"]) == 6, "e09_registered_arches 长度为 6")
a("keeper 注册行数表述", f'应看到 registered qemu-aarch64 等 {len(S["e09_registered_arches"])} 行')
a("keeper 注册架构数（§6.2）", f'本次注册了 {len(S["e09_registered_arches"])} 个架构')
t("六架构 smoke 全通过", S["e09_smoke_pass_count"] == 6, "e09_smoke_pass_count == 6")
a("smoke 通过表述", f'`smoke test` {S["e09_smoke_pass_count"]}/6 通过')
for plat, arch in (("linux/arm64", "aarch64"), ("linux/arm/v7", "armv7l"), ("linux/loong64", "loongarch64"),
                   ("linux/riscv64", "riscv64"), ("linux/ppc64le", "ppc64le"), ("linux/s390x", "s390x")):
    a(f"smoke 行 {plat}", f'| `{plat}` | `{arch}` |')
    t(f"smoke 实测 {plat}", S["e09_smoke"].get(plat.split("/", 1)[1]) == arch, f"{plat} → {arch}")
t("keeper 注册指向镜像内路径", S["e09_keeper_interp_in_image"], "e09_keeper_interp_in_image")
a("keeper 注册的 interpreter 路径", "`/qemu/qemu-aarch64-static`")
a("keeper 注册 flags", f'以 `{S["e09_keeper_flags"]}` 标志写入')
t("韧性 A：删除后失效", S["e09_resilience_kill_breaks"], "e09_resilience_kill_breaks")
t("韧性 B：容器重启后恢复", S["e09_resilience_container_restart_ok"], "e09_resilience_container_restart_ok")
t("韧性 C：dockerd 重启后恢复", S["e09_resilience_daemon_restart_arm64_ok"]
  and S["e09_resilience_daemon_restart_loong_ok"], "e09 韧性 C")

# ================================================================ E10 无 root
t("E10 身份非 root", not S["e10_is_root"], "e10_is_root is False")
a("E10 解出 emulator 数", f'解出 {S["e10_extracted_emulator_count"]} 个 emulator 入口（含 loongarch64）')
t("E10 解出数与宿主已装一致", S["e10_extracted_emulator_count"] == S["qemu_entry_count"],
  "解包所得与宿主已安装的入口数相同")
t("E10 含 loongarch64", S["e10_has_loongarch64"], "e10_has_loongarch64")
t("E10 校验和与宿主一致", S["e10_sha256_matches_installed"], "e10_sha256_matches_installed")

# ================================================================ E11 显式解释器
t("E11 前提确为不可用", S["e11_binfmt_unavailable_precondition"], "e11_binfmt_unavailable_precondition")
t("E11 T1 单进程成功", S["e11_t1_single_process_ok"], "e11_t1_single_process_ok")
t("E11 T2 嵌套 exec 失败", S["e11_t2_nested_exec_failed"], "e11_t2_nested_exec_failed")
t("E11 T2 父 shell 活到最后", S["e11_t2_reached_end"], "e11_t2_reached_end")
a("E11 T2 报错原文", "`/bin/sh: uname: Exec format error`")
a("E11 T3 段错误次数", f'观察到 **{S["e11_t3_segfault_count"]} 次 `Segmentation fault (core dumped)`**')
t("E11 T3 无子进程成功", not S["e11_t3_any_child_succeeded"], "e11_t3_any_child_succeeded is False")
t("E11 T3 未出现 ENOEXEC 文本", S["e11_t3_enoexec_count"] == 0, "T3 的失败形态与 T2 不同")

# ================================================================ C/D 工具链
a("aarch64 gcc", f'| gcc 版本 | {S["arm64_cc_gcc_version"]} | {S["loong_cc_gcc_version"]} |')
a("aarch64 架构宏", f'`{S["arm64_cc_arch_macro"]}`')
a("loongarch64 架构宏", f'`{S["loong_cc_arch_macro"]}`')
a("ELF Machine 行", f'| `readelf -h` Machine | {S["arm64_cc_elf_machine"]} | {S["loong_cc_elf_machine"]} |')
a("C++ 标准宏", f'`__cplusplus = {S["arm64_cc_cpp_std"]}`')
t("两侧 C 均通过", S["arm64_cc_c_ok"] and S["loong_cc_c_ok"], "C 编译")
t("两侧 C++ 均通过", S["arm64_cc_cpp_ok"] and S["loong_cc_cpp_ok"], "C++ 编译")
t("C++ 计算结果正确", S["arm64_cc_cpp_sum"] == 500500 and S["loong_cc_cpp_sum"] == 500500, "sum=500500")
a("rustc 版本行", f'| rustc / cargo | {S["arm64_rust_rustc_version"]} | {S["loong_rust_rustc_version"]} |')
a("cargo 构建耗时行",
  f'| `cargo build --release`（含 `{S["arm64_rust_dep_downloaded"]}` 依赖） | '
  f'{S["arm64_rust_cargo_build_seconds"]} 秒 | {S["loong_rust_cargo_build_seconds"]} 秒 |')
t("两侧 Rust 结果正确", S["arm64_rust_sum_correct"] and S["loong_rust_sum_correct"], "Rust sum")
t("两侧 Rust 产物架构正确", S["arm64_rust_elf_is_target_arch"] and S["loong_rust_elf_is_target_arch"], "Rust ELF")

# ================================================================ wheel
a("aarch64 manylinux 基础发行版", f'{S["arm64_wheel_image_os"]} {S["arm64_wheel_image_os_version"]}')
a("loongarch64 manylinux 基础发行版", f'{S["loong_wheel_image_os"]} {S["loong_wheel_image_os_version"]}')
a("auditwheel 版本行", f'| auditwheel | {S["arm64_wheel_auditwheel_version"]} | {S["loong_wheel_auditwheel_version"]} |')
a("CPython 版本行", f'| CPython | {S["arm64_wheel_python_version"]} | {S["loong_wheel_python_version"]} |')
a("aarch64 未修复 wheel", f'`{S["arm64_wheel_unrepaired_wheel"]}`')
a("loongarch64 未修复 wheel", f'`{S["loong_wheel_unrepaired_wheel"]}`')
a("aarch64 平台 tag", f'`{S["arm64_wheel_detected_platform_tag"]}`')
a("loongarch64 平台 tag", f'`{S["loong_wheel_detected_platform_tag"]}`')
a("aarch64 glibc 符号", f'`{S["arm64_wheel_glibc_symbol_req"]}`')
a("loongarch64 glibc 符号", f'`{S["loong_wheel_glibc_symbol_req"]}`')
a("aarch64 repair tags", f'`{S["arm64_wheel_new_wheel_tags"]}`')
a("loongarch64 repair tags", f'`{S["loong_wheel_new_wheel_tags"]}`')
t("两侧 import 均成功", S["arm64_wheel_import_ok"] and S["loong_wheel_import_ok"], "wheel import")
a("loongarch64 镜像 CPython 数", f'内提供 {len(S["loong_wheel_cpython_versions"])} 个 CPython')
t("白名单导致无需打包", S["arm64_wheel_needs_no_external_libs"] and S["loong_wheel_needs_no_external_libs"],
  "auditwheel 报告 no external shared libraries")

# ================================================================ E15 graft
t("E15 报告缺少外部库", S["e15_external_lib_reported"], "e15_external_lib_reported")
a("E15 被 graft 的文件", f'`{S["e15_grafted_file"]}`')
t("E15 删库后 import 成功", S["e15_import_ok_after_host_lib_removed"], "e15_import_ok_after_host_lib_removed")
a("E15 RUNPATH", f'`{S["e15_rpath"]}`')

# ================================================================ E16 / E22 / E23
a("cibuildwheel 版本", f'**cibuildwheel {S["e16_cibuildwheel_version"]}**')
a("cibuildwheel 构建标识", f'`{S["e16_build_identifier"]}`')
t("cibuildwheel 测试通过", S["e16_test_ok"], "e16_test_ok")
a("cibuildwheel 产出数", f'产出 {S["e16_wheel_count"]} 个 wheel')
t("cibuildwheel 上游无 loongarch64", not S["e22_upstream_has_loongarch64"], "e22_upstream_has_loongarch64 is False")
t("cibuildwheel 上游有 riscv64", S["e22_upstream_has_riscv64"], "e22_upstream_has_riscv64")
t("本机版本亦不支持", not S["e22_local_loongarch64_supported"], "e22_local_loongarch64_supported is False")
a("cibuildwheel 拒绝文本", "`Invalid architecture 'loongarch64'`")
t("auditwheel 上游支持 loongarch64", S["e22_auditwheel_supports_loongarch64"], "e22_auditwheel_supports_loongarch64")
a("auditwheel loong 命中数", f'全文命中 {S["e22_auditwheel_loong_hits"]} 处')
a("buildx 版本", f'**buildx {S["e23_buildx_version"]}**')
t("buildx 多架构成功", S["e23_multiarch_amd64_arm64_ok"], "e23_multiarch_amd64_arm64_ok")
t("官方 base 缺 loong64 平台", S["e23_official_base_loong_failed"], "e23_official_base_loong_failed")
a("官方 base 失败原文", f'`{S["e23_official_base_loong_reason"]}`')
t("loong64 base 构建成功", S["e23_loong_base_build_ok"], "e23_loong_base_build_ok")
t("构建中容器内 gcc 真的执行", S["e23_loong_in_container_gcc_ok"], "e23_loong_in_container_gcc_ok")
a("loong64 镜像自述架构", f'自述架构为 `{S["e23_image_arch_loong64"]}`')

# ================================================================ E21 生态
a("镜像普查规模", f'普查 {S["image_probe_count"]} 个镜像，{S["image_available_count"]} 个可得')
t("官方 pypa 无 loongarch64", not S["image_official_manylinux_loong_available"],
  "image_official_manylinux_loong_available is False")
t("官方 pypa 有 aarch64", S["image_official_manylinux_aarch64_available"],
  "image_official_manylinux_aarch64_available")
t("Docker 官方镜像全覆盖 arm64", S["image_official_docker_covers_arm64"], "image_official_docker_covers_arm64")
t("Docker 官方镜像无一覆盖 loong64", not S["image_official_docker_covers_loong64"],
  "image_official_docker_covers_loong64 is False")
a("Docker 官方镜像探测数", f'探测的 {len(S["image_official_docker_probed"])} 个')
t("loongnix registry 失效", not S["image_loongnix_available"], "image_loongnix_available is False")
a("含 loong64 镜像数", f'**含 loong64 的可用镜像共 {S["image_with_loong64_count"]} 个**')
a("含 loong64 命名空间", f'来自 `{S["image_loong64_namespaces"][0]}` 与 `{S["image_loong64_namespaces"][1]}` 两个非官方命名空间')

# ================================================================ E24 性能
b = S["bench"]
a("重复次数", f'每项重复 {S["bench_repeats"]} 次取中位数')
a("native 编译中位", f'| `gcc -O2` 编译 3204 行数学密集源文件（中位） | {b["native_x86_64"]["compile_median_ms"]} ms '
  f'| {b["qemu_aarch64"]["compile_median_ms"]} ms（**{S["bench_compile_slowdown_arm64"]}×**） '
  f'| {b["qemu_loong64"]["compile_median_ms"]} ms（**{S["bench_compile_slowdown_loong64"]}×**） |')
a("运行中位行", f'| 编译产物热循环运行（中位） | {b["native_x86_64"]["runtime_median_ms"]} ms '
  f'| {b["qemu_aarch64"]["runtime_median_ms"]} ms（**{S["bench_runtime_slowdown_arm64"]}×**） '
  f'| {b["qemu_loong64"]["runtime_median_ms"]} ms（**{S["bench_runtime_slowdown_loong64"]}×**） |')
a("倍率区间（摘要）", f'编译（翻译编译器自身）aarch64 慢 **{S["bench_compile_slowdown_arm64"]}×**、'
  f'loongarch64 慢 **{S["bench_compile_slowdown_loong64"]}×**；运行编译产物 aarch64 慢 '
  f'**{S["bench_runtime_slowdown_arm64"]}×**、loongarch64 慢 **{S["bench_runtime_slowdown_loong64"]}×**')
a("倍率区间（§9）", f'整体落在 {S["bench_slowdown_min"]}× 到 {S["bench_slowdown_max"]}× 之间')
a("倍率区间（结论）", f'模拟的代价在 {S["bench_slowdown_min"]}× 到 {S["bench_slowdown_max"]}× 之间')
lo = min(b["qemu_loong64"]["runtime_ms"]); hi = max(b["qemu_loong64"]["runtime_ms"])
a("loongarch64 运行离散度", f'（{lo}–{hi} ms）')

# ================================================================ 图与表的引用完整性
for p in sorted((ROOT / "figures").glob("*.png")):
    t(f"图被正文引用：{p.name}", f"figures/{p.name}" in CORPUS, f"figures/{p.name}")
for p in sorted((ROOT / "derived" / "tables").glob("*.csv")):
    t(f"表存在：{p.name}", p.stat().st_size > 0, str(p.name))

# ================================================================ 结构性检查
t("corrections.md 存在且非空", (ROOT / "audit" / "corrections.md").stat().st_size > 2000, "audit/corrections.md")
t("quotes.md 存在且非空", (ROOT / "sources" / "quotes.md").stat().st_size > 2000, "sources/quotes.md")
t("sources/manifest.csv 存在", (ROOT / "sources" / "manifest.csv").exists(), "sources/manifest.csv")
t("AGENTS.md 是指向 CLAUDE.md 的符号链接",
  (ROOT / "AGENTS.md").is_symlink() and (ROOT / "AGENTS.md").readlink().name == "CLAUDE.md", "AGENTS.md")
t("每个实验都有日志与元数据",
  all((ROOT / "raw" / f"{i}.log").exists() and (ROOT / "raw" / "meta" / f"{i}.json").exists()
      for i in S["experiment_ids"]), "raw/*.log 与 raw/meta/*.json 齐全")
_corr = (ROOT / "audit" / "corrections.md").read_text(encoding="utf-8")
_ncorr = len(re.findall(r"^## C\d+ ", _corr, re.M))
a("自查错误条数", f'自查并记录的自身错误 **{_ncorr} 条**')

# 自指：正文声明的断言条数必须等于实际执行的条数
_declared = len(CHECKS) + 2
a("断言总数（report 抬头）", f'机器核对断言 **{_declared} 条**')
a("断言总数（附录 C）", f'正文 × derived/ 的 {_declared} 条断言')


def main() -> int:
    if "--list" in sys.argv:
        for label, needle, _ in CHECKS:
            print(f"{label}\n    {needle}")
        return 0
    bad = [(l, n) for l, n, ok in CHECKS if not ok]
    for label, needle in bad:
        print(f"[FAIL] {label}\n       期望出现：{needle!r}")
    print(f"\n{len(CHECKS) - len(bad)}/{len(CHECKS)} 条断言通过")
    return 1 if bad else 0


if __name__ == "__main__":
    sys.exit(main())
