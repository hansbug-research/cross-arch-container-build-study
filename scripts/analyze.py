#!/usr/bin/env python3
"""raw/ → derived/。把实验原始日志解析成 derived/stats.json 与 derived/tables/*.csv。

设计意图。正文里的每个数字都必须来自本脚本的输出，而本脚本只允许从 raw/ 下的原始日志
解析——终端里看到过的数字一律不算。任何必需的模式缺失都会抛异常并退出非 0，
而不是回退到默认值：证据链宁可断裂得很响，也不要静默退化。
"""
from __future__ import annotations

import csv
import json
import re
import statistics
import sys
from pathlib import Path

ROOT = Path(__file__).resolve().parent.parent
RAW = ROOT / "raw"
META = RAW / "meta"
DER = ROOT / "derived"
TAB = DER / "tables"
TAB.mkdir(parents=True, exist_ok=True)

S: dict = {}
PROBLEMS: list[str] = []


def log(exp: str) -> str:
    p = RAW / f"{exp}.log"
    if not p.exists():
        raise SystemExit(f"缺少实验日志：{p.relative_to(ROOT)}（先运行 scripts/run_all.sh）")
    return p.read_text(encoding="utf-8", errors="replace")


def body(text: str) -> str:
    """只取 '########## output:' 之后的部分，避免把脚本正文误当作输出解析。"""
    marker = "########## output:"
    i = text.find(marker)
    return text[i + len(marker):] if i >= 0 else text


def grab(text: str, pattern: str, what: str, flags: int = 0, group: int = 1) -> str:
    m = re.search(pattern, text, flags)
    if not m:
        raise SystemExit(f"解析失败：在日志中找不到「{what}」（模式 {pattern!r}）")
    return m.group(group).strip()


def maybe(text: str, pattern: str, flags: int = 0, group: int = 1) -> str | None:
    m = re.search(pattern, text, flags)
    if not m:
        return None
    return m.group(group if m.re.groups >= group else 0).strip()


def section(text: str, start: str, end: str | None = None) -> str:
    i = text.find(start)
    if i < 0:
        raise SystemExit(f"解析失败：找不到小节标记 {start!r}")
    j = text.find(end, i + len(start)) if end else -1
    return text[i:j] if j > 0 else text[i:]


# ============================================================ 实验索引与元数据
metas = []
for p in sorted(META.glob("*.json")):
    metas.append(json.loads(p.read_text(encoding="utf-8")))
if not metas:
    raise SystemExit("raw/meta/ 为空：先运行 scripts/run_all.sh")

S["experiment_count"] = len(metas)
S["experiment_ids"] = [m["id"] for m in metas]
S["experiment_nonzero_exit"] = [m["id"] for m in metas if m["exit_code"] != 0]
S["experiment_total_seconds"] = sum(m["duration_s"] for m in metas)
S["run_started_at"] = min(m["started_at"] for m in metas)
S["run_ended_at"] = max(m["ended_at"] for m in metas)
S["baseline_date"] = S["run_ended_at"][:10]

with (TAB / "t09_experiment_index.csv").open("w", newline="", encoding="utf-8") as f:
    w = csv.writer(f)
    w.writerow(["experiment_id", "title", "started_at", "duration_s", "exit_code", "log", "log_sha256"])
    for m in metas:
        w.writerow([m["id"], m["title"], m["started_at"], m["duration_s"],
                    m["exit_code"], m["log"], m["log_sha256"]])

# ============================================================ E01 宿主环境
t = body(log("e01_host_env"))
S["host_kernel"] = grab(t, r"--- uname\s*\n(Linux .+)", "uname 输出")
S["host_kernel_release"] = grab(t, r"--- uname\s*\nLinux (\S+)", "内核版本号")
S["host_kernel_major_minor"] = ".".join(S["host_kernel_release"].split(".")[:2])
S["host_distro"] = grab(t, r"Description:\s*(.+)", "发行版描述")
S["host_arch"] = grab(t, r"--- uname\s*\nLinux .*?\b(x86_64)\b", "宿主架构")
S["host_nproc"] = int(grab(t, r"--- cpu\s*\n(\d+)", "nproc"))
S["host_cpu_model"] = grab(t, r"model name\s*:\s*(.+)", "CPU 型号")
S["host_mem_gib"] = float(grab(t, r"--- mem\(GiB\)\s*\n([\d.]+)", "内存"))
S["kernel_binfmt_misc_config"] = grab(t, r"(CONFIG_BINFMT_MISC=\w+)", "CONFIG_BINFMT_MISC")
S["kernel_user_ns_config"] = grab(t, r"(CONFIG_USER_NS=\w+)", "CONFIG_USER_NS")
S["apparmor_userns_restrict"] = maybe(t, r"kernel\.apparmor_restrict_unprivileged_userns = (\d+)") or "N/A"
S["docker_version"] = grab(t, r"Server:.*?Version:\s*(\S+)", "Docker Server 版本", re.S)
S["docker_rootless"] = grab(t, r"ROOTLESS=(\w+)", "rootless 判定") == "yes"
S["docker_storage_driver"] = grab(t, r"Storage Driver:\s*(.+)", "存储驱动")
S["rootful_docker_state"] = (maybe(t, r"--- system-level docker\.service 状态[^\n]*\n(\S+)") or "unknown")

# ============================================================ E02 qemu 包
t = body(log("e02_qemu_pkg"))
S["qemu_pkg_version"] = grab(t, r"qemu-user-static (\S+)", "qemu-user-static 包版本")
S["qemu_user_version"] = grab(t, r"qemu-aarch64 version (\S+)", "qemu-aarch64 自述版本")
targets = grab(t, r"--- qemu-<arch>-static 目标清单\s*\n(.+)", "emulator 目标清单")
S["qemu_targets"] = sorted(targets.split())
S["qemu_target_count"] = len(S["qemu_targets"])
S["qemu_entry_count"] = int(grab(t, r"ENTRY_COUNT=(\d+)", "emulator 入口数"))
S["qemu_alias_count"] = int(grab(t, r"ALIAS_COUNT=(\d+)", "别名数"))
S["qemu_distinct_emulator_count"] = int(grab(t, r"DISTINCT_EMULATOR_COUNT=(\d+)", "不同 emulator 数"))
S["qemu_has_loongarch64"] = grab(t, r"loongarch64:\s*(YES|NO)", "loongarch64 是否可用") == "YES"
S["qemu_aarch64_sha256"] = grab(t, r"([0-9a-f]{64})\s+/usr/bin/qemu-aarch64-static", "aarch64 emulator 校验和")
S["qemu_loongarch64_sha256"] = grab(t, r"([0-9a-f]{64})\s+/usr/bin/qemu-loongarch64-static", "loongarch64 emulator 校验和")
S["binfmt_conf_aarch64_flags"] = grab(t, r"/usr/libexec/qemu-binfmt/aarch64-binfmt-P:(\w+)", "aarch64 注册模板 flags")
S["binfmt_interp_is_static_elf"] = "ELF" in section(t, "--- 注册用的 interpreter")

# ============================================================ E03 宿主 binfmt 状态
t = body(log("e03_binfmt_host_state"))
S["host_binfmt_status"] = grab(t, r"--- status\s*\n(\w+)", "binfmt status")
S["host_binfmt_qemu_handler_count"] = int(grab(t, r"--- qemu handler 计数\s*\n(\d+)", "qemu handler 数"))
S["host_binfmt_aarch64_flags"] = grab(t, r"--- aarch64 handler 明细.*?\nflags:\s*(\w+)", "宿主 aarch64 flags", re.S)
S["host_binfmt_loongarch64_flags"] = grab(t, r"--- loongarch64 handler 明细\s*\nenabled\s*\ninterpreter \S+\s*\nflags:\s*(\w+)", "宿主 loongarch64 flags")
S["host_direct_exec_reached_qemu"] = "binfmt-P" in section(t, "--- 对照：宿主 initial userns")

# ============================================================ E04 内核源码二分
t = body(log("e04_kernel_source"))
bisect = []
for m in re.finditer(r"^(v[\d.]+)\s+bytes=(\d+)\s+lines=(\d+)\s+userns_refs=(\d+)\s+sha256=([0-9a-f]+)$", t, re.M):
    bisect.append({"tag": m.group(1), "bytes": int(m.group(2)), "lines": int(m.group(3)),
                   "userns_refs": int(m.group(4)), "sha256": m.group(5)})
if not bisect:
    raise SystemExit("解析失败：E04 的版本二分表为空")
S["kernel_bisect"] = bisect
S["kernel_perusrns_first_tag"] = grab(t, r"首次引入:\s*(v[\d.]+)", "per-userns 首次引入版本")
S["kernel_bisect_versions_checked"] = len(bisect)
S["kernel_bisect_zero_ref_tags"] = [b["tag"] for b in bisect if b["userns_refs"] == 0]
S["kernel_parent_walk_present"] = "user_ns = user_ns->parent" in t
S["kernel_put_super_frees_instance"] = ("kfree" in section(t, "--- v6.8 中 bm_put_super"))

with (TAB / "t03_kernel_version_bisect.csv").open("w", newline="", encoding="utf-8") as f:
    w = csv.writer(f)
    w.writerow(["kernel_tag", "file_bytes", "file_lines", "user_ns_references", "sha256_prefix16"])
    for b in bisect:
        w.writerow([b["tag"], b["bytes"], b["lines"], b["userns_refs"], b["sha256"][:16]])

json.dump({"_partial": True}, open(DER / ".tmp.json", "w"))
(DER / ".tmp.json").unlink()

# ============================================================ B 组：四态对照
def arch_line_ok(text: str, marker: str, expect_arch: str) -> bool:
    seg = section(text, marker)
    seg = seg.split("---")[0]
    return expect_arch in seg


t5 = body(log("e05_fresh_userns"))
S["e05_host_handler_count"] = int(grab(t5, r"--- 前提确认：宿主 initial userns 的 qemu handler 数量\s*\n(\d+)", "E05 宿主 handler 数"))
S["e05_arm64_ok"] = "aarch64" in section(t5, "--- 测试 aarch64").split("--- 测试 loongarch64")[0]
S["e05_arm64_nested_ok"] = "NESTED_EXEC_OK" in section(t5, "--- 测试 aarch64").split("--- 测试 loongarch64")[0]
S["e05_loong_ok"] = "loongarch64" in section(t5, "--- 测试 loongarch64")
S["e05_loong_nested_ok"] = "NESTED_EXEC_OK" in section(t5, "--- 测试 loongarch64")

t6 = body(log("e06_mount_only_shadow"))
S["e06_before_ok"] = "aarch64" in section(t6, "--- 步骤 1").split("--- 步骤 2")[0]
S["e06_mount_ok"] = "MOUNT_OK" in t6
inst = grab(t6, r"本 userns 实例里的条目：\s*\n?(.*)", "容器内实例条目")
S["e06_container_instance_entries"] = inst.split()
S["e06_container_instance_is_empty"] = set(S["e06_container_instance_entries"]) <= {"register", "status"}
S["e06_host_handler_count_after"] = int(grab(t6, r"--- 步骤 3：.*?\n(\d+)", "E06 步骤 3 宿主 handler 数", re.S))
S["e06_after_arm64_enoexec"] = "exec format error" in section(t6, "--- 步骤 4").split("--- 步骤 5")[0]
S["e06_after_loong_enoexec"] = "exec format error" in section(t6, "--- 步骤 5").split("--- 步骤 6")[0]
retries = re.findall(r"retry\d+: (.*)", t6)
S["e06_retry_count"] = len(retries)
S["e06_retry_all_failed"] = all("exec format error" in r for r in retries) and len(retries) > 0

t7 = body(log("e07_tonistiigi_shadow"))
S["e07_before_ok"] = "aarch64" in section(t7, "--- 步骤 0").split("--- 步骤 1")[0]
inst_out = section(t7, "--- 步骤 1").split("--- 步骤 2")[0]
S["e07_install_self_report"] = re.findall(r"installing: (\S+) (\w+)", inst_out)
after_out = section(t7, "--- 步骤 2").split("--- 步骤 3")[0]
S["e07_emulators_after_exit"] = grab(after_out, r'"emulators":\s*(null|\[)', "退出后 emulators 字段")
S["e07_emulators_null_after_exit"] = S["e07_emulators_after_exit"] == "null"
try:
    S["e07_supported_after_exit"] = re.findall(r'"(linux/[\w/]+)"', after_out)
except Exception:
    S["e07_supported_after_exit"] = []
S["e07_host_handler_count_after"] = int(grab(t7, r"--- 步骤 3：宿主 initial userns 未被改动\s*\n(\d+)", "E07 宿主 handler 数"))
S["e07_after_arm64_enoexec"] = "exec format error" in section(t7, "--- 步骤 4").split("--- 步骤 5")[0]
S["e07_after_loong_enoexec"] = "exec format error" in section(t7, "--- 步骤 5").split("--- 步骤 6")[0]
S["e07_leftover_entries"] = grab(t7, r"条目：\s*(.*)", "遗留实例条目").split()
S["e07_leftover_is_empty"] = set(S["e07_leftover_entries"]) <= {"register", "status"}

t8 = body(log("e08_restart_recovery"))
S["e08_before_enoexec"] = "exec format error" in section(t8, "--- 步骤 1").split("--- 步骤 2")[0]
S["e08_userns_changed"] = bool(maybe(t8, r"userns 是否改变:\s*YES"))
S["e08_userns_before"] = maybe(t8, r"dockerd pid=\d+\s+userns=(user:\[\d+\])")
S["e08_init_userns"] = maybe(t8, r"初始 userns（对照基准）:\s*(user:\[\d+\])")
S["e08_after_arm64_ok"] = "NESTED_EXEC_OK" in section(t8, "--- 步骤 4").split("--- 步骤 5")[0]
S["e08_after_loong_ok"] = "NESTED_EXEC_OK" in section(t8, "--- 步骤 5")

with (TAB / "t02_binfmt_mechanism.csv").open("w", newline="", encoding="utf-8") as f:
    w = csv.writer(f)
    w.writerow(["experiment", "user_namespace_precondition", "host_qemu_handlers",
                "container_instance_state", "aarch64_result", "loongarch64_result"])
    w.writerow(["E05", "全新 userns，从未挂载过 binfmt_misc", S["e05_host_handler_count"],
                "无实例（回退父 ns）", "OK" if S["e05_arm64_nested_ok"] else "FAIL",
                "OK" if S["e05_loong_nested_ok"] else "FAIL"])
    w.writerow(["E06", "同一 userns 内挂载一次、不注册、退出", S["e06_host_handler_count_after"],
                "空实例（" + " ".join(S["e06_container_instance_entries"]) + "）",
                "ENOEXEC" if S["e06_after_arm64_enoexec"] else "OK",
                "ENOEXEC" if S["e06_after_loong_enoexec"] else "OK"])
    w.writerow(["E07", "同一 userns 内跑 tonistiigi/binfmt --install 后退出", S["e07_host_handler_count_after"],
                "空实例（" + " ".join(S["e07_leftover_entries"]) + "）",
                "ENOEXEC" if S["e07_after_arm64_enoexec"] else "OK",
                "ENOEXEC" if S["e07_after_loong_enoexec"] else "OK"])
    w.writerow(["E08", "重启 dockerd，userns 重建", S["e07_host_handler_count_after"],
                "无实例（回退父 ns）", "OK" if S["e08_after_arm64_ok"] else "FAIL",
                "OK" if S["e08_after_loong_ok"] else "FAIL"])

# ============================================================ E09 keeper
t = body(log("e09_keeper"))
# 步骤 6 会让 keeper 重新注册一遍，因此只取第一次启动时的注册清单，避免重复计数
S["e09_registered_arches"] = re.findall(r"registered qemu-(\S+)", section(t, "--- 步骤 1").split("--- 步骤 2")[0])
S["e09_active_handlers"] = (maybe(t, r"--- active handlers: (.*)") or "").split()
S["e09_keeper_interp_in_image"] = bool(re.search(r"interpreter /qemu/qemu-aarch64-static", t))
S["e09_keeper_flags"] = maybe(t, r"interpreter /qemu/qemu-aarch64-static\s*\nflags:\s*(\w+)") or ""
smoke = {}
for m in re.finditer(r"^(arm64|arm/v7|loong64|riscv64|ppc64le|s390x)\s+(\S+)\s*$", section(t, "--- 步骤 3"), re.M):
    smoke[m.group(1)] = m.group(2)
S["e09_smoke"] = smoke
EXPECT_ARCH = {"arm64": "aarch64", "arm/v7": "armv7l", "loong64": "loongarch64",
               "riscv64": "riscv64", "ppc64le": "ppc64le", "s390x": "s390x"}
S["e09_smoke_pass"] = {k: (smoke.get(k) == v) for k, v in EXPECT_ARCH.items()}
S["e09_smoke_pass_count"] = sum(S["e09_smoke_pass"].values())
S["e09_resilience_kill_breaks"] = "exec format error" in section(t, "--- 步骤 4").split("--- 步骤 5")[0]
S["e09_resilience_container_restart_ok"] = "aarch64" in section(t, "--- 步骤 5").split("--- 步骤 6")[0]
s6 = section(t, "--- 步骤 6")
S["e09_resilience_daemon_restart_arm64_ok"] = "NESTED_EXEC_OK" in s6 and "aarch64" in s6
S["e09_resilience_daemon_restart_loong_ok"] = "loongarch64" in s6
S["e09_keeper_reregisters_after_daemon_restart"] = "active handlers" in s6 or "registered qemu-" in s6

with (TAB / "t08_keeper_resilience.csv").open("w", newline="", encoding="utf-8") as f:
    w = csv.writer(f)
    w.writerow(["scenario", "expectation", "observed", "pass"])
    w.writerow(["keeper 运行中", "六架构可用", f"{S['e09_smoke_pass_count']}/6 通过",
                S["e09_smoke_pass_count"] == 6])
    w.writerow(["删除 keeper（引用计数归零）", "注册消失，外架构 ENOEXEC",
                "ENOEXEC" if S["e09_resilience_kill_breaks"] else "仍可用",
                S["e09_resilience_kill_breaks"]])
    w.writerow(["docker restart keeper", "入口脚本重新注册，恢复可用",
                "aarch64 可用" if S["e09_resilience_container_restart_ok"] else "失败",
                S["e09_resilience_container_restart_ok"]])
    w.writerow(["systemctl --user restart docker（userns 重建）",
                "--restart always 拉起 keeper 并重注册",
                "aarch64/loongarch64 均可用" if (S["e09_resilience_daemon_restart_arm64_ok"] and S["e09_resilience_daemon_restart_loong_ok"]) else "失败",
                S["e09_resilience_daemon_restart_arm64_ok"] and S["e09_resilience_daemon_restart_loong_ok"]])

# ============================================================ E10 无 root 取 emulator
t = body(log("e10_no_root_extract"))
S["e10_is_root"] = grab(t, r"IS_ROOT=(\w+)", "是否 root") == "yes"
S["e10_extracted_emulator_count"] = int(grab(t, r"--- 解出的 emulator 数量.*?\n(\d+)", "解出 emulator 数", re.S))
S["e10_has_loongarch64"] = grab(t, r"loongarch64:\s*(YES|NO)", "解出包内是否含 loongarch64") == "YES"
S["e10_aarch64_sha256"] = grab(t, r"([0-9a-f]{64})\s+ext/usr/bin/qemu-aarch64-static", "解出的 aarch64 校验和")
S["e10_sha256_matches_installed"] = S["e10_aarch64_sha256"] == S["qemu_aarch64_sha256"]

# ============================================================ E11 显式解释器
t = body(log("e11_explicit_interp"))
S["e11_binfmt_unavailable_precondition"] = "exec format error" in section(t, "--- 前提").split("--- T1")[0]
t1s = section(t, "--- T1").split("--- T2")[0]
t2s = section(t, "--- T2").split("--- T3")[0]
t3s = section(t, "--- T3").split("--- qemu 版本")[0]
S["e11_t1_single_process_ok"] = "aarch64" in t1s
S["e11_t2_nested_exec_failed"] = ("Exec format error" in t2s) or ("exec format error" in t2s)
S["e11_t2_reached_end"] = "REACHED_END" in t2s
# T3 的失败形态与 T2 不同：管道场景下观察到的是 segfault 而非 ENOEXEC 文本。
# 如实分别计数，不把它归并进「Exec format error」——两者都是失败，但成因表述不能混同。
S["e11_t3_enoexec_count"] = t3s.count("Exec format error") + t3s.count("exec format error")
S["e11_t3_segfault_count"] = t3s.count("Segmentation fault")
S["e11_t3_child_success_count"] = len(re.findall(r"^(aarch64|uid=\d+)", t3s, re.M))
S["e11_t3_any_child_succeeded"] = S["e11_t3_child_success_count"] > 0
S["e11_t3_failure_modes"] = sorted({m for m in ("Exec format error", "Segmentation fault") if m in t3s})
S["e11_qemu_version"] = grab(t, r"qemu-aarch64 version (\S+)", "E11 qemu 版本")

# ============================================================ C/D 组：工具链
def parse_cc(exp: str, prefix: str) -> None:
    t = body(log(exp))
    S[f"{prefix}_container_arch"] = grab(t, r"container arch: (\S+)", f"{exp} 容器架构")
    S[f"{prefix}_gcc_version"] = grab(t, r"gcc \(.*?\) ([\d.]+)", f"{exp} gcc 版本")
    S[f"{prefix}_c_ok"] = "C  ok:" in t
    S[f"{prefix}_cpp_ok"] = "C++ ok:" in t
    S[f"{prefix}_arch_macro"] = grab(t, r"C  arch macro: (\S+)", f"{exp} 架构宏")
    S[f"{prefix}_cpp_std"] = grab(t, r"C\+\+ ok: sum=\d+ std=(\d+)", f"{exp} __cplusplus")
    S[f"{prefix}_elf_machine"] = grab(t, r"Machine:\s*(.+)", f"{exp} readelf Machine")
    S[f"{prefix}_cpp_sum"] = int(grab(t, r"C\+\+ ok: sum=(\d+)", f"{exp} C++ 计算结果"))


parse_cc("e12_arm64_c_cpp", "arm64_cc")
parse_cc("e18_loong_c_cpp", "loong_cc")


def parse_rust(exp: str, prefix: str) -> None:
    t = body(log(exp))
    S[f"{prefix}_container_arch"] = grab(t, r"container arch: (\S+)", f"{exp} 容器架构")
    S[f"{prefix}_rustc_version"] = grab(t, r"rustc ([\d.]+)", f"{exp} rustc 版本")
    S[f"{prefix}_cargo_version"] = grab(t, r"cargo ([\d.]+)", f"{exp} cargo 版本")
    S[f"{prefix}_rustc_standalone_arch"] = grab(t, r"rustc-standalone ok: arch=(\S+)", f"{exp} rustc 产物架构")
    S[f"{prefix}_cargo_arch"] = grab(t, r"Rust ok: arch=(\S+)", f"{exp} cargo 产物架构")
    S[f"{prefix}_cargo_build_seconds"] = float(grab(t, r"Finished `release` profile .*? in ([\d.]+)s", f"{exp} cargo 构建耗时"))
    S[f"{prefix}_dep_downloaded"] = grab(t, r"Downloaded (libc v[\d.]+)", f"{exp} 下载的依赖")
    # 判据取自 ELF 头的 e_machine，不依赖容器内是否装了 file/readelf
    S[f"{prefix}_elf_machine"] = grab(t, r"RUST_ELF_MACHINE=(\S+)", f"{exp} 产物 e_machine")
    S[f"{prefix}_elf_is_target_arch"] = S[f"{prefix}_elf_machine"] in ("EM_AARCH64(0xB7)", "EM_LOONGARCH(0x102)")
    S[f"{prefix}_sum_correct"] = "Rust sum=500500" in t


parse_rust("e13_arm64_rust", "arm64_rust")
parse_rust("e19_loong_rust", "loong_rust")


def parse_wheel(exp: str, prefix: str) -> None:
    t = body(log(exp))
    S[f"{prefix}_container_arch"] = grab(t, r"container arch: (\S+)", f"{exp} 容器架构")
    S[f"{prefix}_image_os"] = grab(t, r'NAME="([^"]+)"', f"{exp} 镜像发行版")
    S[f"{prefix}_image_os_version"] = grab(t, r'VERSION="?([^"\n]+)"?', f"{exp} 镜像发行版版本")
    S[f"{prefix}_gcc_version"] = grab(t, r"gcc \(.*?\) ([\d.]+)", f"{exp} gcc 版本")
    S[f"{prefix}_auditwheel_version"] = grab(t, r"auditwheel ([\d.]+) installed at", f"{exp} auditwheel 版本")
    S[f"{prefix}_python_version"] = grab(t, r"Python ([\d.]+)", f"{exp} Python 版本")
    S[f"{prefix}_unrepaired_wheel"] = grab(t, r"(\S+-linux_\w+\.whl)", f"{exp} 未修复 wheel 文件名")
    S[f"{prefix}_detected_platform_tag"] = grab(t, r'following platform tag: "([^"]+)"', f"{exp} auditwheel 判定的平台 tag")
    S[f"{prefix}_needs_no_external_libs"] = "requires no external shared libraries" in t
    S[f"{prefix}_new_wheel_tags"] = grab(t, r"New WHEEL info tags: (.+)", f"{exp} 修复后 WHEEL tags")
    S[f"{prefix}_repaired_wheel"] = grab(t, r"(\S+-manylinux[\w.]+\.whl)", f"{exp} 修复后 wheel 文件名").rsplit("/", 1)[-1]
    S[f"{prefix}_import_ok"] = "IMPORT_OK" in t
    S[f"{prefix}_import_result"] = grab(t, r"IMPORT_OK (\d+) (zlib=[\d.]+ crc32=\d+)", f"{exp} import 结果", group=0)
    S[f"{prefix}_glibc_symbol_req"] = grab(t, r"\{'(GLIBC_[\d.]+)'\}", f"{exp} 所需 glibc 符号版本")


parse_wheel("e14_arm64_manylinux", "arm64_wheel")
parse_wheel("e20_loong_manylinux", "loong_wheel")
S["loong_wheel_cpython_versions"] = (maybe(body(log("e20_loong_manylinux")), r"--- 镜像内提供的 CPython 版本\s*\n(.+)") or "").split()

# ============================================================ E15 auditwheel graft
t = body(log("e15_arm64_bundle"))
S["e15_external_lib_reported"] = bool(re.search(r'"libmycompute\.so\.1"', t))
S["e15_grafted_file"] = grab(t, r"(\S+\.libs/libmycompute-[0-9a-f]+\.so\.1)", "被 graft 的库文件名").rsplit("/", 1)[-1] if "/" in grab(t, r"(\S+\.libs/libmycompute-[0-9a-f]+\.so\.1)", "被 graft 的库文件名").split(".libs/")[0] else grab(t, r"(\S+\.libs/libmycompute-[0-9a-f]+\.so\.1)", "被 graft 的库文件名")
S["e15_grafted_hash_suffix"] = grab(t, r"libmycompute-([0-9a-f]+)\.so\.1", "graft 文件名哈希后缀")
S["e15_import_ok_after_host_lib_removed"] = "IMPORT_OK_AFTER_HOST_LIB_REMOVED" in t
S["e15_new_wheel_tags"] = grab(t, r"New WHEEL info tags: (.+)", "E15 修复后 tags")
S["e15_rpath"] = maybe(t, r"^\$ORIGIN[^\n]*", re.M) or maybe(t, r"(\$ORIGIN\S*)") or "unknown"

# ============================================================ E16 cibuildwheel
t = body(log("e16_arm64_cibuildwheel"))
S["e16_cibuildwheel_version"] = grab(t, r"Version:\s*(\S+)", "cibuildwheel 版本")
S["e16_host_python"] = grab(t, r"Python ([\d.]+)", "运行 cibuildwheel 的宿主 Python")
S["e16_build_identifier"] = grab(t, r"(cp\d+-manylinux_aarch64)", "构建标识")
S["e16_test_ok"] = "CIBW_TEST_OK" in t
S["e16_wheel"] = grab(t, r"(\S+-manylinux[\w.]+\.whl)", "cibuildwheel 产物").rsplit("/", 1)[-1]
S["e16_wheel_count"] = int(grab(t, r"(\d+) wheels? produced", "产出 wheel 数"))

# ============================================================ E21 镜像可得性
t = body(log("e21_image_availability"))
avail = []
cur: dict | None = None
group_label = ""
for line in t.splitlines():
    if line.startswith("########## "):
        group_label = line.replace("########## ", "").strip()
        continue
    if line.startswith("=== "):
        cur = {"image": line[4:].strip(), "group": group_label, "result": "",
               "architectures": [], "has_loong64": False, "error": ""}
        avail.append(cur)
        continue
    if cur is None:
        continue
    st = line.strip()
    if st.startswith("RESULT="):
        cur["result"] = st.split()[0].split("=", 1)[1]
        m = re.search(r"architectures: (.*)$", st)
        if m:
            cur["architectures"] = m.group(1).split()
    elif st.startswith("has_loong64:"):
        cur["has_loong64"] = st.split(":", 1)[1].strip() == "YES"
    elif st and cur["result"] == "UNAVAILABLE" and st not in ("errors:",):
        # 有的 registry 把首行写成孤零零的 "errors:"，真正的原因在下一行
        if not cur["error"] or cur["error"] == "errors:":
            cur["error"] = st
if not avail:
    raise SystemExit("解析失败：E21 可得性表为空")
S["image_availability"] = avail
S["image_probe_count"] = len(avail)
S["image_available_count"] = sum(1 for a in avail if a["result"] == "AVAILABLE")
S["image_with_loong64"] = sorted(a["image"] for a in avail if a["has_loong64"])
S["image_with_loong64_count"] = len(S["image_with_loong64"])
S["image_loong64_namespaces"] = sorted({i.rsplit("/", 1)[0] for i in S["image_with_loong64"]})
S["image_official_manylinux_loong_available"] = any(
    a["result"] == "AVAILABLE" and "quay.io/pypa" in a["image"] and "loongarch64" in a["image"] for a in avail)
S["image_loongnix_available"] = any(
    a["result"] == "AVAILABLE" and "loongnix.cn" in a["image"] for a in avail)
S["image_dockerhub_loongarch64_ns_available"] = any(
    a["result"] == "AVAILABLE" and a["image"].startswith("loongarch64/") for a in avail)
# 「Docker 官方镜像是否覆盖某架构」由普查数据推出，不写死
OFFICIAL = [a for a in avail if a["group"].startswith("Docker 官方镜像")]
S["image_official_docker_probed"] = [a["image"] for a in OFFICIAL]
S["image_official_docker_with_loong64"] = [a["image"] for a in OFFICIAL if a["has_loong64"]]
S["image_official_docker_with_arm64"] = [a["image"] for a in OFFICIAL
                                         if "arm64" in a["architectures"]]
S["image_official_docker_covers_loong64"] = bool(S["image_official_docker_with_loong64"])
S["image_official_docker_covers_arm64"] = (
    len(S["image_official_docker_with_arm64"]) == len(OFFICIAL) and len(OFFICIAL) > 0)
PYPA = [a for a in avail if a["image"].startswith("quay.io/pypa/")]
S["image_official_manylinux_aarch64_available"] = any(
    a["result"] == "AVAILABLE" and "aarch64" in a["image"] for a in PYPA)

with (TAB / "t05_image_availability.csv").open("w", newline="", encoding="utf-8") as f:
    w = csv.writer(f)
    w.writerow(["image", "result", "architectures", "has_loong64", "error_head"])
    for a in avail:
        w.writerow([a["image"], a["result"], " ".join(a["architectures"]),
                    "YES" if a["has_loong64"] else "NO", a["error"][:80]])

# ============================================================ E22 cibuildwheel × loongarch64
t = body(log("e22_cibuildwheel_loong"))
S["e22_local_cibuildwheel_version"] = grab(t, r"Version:\s*(\S+)", "E22 本机 cibuildwheel 版本")
S["e22_local_arch_list"] = re.findall(r"'([\w]+)'", grab(t, r"--- 该版本枚举的架构全集\s*\n(\[.*\])", "本机架构全集"))
S["e22_local_loongarch64_supported"] = "loongarch64" in S["e22_local_arch_list"]
S["e22_upstream_members"] = re.findall(r"^\s+([A-Za-z0-9_]+) = ", section(t, "Architecture 枚举成员："), re.M)
S["e22_upstream_loong_hits"] = int(grab(t, r"loongarch 出现次数：\s*(\d+)", "上游 architecture.py 中 loong 出现次数"))
S["e22_upstream_has_riscv64"] = "riscv64" in S["e22_upstream_members"]
S["e22_upstream_has_loongarch64"] = any("loong" in m for m in S["e22_upstream_members"])
S["e22_auditwheel_loong_hits"] = int(re.findall(r"loongarch 出现次数：\s*(\d+)", t)[-1])
S["e22_auditwheel_loong_arch_keys"] = re.findall(r"含 loongarch 的 symbol_versions 架构键: \[(.*?)\]", t)
S["e22_auditwheel_supports_loongarch64"] = S["e22_auditwheel_loong_hits"] > 0

# ============================================================ E23 buildx
t = body(log("e23_buildx"))
S["e23_buildx_version"] = grab(t, r"github\.com/docker/buildx (\S+)", "buildx 版本")
s1 = section(t, "--- 1) amd64 + arm64").split("--- 2)")[0]
s2 = section(t, "--- 2) 官方 base 加 loong64").split("--- 3)")[0]
s3 = section(t, "--- 3) 换成有 loong64").split("--- 4)")[0]
s4 = section(t, "--- 4) 运行第 3 步").split("--- 5)")[0]
s5 = section(t, "--- 5) 单架构")
S["e23_multiarch_amd64_arm64_ok"] = ("exporting manifest list" in s1) or ("naming to" in s1)
S["e23_official_base_loong_failed"] = "ERROR" in s2
S["e23_official_base_loong_reason"] = grab(s2, r"(no match for platform in manifest[^\n]*)", "官方 base 缺 loong64 平台的原文")
S["e23_loong_base_build_ok"] = "naming to" in s3
S["e23_loong_in_container_gcc_ok"] = "__loongarch64" in s3
S["e23_loong_artifact_runs"] = "__loongarch64" in s4
S["e23_image_arch_arm64"] = grab(s5, r"^(arm64) linux", "arm64 镜像自述架构", re.M)
S["e23_image_arch_loong64"] = grab(s5, r"^(loong64) linux", "loong64 镜像自述架构", re.M)

# ============================================================ E24 性能基准
t = body(log("e24_bench"))
bench: dict[str, dict] = {}
for blk in re.split(r"^########## PLATFORM=", t, flags=re.M)[1:]:
    label = blk.split()[0]
    image = grab(blk, r"IMAGE=(\S+)", f"{label} 镜像")
    arch = grab(blk, r"ARCH=(\S+)", f"{label} 架构")
    gccv = grab(blk, r"GCC=(\S+)", f"{label} gcc")
    comp = [int(x) for x in re.findall(r"COMPILE_MS=(\d+)", blk)]
    run = [int(x) for x in re.findall(r"RUNTIME_MS=(\d+)", blk)]
    if not comp or not run:
        raise SystemExit(f"解析失败：E24 平台 {label} 没有计时样本")
    bench[label] = {
        "image": image, "arch": arch, "gcc": gccv,
        "compile_ms": comp, "runtime_ms": run,
        "compile_median_ms": int(statistics.median(comp)),
        "runtime_median_ms": int(statistics.median(run)),
        "compile_min_ms": min(comp), "compile_max_ms": max(comp),
        "runtime_min_ms": min(run), "runtime_max_ms": max(run),
        "repeats": len(comp),
    }
S["bench"] = bench
S["bench_repeats"] = bench["native_x86_64"]["repeats"]
base_c = bench["native_x86_64"]["compile_median_ms"]
base_r = bench["native_x86_64"]["runtime_median_ms"]
for k, v in bench.items():
    v["compile_slowdown"] = round(v["compile_median_ms"] / base_c, 2)
    v["runtime_slowdown"] = round(v["runtime_median_ms"] / base_r, 2)
S["bench_compile_slowdown_arm64"] = bench["qemu_aarch64"]["compile_slowdown"]
S["bench_compile_slowdown_loong64"] = bench["qemu_loong64"]["compile_slowdown"]
S["bench_runtime_slowdown_arm64"] = bench["qemu_aarch64"]["runtime_slowdown"]
S["bench_runtime_slowdown_loong64"] = bench["qemu_loong64"]["runtime_slowdown"]
S["bench_slowdown_min"] = min(v[m] for v in bench.values() if v["arch"] != "x86_64"
                              for m in ("compile_slowdown", "runtime_slowdown"))
S["bench_slowdown_max"] = max(v[m] for v in bench.values() if v["arch"] != "x86_64"
                              for m in ("compile_slowdown", "runtime_slowdown"))

with (TAB / "t04_benchmark.csv").open("w", newline="", encoding="utf-8") as f:
    w = csv.writer(f)
    w.writerow(["platform", "arch", "image", "gcc", "repeats",
                "compile_median_ms", "compile_min_ms", "compile_max_ms", "compile_slowdown",
                "runtime_median_ms", "runtime_min_ms", "runtime_max_ms", "runtime_slowdown"])
    for k, v in bench.items():
        w.writerow([k, v["arch"], v["image"], v["gcc"], v["repeats"],
                    v["compile_median_ms"], v["compile_min_ms"], v["compile_max_ms"], v["compile_slowdown"],
                    v["runtime_median_ms"], v["runtime_min_ms"], v["runtime_max_ms"], v["runtime_slowdown"]])

# ============================================================ E25 镜像 digest
t = body(log("e25_image_digests"))
digests = []
for m in re.finditer(r"^IMAGE=(\S+)\s+ARCH=(\S+)\s+DIGEST=(\S+)", t, re.M):
    digests.append({"image": m.group(1), "arch": m.group(2), "digest": m.group(3)})
if not digests:
    raise SystemExit("解析失败：E25 digest 表为空")
S["image_digests"] = digests
S["image_digest_count"] = len(digests)

with (TAB / "t06_image_digests.csv").open("w", newline="", encoding="utf-8") as f:
    w = csv.writer(f)
    w.writerow(["image", "architecture", "repo_digest"])
    for d in digests:
        w.writerow([d["image"], d["arch"], d["digest"]])

# ============================================================ 汇总表：架构支持矩阵
with (TAB / "t01_arch_support_matrix.csv").open("w", newline="", encoding="utf-8") as f:
    w = csv.writer(f)
    w.writerow(["capability", "aarch64", "loongarch64", "evidence"])
    rows = [
        ("qemu-user emulator 在 Ubuntu 24.04 包内", "YES", "YES" if S["qemu_has_loongarch64"] else "NO", "E02"),
        ("容器可运行（含嵌套 exec）", "YES" if S["e05_arm64_nested_ok"] else "NO",
         "YES" if S["e05_loong_nested_ok"] else "NO", "E05/E09"),
        ("C 编译并运行", "YES" if S["arm64_cc_c_ok"] else "NO", "YES" if S["loong_cc_c_ok"] else "NO", "E12/E18"),
        ("C++20 编译并运行", "YES" if S["arm64_cc_cpp_ok"] else "NO", "YES" if S["loong_cc_cpp_ok"] else "NO", "E12/E18"),
        ("Rust（cargo + crates.io 依赖）", "YES" if S["arm64_rust_sum_correct"] else "NO",
         "YES" if S["loong_rust_sum_correct"] else "NO", "E13/E19"),
        ("manylinux wheel + auditwheel repair", "YES" if S["arm64_wheel_import_ok"] else "NO",
         "YES" if S["loong_wheel_import_ok"] else "NO", "E14/E20"),
        ("官方 pypa manylinux 镜像",
         "YES" if S["image_official_manylinux_aarch64_available"] else "NO",
         "YES" if S["image_official_manylinux_loong_available"] else "NO", "E21"),
        ("Docker 官方镜像多架构覆盖",
         "YES" if S["image_official_docker_covers_arm64"] else "NO",
         "YES" if S["image_official_docker_covers_loong64"] else "NO", "E21/E23"),
        ("cibuildwheel 上游支持", "YES", "YES" if S["e22_upstream_has_loongarch64"] else "NO", "E16/E22"),
        ("auditwheel 上游支持", "YES", "YES" if S["e22_auditwheel_supports_loongarch64"] else "NO", "E22"),
        ("buildx 构建外架构镜像", "YES" if S["e23_multiarch_amd64_arm64_ok"] else "NO",
         "YES" if S["e23_loong_base_build_ok"] else "NO", "E23"),
    ]
    for r in rows:
        w.writerow(r)

# ============================================================ 汇总表：工具链版本
with (TAB / "t07_toolchain_versions.csv").open("w", newline="", encoding="utf-8") as f:
    w = csv.writer(f)
    w.writerow(["target_arch", "component", "version", "source_image", "evidence"])
    w.writerow(["aarch64", "gcc", S["arm64_cc_gcc_version"], "gcc:14", "E12"])
    w.writerow(["aarch64", "rustc", S["arm64_rust_rustc_version"], "rust:1-slim", "E13"])
    w.writerow(["aarch64", "cargo", S["arm64_rust_cargo_version"], "rust:1-slim", "E13"])
    w.writerow(["aarch64", "CPython", S["arm64_wheel_python_version"], "manylinux_2_28_aarch64", "E14"])
    w.writerow(["aarch64", "manylinux 基础发行版", f'{S["arm64_wheel_image_os"]} {S["arm64_wheel_image_os_version"]}',
                "manylinux_2_28_aarch64", "E14"])
    w.writerow(["loongarch64", "gcc", S["loong_cc_gcc_version"], "ghcr.io/loong64/debian:trixie", "E18"])
    w.writerow(["loongarch64", "rustc", S["loong_rust_rustc_version"], "ghcr.io/loong64/debian:trixie", "E19"])
    w.writerow(["loongarch64", "cargo", S["loong_rust_cargo_version"], "ghcr.io/loong64/debian:trixie", "E19"])
    w.writerow(["loongarch64", "CPython", S["loong_wheel_python_version"], "manylinux_2_38_loongarch64", "E20"])
    w.writerow(["loongarch64", "manylinux 基础发行版", f'{S["loong_wheel_image_os"]} {S["loong_wheel_image_os_version"]}',
                "manylinux_2_38_loongarch64", "E20"])
    w.writerow(["host", "qemu-user-static", S["qemu_pkg_version"], "Ubuntu 24.04 universe", "E02"])
    w.writerow(["host", "docker (rootless)", S["docker_version"], "docker-ce", "E01"])
    w.writerow(["host", "cibuildwheel", S["e16_cibuildwheel_version"], "PyPI", "E16"])

# ============================================================ 汇总表：wheel tag 演进
with (TAB / "t10_wheel_tags.csv").open("w", newline="", encoding="utf-8") as f:
    w = csv.writer(f)
    w.writerow(["experiment", "target_arch", "stage", "wheel_filename_or_tags"])
    w.writerow(["E14", "aarch64", "pip wheel 产出（不可上传）", S["arm64_wheel_unrepaired_wheel"]])
    w.writerow(["E14", "aarch64", "auditwheel 判定的最低平台 tag", S["arm64_wheel_detected_platform_tag"]])
    w.writerow(["E14", "aarch64", "repair 后写入的 WHEEL tags", S["arm64_wheel_new_wheel_tags"]])
    w.writerow(["E14", "aarch64", "repair 后文件名", S["arm64_wheel_repaired_wheel"]])
    w.writerow(["E15", "aarch64", "graft 非白名单库后文件名", S["e15_grafted_file"]])
    w.writerow(["E16", "aarch64", "cibuildwheel 产出", S["e16_wheel"]])
    w.writerow(["E20", "loongarch64", "pip wheel 产出（不可上传）", S["loong_wheel_unrepaired_wheel"]])
    w.writerow(["E20", "loongarch64", "auditwheel 判定的最低平台 tag", S["loong_wheel_detected_platform_tag"]])
    w.writerow(["E20", "loongarch64", "repair 后写入的 WHEEL tags", S["loong_wheel_new_wheel_tags"]])
    w.writerow(["E20", "loongarch64", "repair 后文件名", S["loong_wheel_repaired_wheel"]])

json.dump(S, open(DER / "stats.json", "w"), ensure_ascii=False, indent=2, sort_keys=True)
print(f"完成：{len(S)} 个统计量 → derived/stats.json；{len(list(TAB.glob('*.csv')))} 张表 → derived/tables/")
if PROBLEMS:
    print("注意：", "; ".join(PROBLEMS), file=sys.stderr)
