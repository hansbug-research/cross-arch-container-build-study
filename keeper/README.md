# xarch-binfmt keeper

在 **rootless Docker** 上把 `binfmt_misc` handler 注册进 dockerd 所在的 user namespace，并让注册**不随任何单个容器退出而消失**。

## 什么时候需要它

先读 [`../report.md` §6](../report.md#6-两条可用路径与选择依据)。一句话版本：

- **有宿主机 root**，且 dockerd 的 user namespace 没有被遮蔽过 → 直接 `sudo apt install qemu-user-static binfmt-support` 就够了，**不需要本目录的东西**（实验 E05 证明了这一点）。
- **没有宿主机 root**，或者遮蔽已经发生而又不便重启 dockerd → 用这个 keeper。

判断当前是否被遮蔽（不改变任何状态）：

```bash
docker run --rm --platform linux/arm64 arm64v8/alpine:3.20 uname -m
# 输出 aarch64 → 可用；输出 exec format error → 不可用
```

## 原理

`binfmt_misc` 的实例按 user namespace 归属：`load_binfmt_misc()` 从当前 namespace 沿父链向上找**第一个非 NULL 的实例**，找不到就用初始命名空间的静态实例。关键在于它找的是「非 NULL」而不是「非空」——一个已分配但一个 handler 都没有的实例会让父链永远不被访问，这就是遮蔽。实例在该 namespace 内**第一次挂载** `binfmt_misc` 时惰性分配，此后只随 namespace 一起消亡；而**条目**（handler）在超级块被拆除时释放，也就是最后一个挂载消失的时候。

于是方案就很直接：让一个容器一直挂着 `binfmt_misc` 不退出，注册就一直在。这就是 keeper。逐字源码依据见 [`../sources/quotes.md` §1](../sources/quotes.md)。

## 用法

```bash
./fetch-qemu.sh                      # 取 emulator 与注册模板（不需要 root）
docker build --platform linux/amd64 -t xarch-binfmt-keeper:1 .
docker run -d --name xarch-binfmt --restart always --privileged xarch-binfmt-keeper:1
docker logs xarch-binfmt             # 应看到 registered qemu-*
```

验证：

```bash
docker run --rm --platform linux/arm64   arm64v8/alpine:3.20            uname -m   # aarch64
docker run --rm --platform linux/loong64 ghcr.io/loong64/debian:trixie  uname -m   # loongarch64
```

`--restart always` 不是可选项：dockerd 重启会重建 RootlessKit 的 user namespace，连同实例与注册一起丢掉，靠它把 keeper 拉起来重新注册（实验 E09 步骤 6 实测）。

## 增加架构

```bash
ARCHES="aarch64 arm loongarch64 riscv64 ppc64le s390x mips64el" ./fetch-qemu.sh
docker build --platform linux/amd64 -t xarch-binfmt-keeper:1 .
docker restart xarch-binfmt
```

可选架构名取自 Ubuntu `qemu-user-static` 包里 `/usr/bin/qemu-<arch>-static` 与 `/usr/lib/binfmt.d/qemu-<arch>.conf` **同时存在**的那些。

## 已知边界

- 需要 `--privileged`。在 rootless Docker 下，这个 privileged 只在 RootlessKit 的 user namespace 内有效，拿不到宿主机的真实 root。
- 只对**本 dockerd 实例**有效。宿主机上的其他容器运行时（rootful Docker、podman）各有各的 user namespace，不受影响。
- 内核需 ≥ 6.7。更早的内核不允许在非初始 user namespace 里挂载 `binfmt_misc`，此方案不适用，也不需要——那些内核上宿主注册对所有容器直接可见。
- `qemu/` 下的 emulator 二进制不随仓库分发（GPL 二进制 + 体积），用 `fetch-qemu.sh` 现取；校验和记录在实验 E02 / E10 的日志里。
