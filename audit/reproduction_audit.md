# 复现审计

本文件记录对「这个仓库能不能被别人复现」这一问题的实际检验，而不是对复现步骤的描述——描述在 `README.md`，这里是检验结果。

## 检验一：干净副本的离线链路

从仓库导出一份只含已跟踪文件的干净副本（`git ls-files` → tar），在其中从零执行离线三步：

| 步骤 | 结果 |
|---|---|
| `python3 scripts/analyze.py` | 通过，产出 223 个统计量与 10 张表 |
| 重算的 `derived/` 与提交内容比对 | **逐字一致**（`diff -rq` 无输出） |
| `python3 scripts/plot.py` | 通过，产出 8 张图 |
| `python3 scripts/verify.py` | **192/192 条断言通过** |
| 全部 shell 脚本 `bash -n` | 通过 |

这条链路不需要 Docker、不需要网络、不需要目标架构的任何镜像。它检验的是「落盘日志 → 派生数据 → 正文数字」这一段的自洽性，也是 CI 里跑的那一段。

## 检验二：实验的幂等重跑

`raw/meta/` 按实验分文件存放元数据，因此重跑单个实验不会破坏其他实验的记录。成文过程中实际做过多次单实验重跑（E02、E13、E16、E19、E21、E22），每次重跑后 `analyze.py` → `verify.py` 都能重新收敛，正文里受影响的数字随之更新。这不是设计意图的事后追认：首版把元数据写在一个追加式的 `manifest.jsonl` 里，重跑必须清空全表，那样的结构无法支持局部修正。

## 检验三：脚本能不能被照着操作

`README.md` 与 `report.md` §6 里的每条命令都来自实际执行过的实验脚本，而不是事后追写的示意。可以逐条对照：

| 文档里的命令 | 出处 |
|---|---|
| 状态判断的 `docker run --rm --platform linux/arm64 ...` | E05 / E06 / E08 逐字相同 |
| 路径 A 的 `sudo apt-get install -y qemu-user-static binfmt-support` | E02 记录了该包的版本与校验和 |
| 路径 B 的 `./fetch-qemu.sh` + `docker build` + `docker run -d --restart always` | E09 每次运行都会重新构建镜像并起容器 |
| 六架构的 smoke test | E09 步骤 3 |

## 已知的复现障碍

以下三点会让别的机器上的结果与本文不同，README 的前置条件一节已列出，这里给出判定方法：

1. **内核 < 6.7。** 判定：`uname -r`。此时容器内挂载 `binfmt_misc` 会被拒绝，§5 的遮蔽现象无从产生；宿主注册对所有容器直接可见。
2. **rootful Docker。** 判定：`docker info | grep -i rootless`。此时容器在初始 user namespace 里，同样不会出现 §5 的现象。
3. **网络前提。** 见 `report.md` §3.5。loongarch64 容器里的 apt 需要绕开代理，cargo 需要走国内镜像；这两条是本机网络环境的产物，在别的网络下应按实际情况调整，调整点集中在 `scripts/experiments/e17`–`e19` 的 `-e http_proxy=` 与 `fixtures/cargo-config-cn-mirror.toml`。

## 不可复现的部分

**探索阶段那次最初的失败无法复现**，因为触发遮蔽的事件没有记录（见 `audit/corrections.md` 末节与 `report.md` §10）。可以复现的是同一机制的人为触发：E06 与 E07 都能稳定地把一个可用的 user namespace 变成被遮蔽的状态。
