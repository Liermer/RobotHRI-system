# CLAUDE.md

This file provides guidance to Claude Code (claude.ai/code) when working with code in this repository.

## Project Overview

RobotHRI-system 是一个康复机器人外骨骼控制系统，控制 6 自由度（2 条腿 × 3 个关节）的下肢外骨骼。系统采用有限状态机（FSM）架构、多线程控制、EtherCAT 电机通信、MuJoCo 物理仿真及 RGBD 感知。

## Build Commands

```bash
# 日常增量编译（推荐）
./fastbuild.sh

# 指定并行线程数
./fastbuild.sh --jobs 16

# 只编译某个 target
./fastbuild.sh --target <target_name>

# 修改了 CMakeLists.txt 或 cmake_config.cmake 后需要重新配置
./fastbuild.sh --reconfigure

# 完全清除重建
./fastbuild.sh --clean
# 或
./totalbuild.sh

# 编译并运行（需要 sudo，因为 EtherCAT 需要 raw socket 权限）
sudo ./run.sh
```

最终可执行文件：`./build/robotHRI`

## Architecture

系统分为三个主要空间（Space），各空间在独立线程中运行：

### InteractiveSpace（入口）
- `InteractiveSpace/main.cpp`：程序入口，创建 3 个 pthread 线程：
  1. OS 调度器线程（`os_scheduler`）
  2. 电机控制线程（`motor_control`）
  3. MuJoCo 感知线程（当前注释掉）

### TaskSpace（任务与状态管理）
分为三个子模块：

- **OS/**：优先级任务调度器，支持最多 20 个优先级层级。`os_task_manager` 管理任务队列与调度。
- **Tasks/**：高层任务定义，包含 FSM 任务（`TaskFSMs/`）。`task_manager` 负责初始化和注册任务。
- **FSM/**：核心状态机引擎，管理机器人行为。状态层次结构：
  - 系统级：Initialize → SystemCheck → SystemReady / SystemFailed / DeviceLost
  - 训练模式：Seated（坐姿）、StandingUp/SittingDown（起立/坐下）、Standing（站立）
  - 步行模式：NormalWalk、UpStairs、DownStairs、UpSlopes、DownSlopes、SteppingStones
  - 步行子状态：DoubleStance（双支撑）、单腿运动、镜像运动

### ExecutiveSpace（电机控制层）
- 通过 SOEM（Simple Open EtherCAT Master）库与电机通信
- `motor_control.cpp`：电机控制逻辑
- `motor_connection.cpp`：EtherCAT 连接管理
- `config.h`：EtherCAT 消息结构定义
- `math_ops.cpp`：控制用数学运算
- `transmit.cpp`：数据传输

### mujoco_RGBD（仿真与感知）
- MuJoCo 物理引擎仿真
- 基于点云的楼梯检测（`stair_perception/`）
- 深度/RGBD 渲染（OpenGL + GLFW）

## Build System

- CMake 构建，C++17 标准，编译优化 `-O3`
- Toolchain 文件：`cmake_config.cmake`（定义目录路径变量）
- CMake 库目标：
  - `FSM`：状态机库
  - `motor`（别名 `ExecutiveSpace::motor`）：电机控制静态库
  - `OS`：任务调度库
  - `Tasks`：任务管理库
  - `stair_perception`：楼梯感知库
- 第三方依赖：MuJoCo（`thirdparty/Mujoco/`）、PCL、GLFW、OpenGL、SOEM

## Key Conventions

- EtherCAT 通信需要 root 权限（raw socket），运行时必须使用 `sudo`
- 电机相关的 SOEM 第三方库源码为 C 语言（`.c`），项目自身代码为 C++（`.cpp`）
- FSM 状态通过独立目录组织，每个状态有自己的 `CMakeLists.txt`
- 全局变量 `g_os_task_manager` 跨线程共享，用于任务调度
