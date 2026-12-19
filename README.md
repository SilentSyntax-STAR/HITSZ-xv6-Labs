# xv6 操作系统实验

**HITSZ《操作系统》 · 2026 年秋季学期 · 大三上**

本仓库收录哈尔滨工业大学（深圳）计算机科学与技术专业《操作系统》课程的前两次实验。实验一在 RISC-V 版 xv6 里写三个 shell 命令。实验二沿着系统调用进入内核，观察子进程退出后如何被回收，以及一个进程如何主动让出 CPU。课程实验指导书在 https://os-labs.p.cs-lab.top/ 可能需要校园网或者ATrust才能打开。

| 实验 | 可以动手观察什么 | 完整源码 | 相对课程框架的改动 |
| --- | --- | --- | --- |
| **一 · 用户态工具** | `sleep` 等待时钟滴答，`pingpong` 用两根管道在父子进程间通信，`find` 递归遍历目录。 | [lab1 分支](https://github.com/SilentSyntax-STAR/HITSZ-xv6-Labs/tree/lab1) | [5 个文件](https://github.com/SilentSyntax-STAR/HITSZ-xv6-Labs/commit/b697aa0dbe37f71cc9f3d9356fa9427628b316bb) |
| **二 · 进程与系统调用** | 在 `exit` 中观察亲属进程，为 `wait` 增加非阻塞选项，通过 `yield` 主动交还 CPU。 | [lab2 分支](https://github.com/SilentSyntax-STAR/HITSZ-xv6-Labs/tree/lab2) | [4 个文件](https://github.com/SilentSyntax-STAR/HITSZ-xv6-Labs/commit/6b7a00043e58744fe4b4cd16153599ff2d4f0675) |

## 从两根管道看一次进程通信

在 xv6 的 shell 里运行 `pingpong`，子进程先收到父进程送来的 4 个字节，再通过另一根管道回信。两行输出里的发送方与接收方 PID 正好互换。读源码时可以看一个细节：`fork` 后两边都继承了管道描述符，它们各自关闭了哪两个端点？[pingpong.c](https://github.com/SilentSyntax-STAR/HITSZ-xv6-Labs/blob/lab1/user/pingpong.c)

![父进程写入 ping，子进程通过第二根管道回传 pong，父进程最后回收子进程。](docs/pingpong.svg)

到了实验二，同一个“回收子进程”的动作多了一个选择。如果子进程仍在运行，父进程可以调用 `wait(0, 1)` 立即得到 `-1`，做完自己的事后，再用 `wait(0, 0)` 阻塞等待。课程的 `waittest` 正是用一个尚未退出的子进程检验这个区别。[waittest.c](https://github.com/SilentSyntax-STAR/HITSZ-xv6-Labs/blob/lab2/user/waittest.c) · [两次实验的源码导读](docs/experiments.md)

## 在 QEMU 里运行

两个实验各自使用独立的课程基线。下面的命令会分别克隆到两个目录，源码和课程测试程序都已包含在对应分支中。

```sh
git clone --branch lab1 --single-branch https://github.com/SilentSyntax-STAR/HITSZ-xv6-Labs.git xv6-lab1
git clone --branch lab2 --single-branch https://github.com/SilentSyntax-STAR/HITSZ-xv6-Labs.git xv6-lab2
```

在 Linux 或 WSL 中运行，需要 GNU Make、宿主机 C 编译器、Perl、RISC-V GCC 与 binutils，以及 `qemu-system-riscv64`。课程测试脚本还需要能通过 `python` 命令启动 Python 3。

**实验一**　运行 `make -C xv6-lab1 qemu`。出现 xv6 的 `$` 提示符后，依次输入：

```sh
sleep 5
pingpong
find . pingpong
```

**实验二**　运行 `make -C xv6-lab2 CPUS=1 LAB_SYSCALL_TEST=on qemu`。单核配置便于跟踪调度顺序，测试开关会启用进程退出日志。进入 xv6 后，依次输入：

```sh
exittest
waittest
yieldtest
```

两次实验都可以用 **Ctrl+A，再按 X** 退出 QEMU，回到宿主机终端。

## 复验结果

以下结果来自 **Ubuntu 22.04.5（WSL 2）、RISC-V GCC 10.2.0、QEMU 6.2.0** 下实际运行的课程基础测试。

| 实验 | 在宿主机运行 | 通过的检查 | 结果 |
| --- | --- | --- | --- |
| 用户态工具 | `make -C xv6-lab1 grade` | `sleep` 3 项、`pingpong` 2 项、`find` 4 项 | **9/9 · 60/60 分** |
| 进程与系统调用 | `make -C xv6-lab2 grade` | `exit`、`wait`、`yield` 各 1 项 | **3/3 · 100/100 分** |

## 课程基线与原始提交

`lab1` 从课程框架标签 `util-base-26` 整理，`lab2` 从 `syscall-26-fall-v2` 整理。每个分支的第一条提交保存课程基线快照，第二条提交应用该实验的原始补丁。这样既可以运行整个内核，也可以单独查看作业改动。[HITSZ 课程框架](https://gitee.com/ftutorials/xv6-oslabs-hitsz)

`main` 分支保留了[两份原始补丁](patches)和[重建脚本](scripts/prepare-lab.sh)。如需从课程框架独立重建，在 `main` 根目录运行 `sh scripts/prepare-lab.sh 1` 或 `sh scripts/prepare-lab.sh 2`。脚本按固定提交从 Gitee 获取代码并应用补丁，结果存放在 `.work/lab1` 或 `.work/lab2`。
