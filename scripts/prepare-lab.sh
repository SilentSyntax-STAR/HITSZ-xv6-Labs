#!/bin/sh
# Linux / WSL. Prepare one independent lab from the 2026 course baseline.
set -eu

case "${1:-}" in
    1) branch=util;    revision=5aeed89880c77f3c3f39d3fcc312c2634ec631ce ;;
    2) branch=syscall; revision=0207e3042180dee56dd441fa25ba2ac2565b3d40 ;;
    *) printf '用法: sh scripts/prepare-lab.sh 1|2\n' >&2; exit 2 ;;
esac

root=$(CDPATH= cd -- "$(dirname -- "$0")/.." && pwd)
dest="$root/.work/lab$1"
if [ -e "$dest" ] || [ -L "$dest" ]; then
    printf '目录已存在，请直接进入现有工程: %s\n' "$dest" >&2
    exit 1
fi

mkdir -p "$root/.work"
stage=$(mktemp -d "$root/.work/.lab$1.XXXXXX")
trap 'rm -rf -- "$stage"' EXIT
trap 'exit 1' HUP INT TERM

git -C "$stage" init -q
git -C "$stage" remote add origin https://gitee.com/ftutorials/xv6-oslabs-hitsz.git
git -C "$stage" fetch --depth=1 origin "$revision"
git -C "$stage" checkout -q --detach "$revision"
git -C "$stage" apply --index "$root/patches/lab$1.patch"

# Publish the complete worktree only if no other process created it first.
mv -nT -- "$stage" "$dest"
if [ -d "$stage" ]; then
    printf '另一个进程已创建目录: %s\n' "$dest" >&2
    exit 1
fi
printf '实验 %s 已就绪，课程分支 %s，基线 %s\n工作目录: %s\n' "$1" "$branch" "$revision" "$dest"
