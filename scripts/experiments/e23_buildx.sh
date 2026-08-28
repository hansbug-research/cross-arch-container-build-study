#!/usr/bin/env bash
# E23 buildx：不只是「跑」外架构容器，还要能「构建」外架构镜像（含 RUN 步骤里的真实编译）。
# 同时暴露一个容易误判的失败：loong64 失败往往不是模拟不行，而是 base image 没有该平台。
source "$(dirname "${BASH_SOURCE[0]}")/../lib.sh"
CTX="$(mktemp -d)"; cp "$FIX/hello.c" "$CTX/"
cp "$FIX/buildx/Dockerfile.official-base" "$CTX/"
cp "$FIX/buildx/Dockerfile.loong64-base" "$CTX/"

run_exp e23_buildx "buildx：多架构 manifest list 与 loong64 镜像构建" <<BODY
CTX="$CTX"
echo "--- buildx 版本与 builder"
docker buildx version
docker buildx ls | head -5
echo
echo "--- 1) amd64 + arm64 多架构构建（官方 base）"
# --no-cache：缓存命中会让 RUN 步骤不实际执行，日志里就看不到真实证据
docker buildx build --no-cache --platform linux/amd64,linux/arm64 -f "\$CTX/Dockerfile.official-base" \
  -t xarch-multi:e23 "\$CTX" 2>&1 | tail -5
echo
echo "--- 2) 官方 base 加 loong64：预期失败，且失败原因是 base image 缺该平台，而非模拟不可用"
docker buildx build --platform linux/amd64,linux/arm64,linux/loong64 -f "\$CTX/Dockerfile.official-base" \
  -t xarch-multi:e23b "\$CTX" 2>&1 | tail -4
echo
echo "--- 3) 换成有 loong64 的 base，并在 RUN 里真的用 gcc 编译"
docker buildx build --no-cache --platform linux/loong64 -f "\$CTX/Dockerfile.loong64-base" \
  -t xarch-loong-gcc:e23 --load "\$CTX" 2>&1 | grep -E 'ERROR|C  ok|arch macro|naming to|writing image' | tail -8
echo
echo "--- 4) 运行第 3 步的产物"
docker run --rm xarch-loong-gcc:e23 2>&1 | tail -3
echo
echo "--- 5) 单架构 --load 后确认镜像自述架构"
docker buildx build --no-cache --platform linux/arm64 -f "\$CTX/Dockerfile.official-base" -t xarch-arm:e23 --load "\$CTX" >/dev/null 2>&1
docker run --rm xarch-arm:e23 2>&1 | tail -1
docker image inspect xarch-arm:e23 --format '{{.Architecture}} {{.Os}}'
docker image inspect xarch-loong-gcc:e23 --format '{{.Architecture}} {{.Os}}'
BODY
rm -rf "$CTX"
