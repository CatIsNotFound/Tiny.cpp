# OS::System 模块

命名空间: `Tiny::OS`

---

## 目录

1. [模块简介](#1-模块简介)
2. [头文件](#2-头文件)
3. [全局常量](#3-全局常量)
4. [数据结构](#4-数据结构)
5. [系统信息函数](#5-系统信息函数)
6. [Process 子模块](#6-process-子模块)
7. [FileSystem 类](#7-filesystem-类)
8. [FileSnapShot 类](#8-filesnapshot-类)
9. [使用示例](#9-使用示例)
10. [注意事项](#10-注意事项)

---

## 1. 模块简介

`OS::System` 模块提供系统信息获取、进程管理、文件监控和文件系统操作功能：

- **系统信息**: CPU、内存、磁盘、主机信息获取
- **Process 子模块**: 进程枚举、子进程创建与管理（替代旧版顶层 `exec`）
- **文件系统**: 目录创建、文件复制移动删除、路径遍历
- **FileSnapShot**: 文件状态变化监控

---

## 2. 头文件

```cpp
// CMake 方式
#include <Tiny/OS/System.hpp>
// 直接复制源代码方式
#include "OS/System.hpp"
```

**p.s: 在 Windows 环境下，若仅编译单文件，需要手动包含 `pdh` 和 `advapi32` 静态库。**

---

## 3. 全局常量

### Name

```cpp
constexpr const char* Name("...");
```

**说明**: 当前操作系统名称常量，根据编译平台自动定义。

| 平台 | 值 |
|------|-----|
| Windows | `"windows"` |
| Linux | `"linux"` |
| macOS | `"apple"` |
| Unix | `"unix"` |
| Android | `"android"` |
| FreeBSD | `"FreeBSD"` |
| 其他 | `"unknown"` |

**使用示例**:
```cpp
#include "OS/System.hpp"
#include <iostream>

int main() {
    std::cout << "Current OS: " << Tiny::OS::Name << std::endl;
    return 0;
}
```

---

## 4. 数据结构

### 4.1 HostInfo 结构体

```cpp
struct HostInfo {
    std::string host_name{};   // 主机名
    std::string user_name{};   // 当前用户名
    std::string os_name{};     // 操作系统名称
    std::string machine{};     // 机器架构
    std::string version{};     // 系统版本
};
```

| 字段 | 类型 | 说明 |
|------|------|------|
| `host_name` | `std::string` | 计算机在网络中的名称 |
| `user_name` | `std::string` | 当前登录用户名 |
| `os_name` | `std::string` | 操作系统名称（如 "Windows 10"、"Ubuntu"） |
| `machine` | `std::string` | 硬件架构（如 "x86_64"） |
| `version` | `std::string` | 操作系统版本号 |

### 4.2 CPU_Arch 枚举

```cpp
enum class CPU_Arch {
    Unknown     = 0,
    X86         = 1,
    X86_64      = 2,
    ARM32       = 3,
    ARM64       = 4,
    LoongArch   = 5,  // 龙芯架构
    MIPS        = 6,  // MIPS 架构
    RISCV       = 7,  // RISC-V 架构
    IA64        = 8   // Intel Itanium
};
```

### 4.3 CPU 结构体

```cpp
struct CPU {
    std::string name{};          // CPU 型号名称
    CPU_Arch machine{};          // CPU 架构
    uint32_t cores{};            // 核心数
    uint32_t page_size{};        // 内存页大小（字节）
    float total_usage{};         // 总体使用率（百分比）
    std::vector<float> usages{}; // 各核心使用率
};
```

| 字段 | 类型 | 说明 |
|------|------|------|
| `name` | `std::string` | CPU 型号/名称 |
| `machine` | `CPU_Arch` | CPU 架构类型 |
| `cores` | `uint32_t` | 逻辑核心数量 |
| `page_size` | `uint32_t` | 系统内存页大小 |
| `total_usage` | `float` | 总体 CPU 使用率（0-100） |
| `usages` | `std::vector<float>` | 每个核心的使用率 |

### 4.4 Memory 结构体

```cpp
struct Memory {
    size_t total_ram{};        // 总物理内存
    size_t free_ram{};         // 空闲物理内存
    size_t available_ram{};    // 可用物理内存
    size_t used_ram{};         // 已用物理内存
    size_t total_swap{};       // 总交换空间
    size_t free_swap{};        // 空闲交换空间
    
    // macOS 特有字段
    size_t app_free_mem{};
    size_t app_active_mem{};
    size_t app_inactive_mem{};
    size_t app_wired_mem{};
    size_t app_compress_mem{};
    size_t app_speculative_mem{};
};
```

| 字段 | 类型 | 说明 | 平台支持 |
|------|------|------|----------|
| `total_ram` | `size_t` | 总物理内存（字节） | All |
| `free_ram` | `size_t` | 完全空闲内存（字节） | All |
| `available_ram` | `size_t` | 应用程序可用内存（字节） | All |
| `used_ram` | `size_t` | 已使用内存（字节） | All |
| `total_swap` | `size_t` | 总交换空间（字节） | All |
| `free_swap` | `size_t` | 空闲交换空间（字节） | All |
| `app_*` | `size_t` | macOS 特有内存统计 | macOS only |

### 4.5 DiskSpace 结构体

```cpp
struct DiskSpace {
    size_t total_bytes{};      // 总容量
    size_t free_bytes{};       // 空闲容量
    size_t used_bytes{};       // 已用容量
    size_t available_bytes{};  // 可用容量（考虑保留空间）
};
```

---

## 5. 系统信息函数

### 5.1 getCPUArchName

```cpp
const char* getCPUArchName(CPU_Arch cpu_arch);
```
- **功能**: 获取 CPU 架构名称字符串
- **参数**: `cpu_arch` - CPU 架构枚举值
- **返回值**: 架构名称（如 "x86_64"、"arm64"）

### 5.2 currentHostInfo

```cpp
HostInfo currentHostInfo();
```
- **功能**: 获取当前主机信息
- **返回值**: `HostInfo` 结构体

### 5.3 currentCPUInfo

```cpp
CPU currentCPUInfo(size_t internal = 50);
```
- **功能**: 获取当前 CPU 信息
- **参数**: `internal` - 采样间隔（毫秒），默认 50ms
- **返回值**: `CPU` 结构体
- **注意事项**: 获取使用率会阻塞指定的采样间隔时间

### 5.4 currentMemory

```cpp
Memory currentMemory();
```
- **功能**: 获取当前内存信息
- **返回值**: `Memory` 结构体

### 5.5 currentDiskSpace

```cpp
DiskSpace currentDiskSpace();
```
- **功能**: 获取当前磁盘空间信息
- **返回值**: `DiskSpace` 结构体

### 5.6 getHostInfo

```cpp
bool getHostInfo(HostInfo& info);
```
- **功能**: 获取主机信息到引用参数
- **参数**: `info` - 输出参数
- **返回值**: `true` 表示成功

### 5.7 getCPUInfo

```cpp
bool getCPUInfo(CPU& info, size_t internal = 50);
```
- **功能**: 获取 CPU 信息
- **参数**: 
  - `info` - 输出参数
  - `internal` - 采样间隔（毫秒），默认 50ms
- **返回值**: `true` 表示成功

### 5.8 getMemory

```cpp
bool getMemory(Memory& memory);
```
- **功能**: 获取内存信息
- **参数**: `memory` - 输出参数
- **返回值**: `true` 表示成功

### 5.9 getDiskSpace

```cpp
bool getDiskSpace(DiskSpace& disk_space);
```
- **功能**: 获取磁盘空间信息
- **参数**: `disk_space` - 输出参数
- **返回值**: `true` 表示成功

### 5.10 getCurrentCPUArch

```cpp
CPU_Arch getCurrentCPUArch();
```
- **功能**: 获取当前 CPU 架构
- **返回值**: `CPU_Arch` 枚举值

### 5.11 lastSystemError

```cpp
uint32_t lastSystemError(std::string* info = nullptr);
```
- **功能**: 获取最后一次系统错误码和可选的错误描述
- **参数**:
  - `info` - 可选输出参数，非 `nullptr` 时接收错误描述字符串
- **返回值**: 系统错误码（`uint32_t`）。Windows 下为 `GetLastError()` 返回值，Unix/Linux 下为 `errno` 值
- **注意事项**: 
  - Windows 平台使用 `FormatMessageA()` 格式化错误描述
  - Unix/Linux 平台使用 `strerror()` 获取错误描述
  - 该函数获取的是最近一次系统调用的错误码
  - 每次调用会重置内部错误状态

### 5.12 isAdmin

```cpp
bool isAdmin();
```
- **功能**: 检查当前进程是否以管理员/root 权限运行
- **返回值**: `true` 表示以管理员/root 权限运行
- **注意事项**:
  - Windows 平台检查当前用户是否属于管理员组
  - Unix/Linux 平台检查有效用户 ID 是否为 0（root）

### 5.13 exec (顶层函数, 已废弃)

```cpp
[[deprecated("请使用 `Tiny::OS::Process::exec()` 函数代替!")]]
int exec(const std::string& command, size_t timeout_ms = 0,
         std::string* output = nullptr, std::string* error = nullptr);
```
- **状态**: ⚠️ **已废弃 (Deprecated)**，将在下个版本移除
- **替代方案**: 使用 `Tiny::OS::Process::exec()`
- **功能**: 执行外部命令并等待其结束，支持超时控制与输出捕获
- **参数**:
  - `command` - 要执行的命令行字符串
  - `timeout_ms` - 超时时间（毫秒），默认 `0` 表示一直等待
  - `output` - 可选输出参数，接收命令的标准输出
  - `error` - 可选输出参数，接收命令的标准错误
- **返回值**: 命令进程的退出码（0-255 正常，-1/-2/127 特殊值）
- **实现说明**: 此函数内部直接转发到 `Process::exec()`

---

## 6. Process 子模块

命名空间: `Tiny::OS::Process`

### 6.1 模块简介

进程相关操作，包括进程信息枚举、子进程启动与管理。

### 6.2 Status 枚举

```cpp
enum class Status {
    Unknown,              // 未知状态
    Running,              // 运行中
    Idle,                 // 空闲
    Sleeping,             // 睡眠中
    UninterruptibleSleep, // 不可中断睡眠
    Stopped,              // 已停止
    Zombie,               // 僵尸进程
    Terminated            // 已终止
};
```

### 6.3 Process 结构体

```cpp
struct Process {
    size_t pid{};           // 进程 ID
    size_t ppid{};          // 父进程 ID
    std::string name{};     // 进程名称
    std::string command{};  // 命令行 (Windows 下可能显示为执行路径)
    Status status{};        // 进程状态
    float cpu{};            // CPU 使用率 (%)
    size_t memory{};        // 内存占用 (字节)
    std::string user_name{};// 所属用户名
    uint32_t error_code{};  // 捕获时的错误码 (仅 Windows，可能移除)

    explicit Process() = default;
    explicit Process(size_t pid, bool get_more = false, size_t delay_ms = 500);
    void update(size_t PID, bool get_more = false, size_t delay_ms = 500);
    void update(bool get_more = false, size_t delay_ms = 500);
    void reset();
    static Process currentProcess(bool get_more = false, size_t delay_ms = 500);
};
```

| 字段 | 类型 | 说明 |
|------|------|------|
| `pid` | `size_t` | 进程 ID |
| `ppid` | `size_t` | 父进程 ID |
| `name` | `std::string` | 进程名 |
| `command` | `std::string` | 命令行/执行路径 |
| `status` | `Status` | 进程状态 |
| `cpu` | `float` | CPU 使用率 (%) |
| `memory` | `size_t` | 内存占用 (字节) |
| `user_name` | `std::string` | 所属用户 |
| `error_code` | `uint32_t` | 错误码（仅 Windows，可能移除） |

#### Process 构造与更新

```cpp
explicit Process(size_t pid, bool get_more = false, size_t delay_ms = 500);
```
- **功能**: 根据指定 PID 构造并立即更新进程信息
- **参数**:
  - `pid` - 目标进程 ID
  - `get_more` - 是否获取更多详细信息（如 CPU/内存/用户名），默认 `false`
  - `delay_ms` - 采样间隔毫秒数（用于计算 CPU 使用率），默认 500ms

```cpp
void update(size_t PID, bool get_more = false, size_t delay_ms = 500);
```
- **功能**: 重新加载指定 PID 的进程信息

```cpp
void update(bool get_more = false, size_t delay_ms = 500);
```
- **功能**: 重新加载当前对象所代表进程的信息

```cpp
void reset();
```
- **功能**: 清空所有进程信息字段

```cpp
static Process currentProcess(bool get_more = false, size_t delay_ms = 500);
```
- **功能**: 获取当前进程的 Process 信息
- **返回值**: 表示当前进程的 Process 对象

### 6.4 进程列表函数

```cpp
std::vector<Process> listProcess(bool get_more = false, size_t delay_ms = 500, bool *ok = nullptr);
```
- **功能**: 枚举系统中所有进程
- **参数**:
  - `get_more` - 是否获取详细信息（CPU/内存/用户名），默认 `false`
  - `delay_ms` - 采样间隔，默认 500ms
  - `ok` - 可选输出参数，成功时设为 `true`
- **返回值**: 所有进程的 Process 对象数组

```cpp
bool listProcess(std::vector<Process>& list, bool get_more = false, size_t delay_ms = 500,
                 bool remove_terminated_process = true, std::vector<size_t>* remove_pid_list = nullptr);
```
- **功能**: 获取进程列表并更新已有的列表对象
- **参数**:
  - `list` - 进程列表（输入/输出）
  - `get_more` - 是否获取详细信息
  - `delay_ms` - 采样间隔
  - `remove_terminated_process` - 是否自动移除已终止进程，默认 `true`
  - `remove_pid_list` - 可选输出，被移除的进程 PID 列表
- **返回值**: `true` 表示成功

```cpp
bool updateProcessList(std::vector<Process>& list, bool get_more = false, size_t delay_ms = 500,
                       bool remove_terminated_process = true, std::vector<size_t>* remove_pid_list = nullptr);
```
- **功能**: 更新已有的进程列表（重新采样 CPU/内存使用率）
- **参数**: 同重载版 `listProcess`
- **返回值**: `true` 表示成功
- **说明**: 与 `listProcess` 重载版类似，但更倾向于在原有列表基础上做增量更新

### 6.5 Child 类（子进程管理）

```cpp
class Child {
public:
    explicit Child(bool catch_mode = true, bool use_pipe2 = true);
    explicit Child(const std::string& execute_path, bool catch_mode = true, bool use_pipe2 = true);
    ~Child();

    bool run(const std::string &programme);
    bool exec(const std::string& command);

    int wait();
    int stop(size_t timeout_ms = 5000);
    void terminate();
    void kill();

    size_t pid() const;
    bool   running() const;
    int    exitCode() const;
    std::string catchOutput(int64_t timeout_ms = 0, bool* ok = nullptr) const;
    std::string catchError(int64_t timeout_ms = 0, bool* ok = nullptr) const;
    bool catchAll(std::string& output, std::string& error, int64_t timeout_ms = 0) const;
    std::string lastOutput(bool *ok = nullptr) const;
    std::string lastError(bool *ok = nullptr) const;
    std::string output(bool *ok = nullptr) const;
    std::string errorOutput(bool *ok = nullptr) const;
};
```

**using 别名**: `using SubProcess = Process::Child;`

#### Child 构造函数

```cpp
explicit Child(bool catch_mode = true, bool use_pipe2 = true);
explicit Child(const std::string& execute_path, bool catch_mode = true, bool use_pipe2 = true);
```
- **参数**:
  - `catch_mode` - 是否捕获子进程的 stdout/stderr，默认 `true`
  - `use_pipe2` - 是否使用管道（Unix 下为 `pipe2`），默认 `true`
  - `execute_path` - 可执行文件路径（可选预设置）

#### 启动进程

```cpp
bool run(const std::string &programme);
```
- **功能**: 运行指定的可执行程序（不经过 shell）
- **参数**: `programme` - 可执行文件路径及参数
- **返回值**: `true` 表示成功启动

```cpp
bool exec(const std::string& command);
```
- **功能**: 执行 shell 命令（经过 shell 解析，支持管道、重定向等）
- **参数**: `command` - shell 命令字符串
- **返回值**: `true` 表示成功启动

#### 进程控制

```cpp
int wait();
```
- **功能**: 阻塞等待子进程结束
- **返回值**: 子进程退出码；若进程仍在运行则返回 -1

```cpp
int stop(size_t timeout_ms = 5000);
```
- **功能**: 温和停止子进程（发送终止信号）
- **参数**: `timeout_ms` - 等待超时，默认 5000ms
- **返回值**: 子进程退出码

```cpp
void terminate();
```
- **功能**: 请求终止子进程（SIGTERM / TerminateProcess）

```cpp
void kill();
```
- **功能**: 强制杀死子进程（SIGKILL / TerminateProcess 强制）

#### 进程状态查询

```cpp
size_t pid() const;
bool   running() const;
int    exitCode() const;
```

#### 输出捕获

```cpp
std::string catchOutput(int64_t timeout_ms = 0, bool* ok = nullptr) const;
```
- **功能**: 捕获并返回子进程的标准输出
- **参数**:
  - `timeout_ms` - 超时（毫秒），0 表示阻塞直到有输出或进程结束
  - `ok` - 可选输出参数
- **返回值**: stdout 内容

```cpp
std::string catchError(int64_t timeout_ms = 0, bool* ok = nullptr) const;
```
- **功能**: 捕获并返回子进程的标准错误
- **参数**: 同上
- **返回值**: stderr 内容

```cpp
bool catchAll(std::string& output, std::string& error, int64_t timeout_ms = 0) const;
```
- **功能**: 同时捕获 stdout 和 stderr
- **返回值**: `true` 表示成功

```cpp
std::string lastOutput(bool *ok = nullptr) const;
std::string lastError(bool *ok = nullptr) const;
std::string output(bool *ok = nullptr) const;
std::string errorOutput(bool *ok = nullptr) const;
```
- **功能**: 获取已缓冲的输出内容（非阻塞）
- **说明**: `lastOutput/lastError` 返回最近一次捕获的内容；`output/errorOutput` 返回全部累计内容

### 6.6 独立函数

```cpp
int exec(const std::string& command, size_t timeout_ms = 0,
         std::string* output = nullptr, std::string* error = nullptr);
```
- **功能**: 执行外部命令并等待其结束，支持超时控制与输出捕获
- **参数**:
  - `command` - 命令字符串（Windows 下交由 `CreateProcess`，Unix 下拆分参数后通过 `execvp` 执行）
  - `timeout_ms` - 超时时间（毫秒），默认 `0` 表示一直等待。超时后：
    - Windows：通过 Job Object 终止整个进程树，退出码 127
    - Unix/Linux：先 `SIGTERM`，5 秒后仍未退出则 `SIGKILL`
  - `output` - 可选，接收 stdout
  - `error` - 可选，接收 stderr
- **返回值**:
  | 返回值 | 含义 |
  |--------|------|
  | `0 - 255` | 正常退出码 |
  | `-1` | 内部错误（管道/fork 失败、命令为空） |
  | `-2` | 仅 Windows：无法启动进程 |
  | `127` | 超时被终止；Unix 下还包括 `execvp` 失败或信号终止 |
- **注意事项**: 不经过系统 Shell，不支持管道、重定向等 Shell 语法

```cpp
bool detach(const std::string &programme, size_t* pid = nullptr);
```
- **功能**: 启动后台进程（脱离当前会话）
- **参数**:
  - `programme` - 可执行程序及参数
  - `pid` - 可选输出参数，接收后台进程 PID
- **返回值**: `true` 表示成功启动

```cpp
bool kill(size_t pid, bool force = false);
```
- **功能**: 结束指定 PID 的进程
- **参数**:
  - `pid` - 目标进程 ID
  - `force` - 是否强制杀死（默认 `false`，先发 SIGTERM）
- **返回值**: `true` 表示成功发送终止信号

---

## 7. FileSystem 类

### 7.1 类简介

提供静态文件系统操作函数，包括目录创建、文件复制移动删除、路径遍历等。

### 7.2 目录操作

#### chDir

```cpp
static bool chDir(const Path& path);
static bool chDir(const std::string& path);
```
- **功能**: 切换当前工作目录
- **参数**: `path` - 目标目录路径
- **返回值**: `true` 表示成功

#### mkDir

```cpp
static bool mkDir(const Path& path);
static bool mkDir(const std::string& path);
```
- **功能**: 创建目录
- **参数**: `path` - 目录路径
- **返回值**: `true` 表示成功
- **约束**: 父目录必须存在

### 7.3 文件操作

#### mkFile (重载)

```cpp
static bool mkFile(const Path& path, const std::vector<uint8_t>& data = {});
static bool mkFile(const std::string& path, const std::vector<uint8_t>& data = {});
static bool mkFile(const Path& path, const std::string& data);
static bool mkFile(const std::string& path, const std::string& data);
```
- **功能**: 创建文件（可附带初始内容）
- **参数**: 
  - `path` - 文件路径
  - `data` - 初始内容（可选）
- **返回值**: `true` 表示成功

#### mkLink

```cpp
static bool mkLink(const std::string& path, const std::string& link_dest);
static bool mkLink(const std::string& path, const Path& link_dest);
```
- **功能**: 创建符号链接
- **参数**: 
  - `path` - 链接路径
  - `link_dest` - 目标路径
- **返回值**: `true` 表示成功

#### cpFile

```cpp
static bool cpFile(const Path& src, const Path& dest);
static bool cpFile(const Path& src, const std::string& dest);
```
- **功能**: 复制文件
- **参数**: 
  - `src` - 源文件路径
  - `dest` - 目标路径
- **返回值**: `true` 表示成功

#### cpDir

```cpp
static bool cpDir(const Path& src, const Path& dest);
static bool cpDir(const Path& src, const std::string& dest);
```
- **功能**: 复制目录（递归）
- **参数**: 
  - `src` - 源目录路径
  - `dest` - 目标路径
- **返回值**: `true` 表示成功

#### mvFile

```cpp
static bool mvFile(const Path& src, const Path& dest);
static bool mvFile(const Path& src, const std::string& dest);
```
- **功能**: 移动/重命名文件
- **参数**: 
  - `src` - 源文件路径
  - `dest` - 目标路径
- **返回值**: `true` 表示成功

#### mvDir

```cpp
static bool mvDir(const Path& src, const Path& dest);
static bool mvDir(const Path& src, const std::string& dest);
```
- **功能**: 移动/重命名目录
- **参数**: 
  - `src` - 源目录路径
  - `dest` - 目标路径
- **返回值**: `true` 表示成功

#### rmFile

```cpp
static bool rmFile(const Path& path);
static bool rmFile(const std::string& path);
```
- **功能**: 删除文件
- **参数**: `path` - 文件路径
- **返回值**: `true` 表示成功

#### rmDir

```cpp
static bool rmDir(const Path& path, bool recursion = false);
static bool rmDir(const std::string& path, bool recursion = false);
```
- **功能**: 删除目录
- **参数**: 
  - `path` - 目录路径
  - `recursion` - 是否递归删除内容，默认 false
- **返回值**: `true` 表示成功
- **约束**: 非递归模式下目录必须为空

### 7.4 路径查询

#### currentPath

```cpp
static Path currentPath();
```
- **功能**: 获取当前工作目录
- **返回值**: 当前目录的 Path 对象

#### homePath

```cpp
static Path homePath();
```
- **功能**: 获取用户主目录
- **返回值**: 用户主目录的 Path 对象

#### cachePath

```cpp
static Path cachePath();
```
- **功能**: 获取用户缓存目录
- **返回值**: 缓存目录的 Path 对象

#### localDataPath

```cpp
static Path localDataPath();
```
- **功能**: 获取用户本地数据目录
- **返回值**: 本地数据目录的 Path 对象

### 7.5 目录遍历

#### listPath (重载)

```cpp
static std::vector<Path> listPath(const Path& path, 
                                   uint8_t recursion_count = 1, 
                                   const std::function<bool(const Path&)>& filter = {});
static std::vector<Path> listPath(const std::string& path, 
                                   uint8_t recursion_count = 1, 
                                   const std::function<bool(const Path&)>& filter = {});
static std::vector<Path> listPath(uint8_t recursion_count = 1, 
                                   const std::function<bool(const Path&)>& filter = {});
```
- **功能**: 列出目录内容
- **参数**: 
  - `path` - 目标目录路径（可选，默认为当前目录）
  - `recursion_count` - 递归深度，0 或 255 表示无限，默认 1（仅当前层）
  - `filter` - 过滤函数（可选）
- **返回值**: Path 对象数组

#### listPathEx (重载)

```cpp
using LayerMap = std::unordered_map<size_t, std::vector<Path>>;

static LayerMap listPathEx(const Path& path, 
                           uint8_t recursion_count = 1,
                           const std::function<bool(const Path&, bool&)>& found_event = {});
static LayerMap listPathEx(const std::string& path, 
                           uint8_t recursion_count = 1,
                           const std::function<bool(const Path&, bool&)>& found_event = {});
```
- **功能**: 增强型目录遍历，按深度层级组织结果
- **参数**: 
  - `path` - 目标目录路径
  - `recursion_count` - 递归深度，0 或 255 表示无限，默认 1
  - `found_event` - 回调函数（可选），可设置 `stop=true` 提前终止
- **返回值**: `LayerMap`，键为深度层级（0 = 根目录），值为该深度的 Path 对象数组

---

## 8. FileSnapShot 类

### 8.1 类简介

文件状态监控类，通过对文件/目录进行前后快照对比，检测文件系统变化（重命名、大小变化、权限修改、时间戳变化、所有者变更、内容修改等）。

### 8.2 Trigger 枚举（位标志）

```cpp
enum Trigger : uint8_t {
    None         = 0,    // 不监控任何变化
    Filename     = 1,    // 文件名变化
    Filesize     = 2,    // 文件大小变化
    Permission   = 4,    // 权限变化
    Timestamp    = 8,    // 时间戳变化
    Owner        = 16,   // 所有者/组变化
    Metadata     = 31,   // Filename | Filesize | Permission | Timestamp | Owner
    Context      = 32,   // 文件内容变化（通过 CRC32 检测）
    All          = 63    // 所有变化（Metadata | Context）
};
```

### 8.3 CaptureResult 结构体

```cpp
struct CaptureResult {
    size_t index{};      // 变化路径在 FileSnapShot 中的索引
    uint8_t trigger{};   // 触发变化的 Trigger 位标志（可能同时有多个位）
};
```

### 8.4 构造/析构

```cpp
explicit FileSnapShot() = default;
FileSnapShot(Trigger trigger);
~FileSnapShot() = default;
```
- **参数**: `trigger` - 监控模式位标志组合

**注意**: FileSnapShot 禁止拷贝和移动。

### 8.5 路径管理

#### addPath

```cpp
void addPath(Path* path);
void addPath(Path& path);
```
- **功能**: 添加要监控的路径
- **参数**: `path` - Path 对象的指针或引用

#### removePath

```cpp
void removePath(const std::string& path);
void removePath(Path* path);
void removePath(Path& path);
```
- **功能**: 移除已监控的路径

#### clearAll

```cpp
void clearAll();
```
- **功能**: 清空所有监控路径和快照

#### clearSnapshot

```cpp
void clearSnapshot();
```
- **功能**: 仅清空快照数据（保留监控路径列表）

#### setTrigger

```cpp
void setTrigger(Trigger trigger);
```
- **功能**: 修改监控触发模式

### 8.6 快照检查

```cpp
bool check(uint32_t check_count = 1, uint32_t check_delay_ms = 1000, std::vector<CaptureResult> *result = nullptr);
```
- **功能**: 执行快照对比检查，检测变化
- **参数**:
  - `check_count` - 检查次数（多次检查间会重新快照，检测持续性变化），默认 1
  - `check_delay_ms` - 多次检查间的延迟毫秒数，默认 1000ms
  - `result` - 可选输出参数，接收所有检测到的变化结果
- **返回值**: `true` 表示至少检测到一个变化

### 8.7 状态查询

```cpp
uint8_t trigger() const;
```
- **功能**: 获取当前监控触发模式
- **返回值**: Trigger 位标志值

```cpp
Path& operator[](size_t index) const;
```
- **功能**: 通过索引访问监控的 Path 对象
- **返回值**: Path 引用

```cpp
size_t count() const;
size_t size() const;
```
- **功能**: 获取监控路径数量

---

## 9. 使用示例

### 9.1 系统信息获取示例

```cpp
#include "OS/System.hpp"
#include <iostream>

int main() {
    // 主机信息
    auto host = Tiny::OS::currentHostInfo();
    std::cout << "主机名: " << host.host_name << std::endl;
    std::cout << "用户名: " << host.user_name << std::endl;
    std::cout << "系统: " << host.os_name << " " << host.version << std::endl;
    
    // CPU 信息（采样 100ms）
    auto cpu = Tiny::OS::currentCPUInfo(100);
    std::cout << "名称: " << cpu.name << std::endl;
    std::cout << "架构: " << Tiny::OS::getCPUArchName(cpu.machine) << std::endl;
    std::cout << "核心数: " << cpu.cores << std::endl;
    std::cout << "使用率: " << cpu.total_usage << "%" << std::endl;
    
    // 内存信息
    auto mem = Tiny::OS::currentMemory();
    std::cout << "总内存: " << mem.total_ram / 1024 / 1024 << " MB" << std::endl;
    
    // 磁盘信息
    auto disk = Tiny::OS::currentDiskSpace();
    std::cout << "总容量: " << disk.total_bytes / 1024 / 1024 / 1024 << " GB" << std::endl;
    
    return 0;
}
```

### 9.2 进程管理示例

```cpp
#include "OS/System.hpp"
#include <iostream>

int main() {
    using namespace Tiny::OS;
    
    // 列出所有进程
    bool ok;
    auto processes = Process::listProcess(true, 500, &ok);
    std::cout << "共 " << processes.size() << " 个进程" << std::endl;
    for (const auto& p : processes) {
        std::cout << "  [" << p.pid << "] " << p.name 
                  << " (CPU: " << p.cpu << "%, MEM: " << p.memory / 1024 << " KB)" 
                  << std::endl;
    }
    
    // 获取当前进程
    auto me = Process::currentProcess();
    std::cout << "当前进程 PID: " << me.pid << std::endl;
    
    // 执行外部命令（推荐使用 Process::exec）
    std::string output, error;
    int code = Process::exec("git --version", 5000, &output, &error);
    std::cout << "退出码: " << code << std::endl;
    std::cout << output << std::endl;
    
    return 0;
}
```

### 9.3 Child 子进程示例

```cpp
#include "OS/System.hpp"
#include <iostream>

int main() {
    // 创建子进程并捕获输出
    Tiny::OS::Process::Child child(true, true);
    
    if (child.exec("ping -n 1 127.0.0.1")) {
        std::cout << "子进程已启动, PID: " << child.pid() << std::endl;
        
        // 等待并获取输出
        std::string out, err;
        if (child.catchAll(out, err, 10000)) {
            std::cout << "STDOUT:\n" << out << std::endl;
            if (!err.empty()) std::cout << "STDERR:\n" << err << std::endl;
        }
        int exit_code = child.wait();
        std::cout << "退出码: " << exit_code << std::endl;
    }
    
    return 0;
}
```

### 9.4 文件监控示例

```cpp
#include "OS/System.hpp"
#include <iostream>
#include <thread>

int main() {
    using namespace Tiny::OS;
    
    // 监控一个目录的内容变化
    FileSnapShot snapshot(FileSnapShot::Filename | FileSnapShot::Filesize | FileSnapShot::Context);
    
    Path dir("./watch_dir");
    snapshot.addPath(dir);
    
    // 初始快照
    auto results = std::vector<FileSnapShot::CaptureResult>();
    bool changed = snapshot.check(1, 1000, &results);
    
    std::cout << "开始监控目录变化..." << std::endl;
    
    for (int i = 0; i < 10; ++i) {
        std::this_thread::sleep_for(std::chrono::seconds(2));
        
        changed = snapshot.check(1, 0, &results);
        if (changed) {
            std::cout << "检测到变化! 共 " << results.size() << " 项" << std::endl;
            for (const auto& r : results) {
                Path& p = snapshot[r.index];
                std::cout << "  " << p.path() << " trigger=" << (int)r.trigger << std::endl;
            }
        }
    }
    
    return 0;
}
```

### 9.5 文件系统操作示例

```cpp
#include "OS/System.hpp"
#include <iostream>

int main() {
    using namespace Tiny::OS;
    
    // 创建目录
    FileSystem::mkDir("./test_dir");
    
    // 创建文件
    FileSystem::mkFile("./test_dir/file.txt", "Hello, World!");
    
    // 复制文件
    FileSystem::cpFile("./test_dir/file.txt", "./test_dir/file_copy.txt");
    
    // 列出目录
    auto files = FileSystem::listPath("./test_dir");
    for (const auto& f : files) {
        std::cout << f.shortFileName() << std::endl;
    }
    
    // 删除文件和目录
    FileSystem::rmFile("./test_dir/file.txt");
    FileSystem::rmFile("./test_dir/file_copy.txt");
    FileSystem::rmDir("./test_dir");
    
    return 0;
}
```

---

## 10. 注意事项

### 10.1 CPU 使用率获取

- `getCPUInfo()` 和 `currentCPUInfo()` 需要采样间隔（默认 50ms）
- 调用会阻塞指定的时间
- 采样间隔越长，结果越准确
- Windows 使用性能计数器 API
- Unix/Linux 读取 `/proc/stat`
- macOS 使用 `host_statistics()`

### 10.2 内存信息差异

- **Windows**: 使用 `GlobalMemoryStatusEx()`
- **Linux**: 读取 `/proc/meminfo`
- **macOS**: 使用 `host_statistics64()`，提供额外的内存分类

### 10.3 进程操作

- `Process::exec()` 不经过系统 Shell，不支持管道/重定向通配符
- 顶层 `Tiny::OS::exec()` 已废弃，内部转发到 `Process::exec()`，将在下个版本移除
- `Child::run()` 直接执行可执行文件；`Child::exec()` 经过 shell 解析
- 强制杀死进程在某些平台上可能无法立即生效

### 10.4 FileSnapShot 注意事项

- `Trigger::Context` 会对每个文件计算 CRC32，大文件可能较慢
- 同时监控大量文件时性能下降明显
- 快照存储的是 Path 指针，监控期间请不要销毁 Path 对象
- FileSnapShot 禁止拷贝和移动

### 10.5 错误处理

- 系统信息函数通过返回值或输出参数指示错误
- `lastSystemError()` 返回平台原生错误码（Windows DWORD / Unix int）
- `Process::exec()` 返回特殊退出码（-1/-2/127），不一定等同于 shell 退出码

### 10.6 特殊路径

| 路径 | Windows | Unix/Linux | macOS |
|------|---------|------------|-------|
| Home | `%USERPROFILE%` | `$HOME` | `$HOME` |
| Cache | `%LOCALAPPDATA%\cache` | `~/.cache` | `~/Library/Caches` |
| Local Data | `%LOCALAPPDATA%` | `~/.local/share` | `~/Library/Application Support` |
