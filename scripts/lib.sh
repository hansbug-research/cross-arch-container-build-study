#!/usr/bin/env bash
# 实验运行库：把每个实验的完整 stdout+stderr 逐字落盘，并把可审计元数据追加到 raw/manifest.jsonl。
#
# 设计意图。本仓库的结论全部来自实测，因此「实测」这件事本身必须留下不可否认的痕迹：
# 每个实验有稳定 ID、有完整原始输出、有开始/结束时间戳、有退出码、有日志的 SHA-256。
# 分析脚本只允许从 raw/ 读取，不允许从终端记忆里抄数字。

set -uo pipefail

REPO_ROOT="$(cd "$(dirname "${BASH_SOURCE[0]}")/.." && pwd)"
RAW="$REPO_ROOT/raw"
ENVDIR="$REPO_ROOT/env"
FIX="$REPO_ROOT/fixtures"
META="$RAW/meta"
mkdir -p "$RAW" "$ENVDIR" "$META"

# 镜像常量。全部锚定到 tag + digest（digest 记录在 raw/images.json），
# 因为 tag 会漂移，而本报告的数值绑定在具体 digest 上。
IMG_ALPINE_AMD64="alpine:3.20"
IMG_ALPINE_ARM64="arm64v8/alpine:3.20"
IMG_GCC_ARM64="gcc:14"
IMG_RUST_ARM64="rust:1-slim"
IMG_ML_X86="quay.io/pypa/manylinux_2_28_x86_64"
IMG_ML_ARM64="quay.io/pypa/manylinux_2_28_aarch64"
IMG_DEB_LOONG="ghcr.io/loong64/debian:trixie"
IMG_ML_LOONG="ghcr.io/loong64/manylinux_2_38_loongarch64"
IMG_BINFMT="tonistiigi/binfmt:latest"
KEEPER_IMAGE="xarch-binfmt-keeper:1"
KEEPER_NAME="xarch-binfmt"

# cibuildwheel 3.x 要求 Python >= 3.11。本机 `python3` 由 pyenv 指向 3.10.1，直接建 venv
# 只能装到 2.x 旧版，会让「上游是否支持 loongarch64」的判断建立在过旧的版本上
# （首轮实验即如此，见 audit/corrections.md C5）。因此显式挑选可用的最新解释器。
pick_python() {
    for c in /usr/bin/python3.13 /usr/bin/python3.12 "$HOME/.pyenv/versions/3.13.1/bin/python3" \
             "$HOME/.pyenv/versions/3.12.1/bin/python3" /usr/bin/python3; do
        [ -x "$c" ] || continue
        "$c" -c 'import sys; sys.exit(0 if sys.version_info >= (3,11) else 1)' 2>/dev/null && { echo "$c"; return 0; }
    done
    echo python3
}

# 建 cibuildwheel 用的 venv。必须硬失败：首轮实验里 venv 因缺 python3.12-venv 建不起来，
# 而实验的退出码被最后一条命令掩盖，结果是一个 rc=0 但内容全是「命令找不到」的日志
# （见 audit/corrections.md C8）。
ensure_cibuildwheel() {
    local venv="$1"
    if [ ! -x "$venv/bin/cibuildwheel" ]; then
        local py; py="$(pick_python)"
        "$py" -m venv "$venv" || {
            echo "建立 venv 失败：$py 可能缺少 venv 模块（Debian/Ubuntu 需要 pythonX.Y-venv 包）" >&2
            return 1
        }
        "$venv/bin/pip" -q install --upgrade pip >/dev/null || return 1
        "$venv/bin/pip" -q install cibuildwheel || return 1
    fi
    [ -x "$venv/bin/cibuildwheel" ] || { echo "cibuildwheel 安装后仍不可执行：$venv" >&2; return 1; }
}

ts() { date -u +%Y-%m-%dT%H:%M:%SZ; }

# 直接读 ELF 头的 e_machine（偏移 0x12，小端 2 字节），只依赖 coreutils 的 od。
# 起因：rust:1-slim 里既没有 file 也没有 readelf，首轮实验因此完全没有验证
# aarch64 侧 Rust 产物的架构，而报告表格却写了它（见 audit/corrections.md C10）。
# 0xB7 = AArch64（EM_AARCH64），0x102 = LoongArch（EM_LOONGARCH），0x3E = x86-64。
ELF_MACHINE_SNIPPET='
elf_machine() {
  m=$(od -An -tx1 -j18 -N2 "$1" | tr -d " \n")
  case "$m" in
    b700) echo "EM_AARCH64(0xB7)";;
    0201) echo "EM_LOONGARCH(0x102)";;
    3e00) echo "EM_X86_64(0x3E)";;
    f300) echo "EM_RISCV(0xF3)";;
    2800) echo "EM_ARM(0x28)";;
    *)    echo "UNKNOWN(le bytes=$m)";;
  esac
}'


# run_exp <id> <title> -- 从 stdin 读取要执行的 shell 片段
run_exp() {
    local id="$1" title="$2"
    local log="$RAW/${id}.log"
    local body; body="$(cat)"
    local start; start="$(ts)"
    local t0; t0=$(date +%s)
    {
        echo "########## experiment: $id"
        echo "########## title:      $title"
        echo "########## started_at: $start"
        echo "########## host:       $(uname -srm)"
        echo "########## body:"
        printf '%s\n' "$body" | sed 's/^/#   /'
        echo "########## output:"
    } > "$log"
    bash -c "$body" >> "$log" 2>&1
    local rc=$?
    local t1; t1=$(date +%s)
    local end; end="$(ts)"
    {
        echo "########## exit_code:  $rc"
        echo "########## ended_at:   $end"
        echo "########## duration_s: $((t1-t0))"
    } >> "$log"
    local sha; sha="$(sha256sum "$log" | cut -d' ' -f1)"
    python3 - "$id" "$title" "$start" "$end" "$rc" "$((t1-t0))" "raw/${id}.log" "$sha" "$body" > "$META/${id}.json" <<'PY'
import json, sys
k = ["id", "title", "started_at", "ended_at", "exit_code", "duration_s", "log", "log_sha256", "body"]
d = dict(zip(k, sys.argv[1:10]))
d["exit_code"] = int(d["exit_code"])
d["duration_s"] = int(d["duration_s"])
print(json.dumps(d, ensure_ascii=False, indent=2, sort_keys=True))
PY
    printf '[%s] %-44s rc=%s  %ss\n' "$id" "$title" "$rc" "$((t1-t0))" >&2
    return $rc
}

# 等待 rootless dockerd 就绪
docker_wait() {
    for _ in $(seq 1 60); do docker info >/dev/null 2>&1 && return 0; sleep 1; done
    echo "dockerd 未就绪" >&2; return 1
}

# 重启 rootless dockerd —— 这会重建 RootlessKit 的 user namespace，
# 是 B 组实验隔离 binfmt_misc 实例生命周期的唯一手段。
# systemd 对每个 unit 有启动频率限额（默认 StartLimitBurst=5 / StartLimitIntervalSec=10s）。
# B 组实验需要在短时间内多次重启 dockerd，会撞上该限额并把 unit 打成 failed
# （首次运行本套实验时真实发生过，见 audit/corrections.md C3）。因此每次重启前先清计数器。
docker_restart() {
    systemctl --user reset-failed docker 2>/dev/null || true
    systemctl --user restart docker || {
        echo "dockerd 重启失败，清理限额后重试" >&2
        sleep 12; systemctl --user reset-failed docker 2>/dev/null || true
        systemctl --user restart docker
    }
    sleep 4; docker_wait
}

keeper_stop() {
    docker update --restart=no "$KEEPER_NAME" >/dev/null 2>&1 || true
    docker rm -f "$KEEPER_NAME" >/dev/null 2>&1 || true
}
keeper_start() {
    docker rm -f "$KEEPER_NAME" >/dev/null 2>&1 || true
    docker run -d --name "$KEEPER_NAME" --restart always --privileged "$KEEPER_IMAGE" >/dev/null
    sleep 4
}
