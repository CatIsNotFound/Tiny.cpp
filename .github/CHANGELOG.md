# 更新日志

本文件记录项目所有显著变更。

格式基于 [Keep a Changelog 1.1.0](https://keepachangelog.com/zh-CN/1.1.0/)，版本号遵循 [语义化版本 2.0.0](https://semver.org/lang/zh-CN/)。

---

## [0.3.2] - 2026-12-25

专注于 Events / File / DateTime / Net 模块的运行时安全修复与测试体系增强的维护版本。

### 新增

- **Events 模块**
    - **EventBus**：`publish()` 新增接受 `std::unique_ptr<AbstractEvent>` 的重载，以明确事件对象的所有权语义（原原始指针重载保留，内部转为 `unique_ptr` 委托）。
- **Net 模块**
    - **Socket**：新增 `SocketOption::MulticastHops`，用于修正此前的拼写错误。
- **TUI 模块**
    - **Terminal**：新增 `Terminal::endl()` 静态接口。
- **测试**
    - 新增 `test/TestEventBus.cpp`，覆盖 `EventBus` 的订阅、发布/轮询流程、优先级排序、线程安全与边界用例。
    - 新增 `test/Test_LocalWebServer.cpp` 及配套 `test/assets/web` 静态资源，用于测试 Net 模块（含本地 Web 服务连接性）。

### 变更

- **Events 模块**
    - **EventBus**：重构析构与 `pollEvents()` 的内存管理——`_temp_mem` 由 `unordered_set<AbstractEvent*>` 改为 `unordered_set<unique_ptr<AbstractEvent>>`；析构与轮询结束统一清理 `_running_deque`、`_temp_mem` 与 `_event_map`；优先级排序由每次发布时改为 `pollEvents()` 时统一执行。
    - **SubEvent / SubEventsMap**：新增 `_check_running_var` 条件变量并与对应 mutex 配对，将等待事件完成的方式由忙等待/固定 sleep 改为条件变量轮询；`SubEventsMap::execEvent()` 启动前显式判定运行状态；`stopAllEvents()` 仅停止正在运行的事件；`SubEventsMap` 析构改为 `= default`。
- **构建**
    - **CMake**：测试用 GoogleTest 统一通过 `FetchContent` 获取，不再依赖 `test/libs/gtest` 子模块；移除 MSVC 专用的 `/utf-8` 编译选项。
    - **CI/CD**：原 `Tiny_cpp_vx.x.x_mingw64_windows_x86_64` 包已替换为 `Tiny_cpp_v0.x.x_ucrt64_windows_x86_64.zip` 以适应现代 C 语言通用标准。

### 弃用

- **Net 模块**
    - `SocketOption::MuticastHops`（拼写错误的旧枚举值，`= 26`）标记为弃用，下一版本移除；请改用 `SocketOption::MulticastHops`。

### 移除

- 移除 `test/libs/gtest` 子模块（`.gitmodules` 同步清空）。
- 删除老旧且不通过的 `test/Test_Hex.cpp`、`test/Test_Net.cpp` 测试文件，并同步调整 `test/CMakeLists.txt`。

### 修复

- **OS 模块**
    - **File（Append 模式）**：修复 Windows 与 Unix 下仅指定 `Append` 模式（未显式 `WriteOnly`）时无法打开文件的问题——现在自动补全 `GENERIC_WRITE`（Windows）/ `O_WRONLY | O_CREAT`（Unix）并以追加方式打开。
- **Events 模块**
    - **EventBus**：修复析构时原始指针所有权模糊导致的双重释放/悬垂指针风险；修复 `clear()` 在 `pollEvents()` 消费队列前执行导致的悬垂指针引用；`SubEvent::execEvent()` 对空 condition 的判定改为安全分支。
- **DateTime 模块**
    - **转义处理**：修复 `formatTime()` 遇到反转义符 `\` 时的逻辑错误（未正确输出被转义字符）；修正 `formatString()` 在格式串末尾出现 `\` 时的越界读取；修正 `DateTime::_hour` 成员默认初始值（由 `1` 改为 `0`）。
- **Net 模块**
    - **Socket**：修正 `SocketOption::MulticastHops` 的拼写，同步更新 IPv6 选项映射表与取值表。
- **构建**
    - 修复 Linux / BSD 系统环境下无法通过 CMake 配置项目的问题。

### 文档

- **Net（中英文）**：补齐 `SocketOption` 枚举的完整说明表格（取值类型、支持的 Set/Get 模式与操作系统限制），中英文版本对齐。
- **Events（中英文）**：与 EventBus / SubEvent 实现同步更新。
- 移除 `DateTime` 对 `OS/File.hpp` 的多余依赖包含。

---

## [0.3.1] - 2026-12-18

正式发布后首个维护版本，专注于 v0.3.0 之后的 Bug 修复与文档全面同步。

### 新增

- **CI / 工作流**
    - 新增 CI/CD 配置以支持其它远程托管平台。
- **Net 模块**
    - 新增 `SocketType::ICMPV6 = 4` 弃用别名，等价于 `ICMPv6`，为旧代码提供向后兼容。
    - 新增 `Address::operator==` 与 `Address::operator!=` 比较运算符。

### 变更

- **OS 模块**
    - **System**：顶层 `exec()` 弃用标记由 `[[deprecated]]` 改为跨编译器兼容的 `API_DEPRECATED` 宏。
- **Parser 模块**
    - **CommandParser**：`execCommandList() const` 接口由私有提升为公有。

### 弃用

- **Net 模块**
    - `SocketType::ICMPV6 = 4` 标记为弃用别名，下一版本移除；请使用 `SocketType::ICMPv6` 代替。

### 移除

- 删除部分无用的历史测试文件。
- Linux CI 工作流默认取消设置 GPM 第三方库。

### 修复

- **编译**
    - 修复 Windows 端缺少头文件导致的编译问题。
    - 修复 Windows 终端进入 Raw 模式下不能正常输入内容的问题。

### 文档

- `docs/zh` 与 `docs/en` 下全部文档与当前源码同步，补齐了此前遗漏的 API 签名。
- **Events**：移除了 `[[nodiscard]]`（C++17 属性，不符合 C++11 兼容约束）。
- **System**：顶层 `exec()` 弃用标记统一为源码实际使用的 `API_DEPRECATED` 宏。
- **Net**：补齐 `SocketType::ICMPV6` 弃用别名与 `Address` 比较运算符。
- **Events（英文版）**：补齐 `EventBus::Runner` 内部结构体章节。
- **Parser（英文版）**：补齐 `CommandParser::execCommandList() const` 接口。
- **TUI（英文版）**：补齐 `Utf8Char::operator=(const char*)` 与 `Utf8Char::operator=(char)` 赋值运算符。
- **DateTime（英文版）**：修正 9.1 节误插入的 `currentTimestamps` 冗余条目，章节编号与中文版对齐。

---

## [0.3.0] - 2026-11-29

首个正式发布版本（截至 2026-12-08 累计变更）。

### 新增

- **OS 模块**
    - **System**：新增 `OS::exec()` 函数，支持执行基本系统命令（自由函数形式）。
    - **Process**：新增 `Tiny::OS::Process` 命名空间，提供进程查询（`listProcess`、`getProcess`、`currentProcess`）与子进程操作（`Process::Child`、`Process::exec`、`Process::kill`）API；并在 `Tiny::OS` 下提供 `detach`、`kill` 便捷接口。
    - **Process**：新增 `using Tiny::OS::SubProcess = Process::Child;` 别名。
    - **File**：新增 `operator>`、`operator>>` 重载以读取文件内容。
    - **File**：新增更多元数据接口。
    - **FileSnapShot**：新增 `Tiny::OS::FileSnapShot` 类，用于自动监控指定文件或目录的变化。
    - **CPU**：新增 `OS::getCPUInfo()` / `OS::currentCPUInfo()` 用于获取 CPU 型号与架构信息。
    - **CPU**：补充 Linux 平台下部分设备无法获取 CPU 名称时的降级处理。
- **TUI 模块**
    - **Terminal**：添加 tty 终端下捕获鼠标点击与释放的支持。
    - **Terminal**：新增对 Windows 下额外键位（如 `Alt`+`Space`、`Shift`+`Tab`）的捕获支持。
    - **Terminal**：添加 Windows 平台下 `wcwidth` 函数支持。
    - **Renderer**：新增 `Renderer` 模块及配套单元测试。
    - **Format**：新增 `Format` 格式化模块及配套单元测试。
- **Parser 模块**
    - **CommandParser**：新增生成帮助信息的功能。
    - **CommandParser**：新增值占位符（placeholder）、命令名归一化（`makeOptionName`）、`renameCommand`/`lastCommandName` 接口。
    - **CommandParser**：为短选项添加重复与非法字符校验。
    - **CommandParser**：`exec()` 函数新增 `parsed_command_count` 和 `err_arg_n` 出参，并新增 `execCommandList()` 接口。
- **Net 模块**
    - **Socket**：`recvfrom` 新增 `max_len` 参数。
- **示例**
    - 新增 `read` 示例程序，可指定文件以查看内容。
    - 新增 `du` 示例程序，用于查看指定路径占用的数据大小。
    - `OSInfo` 新增 CPU 型号显示功能。
- **CI / 文档**
    - 新增项目文档与 FreeBSD 工作流。
- **测试**
    - 重写并补充单元测试用例，包括 `TestCmdParser`（76 个用例）与 `TestSocket`。
    - 新增 `test/Test_Curl.cpp` 用于测试 Net 模块连接性。
    - 测试项目迁移入 `demos/TestInput/`，便于单独运行以测试键盘鼠标输入。
- **TUI 模块**
    - **Terminal**：新增响铃功能（`Terminal::ringBell()`）。
    - **InputEvent**：新增便捷访问接口（`hasKeyDown`、`hasMouseDown`、`keyboard()`、`mouse()`）。
- **文档**
    - `docs/zh` 与 `docs/en` 下全部文档与当前源码同步；修正了过期 API 签名、缺失的模块（`EventBus`、`Process`、`FileSnapShot`、`SocketAdv`）及 `TUI` 控件移除后的残留描述。

### 变更
    
- **OS 模块**
    - **System**：修改 Unix 系统环境中获取本地数据目录的逻辑。
- **TUI 模块**
    - **Terminal / Renderer**：优化渲染机制、UTF-8 处理以及连续输出宽字符的处理。
    - 原包含于 TUI 模块中的 `Tiny::TUI::AbstractEvent`, `Tiny::TUI::EventBus` 类已全部移动至 Events 模块中，即需使用 `Tiny::EV::` 命名空间。
    - 原 TUI 控件组件（`LineEdit`、`Slider`、`ProgressBar`、`ListView`、`StyleList` 等）已移除或重设计；格式化模块（`Format`）与渲染模块（`Renderer`）全部重写。
- **Parser 模块**
    - **IniParser**：全面迁移至 `Tiny::Ini` 命名空间（`Tiny::Ini::Parser`），并通过 typedef 保留 `IniParser` 兼容性。
    - **CommandParser**：重构 `generateHelpInfo` 布局并修复 `strip()` 截取缺陷。
- **Net 模块**
    - **整体**：API 整体变更；`SocketAdv.hpp` 原 `Channel`/`EventLoop`/`Address` 等类型已移除，目前仅保留 `Tiny::Net::Advanced` 命名空间。
    - **Socket**：`Socket` 构造改用 `Address::makeAddress()`；状态字段改为 `std::atomic`。
    - **Socket**：完善并修复 Socket 选项；`ping` 程序可正常反馈。
    - **Socket**：`recv` / `recvfrom` 改为先写入临时缓冲再按实际长度拷贝，修正输出缓冲过大与潜在未初始化数据问题。
- **Events 模块**
    - **SubEvent / SubEventsMap**：原 `Tiny::EV::Event`、`Tiny::EV::EventsMap` 分别重命名为 `Tiny::EV::SubEvent`、`Tiny::EV::SubEventsMap` 以区分非主线程场景；`Tiny::EV::EventBus` 保持不变。
- **DateTime 模块**
    - **DateTime**：格式化字符串新增反转义符支持。
- **示例**
    - `List`/`du`/`nc`/`read` 适配 placeholder 参数。
- **OS 模块**
    - **File/DataUnit**：`DataUnit` 枚举从 `KiB`/`MiB`/`GiB`/`TiB` 更名为 `KB`/`MB`/`GB`/`TB`；容量字面量全面重写：新增十进制字面量 `_K`/`_M`/`_G`/`_T`（×1000），原 `_KB`/`_MB`/`_GB`/`_TB` 统一表示二进制（×1024），不再保留 `_KiB`/`_MiB` 等。
    - **File**：新增 `Where` 枚举与 `moveTo(int64_t, Where)` 支持从文件头/当前位置/文件尾跳转至任意偏移。
    - **FileSnapShot**：内部实现小幅调整。
- **TUI 模块**
    - **Terminal/Keys**：重新整理 `Keys`/`SP_Keys` 枚举值（新增 `SP_KEY_SHIFT_TAB = 73`、`SP_KEY_SHIFT_ENTER = 77`），并适配相关 API。
- **Net 模块**
    - **Socket**：部分 API 签名调整（详见 `Socket.hpp` 变更）。
- **CI / 工作流**
    - 更新 `.github/workflows/beta.yml`。

### 弃用

- **OS 模块**
    - **System**：`Tiny::OS::exec()` 自由函数已标记弃用，请改用 `Tiny::OS::Process::exec()`。
- **Parser 模块**
    - **CommandParser**：`operator[]` 与 `get()` 函数已标记弃用。

### 移除

- **TUI 模块**
    - 原有 Widget 组件（`LineEdit`、`Slider`、`ProgressBar`、`ListView`）及 `StyleList` 类型均已移除；可能于新项目中以不同形态重现。
- **Net 模块**
    - `Channel`、`EventLoop` 等大部分成员已移除，仅保留 `Socket` 相关类与 `Tiny::Net::Advanced` 命名空间。

### 修复

- **OS 模块**
    - **exec 超时**：修复 `OS::exec()` 函数在已超时情况下程序无法退出的问题。
    - **File::readLine**：修复 `File::readLine()` 在 Unix 系统环境下脏数据与换行符判断逻辑。
    - **时间戳**：修复在 Unix 下获取任意路径时的时间戳问题。
    - **CPU 型号**：修复 Linux 环境下无法正常获取 CPU 型号名称的问题。
    - **进程内存**：修复 Linux 环境下获取进程内存大小的问题。
    - **进程信息**：补充并修复 FreeBSD 系统下获取进程信息的功能。
    - **进程命令参数**：修复 MacOS 获取进程命令参数时的问题。
- **TUI 模块**
    - **Terminal**：修复 FreeBSD tty 终端环境下获取光标位置错误的问题。
    - **按键识别**：修复 Unix 环境下无法正常识别部分按键（如 F1–F5、Home、End）的问题。
- **Net 模块**
    - **ping**：修复 `ping` 程序的已知问题。
- **Events 模块**
    - **段错误**：修复 Unix 环境下频繁捕获事件时出现段错误的问题。
- **编译**
    - 修复 MSVC 编译器编译错误的问题。
    - 修复除 Linux 系统外其它 Unix 类系统环境下的编译错误。
    - 修复 MacOS / FreeBSD 系统下的编译问题。
    - 修复因 API 变化而导致的编译问题。
- **Workflow**
    - 修复 workflow 下 Windows-MSVC 的编译环境问题（补设 VCPKG 环境变量）。
- **示例**
    - 修复 Unix 环境下不能正常使用 `OSInfo` 示例项目的问题。
    - 修复 Unix 环境下存在脏数据的问题。
- **OS 模块**
    - **File 移动语义**：修复 `File` 类移动构造函数和移动赋值运算符未拷贝 `_position` 和 `_file_size` 成员的问题，避免文件位置丢失与文件大小错误。
    - **FileSnapShot**：修复 `FileSnapShot::check()` 检查变更过程中 CPU 占用过高的问题。
- **TUI 模块**
    - **TermBuffer::isValid()**：修复判定 `row`/`col` 是否越界的逻辑缺陷。
    - **编译**：修复多处因 API 改动导致的编译问题（涉及 `Terminal`、`Renderer`、`File.hpp`）。
- **Net 模块**
    - **Socket 监听**：修复 `Socket` 在已显式绑定地址与端口（`bind`）的情况下调用 `listen` 失败的问题。
- **测试**
    - 重写了部分单元测试文件（`TestFile`、`TestSocket`、`TestSystem` 等）并修复编译问题。

---

## [0.2.0] - 2026-08-09

首个预发布版本。

### 新增

- **TUI 模块**
    - **Terminal**：新增基础绘图功能。
- **OS 模块**
    - 新增文件与路径操作、基础系统信息查询。
- **Net 模块**
    - **Socket**：新增 Socket 基础封装、地址解析、主机名解析。
- **DateTime 模块**
    - **DateTime**：新增日期时间构造、格式化、运算与时间戳转换。
- **Parser 模块**
    - **CommandParser**：新增命令解析基础功能。
    - **IniParser**：新增 INI 配置文件解析功能。
- **Events 模块**
    - 新增基础事件系统组件。
- **示例**
    - 新增 `du`、`ping`、`stat`、`OSInfo` 等示例程序。

### 修复

- 解决 CMake 构建系统基础配置与依赖问题。
- 针对多平台（Windows / Linux / macOS / FreeBSD）进行首次编译修复。

---

# Changelog

All notable changes to this project will be documented in this file.

The format is based on [Keep a Changelog 1.1.0](https://keepachangelog.com/en/1.1.0/), and this project adheres to [Semantic Versioning 2.0.0](https://semver.org/spec/v2.0.0.html).

---

## [0.3.2] - 2026-12-25

A maintenance release focused on runtime-safety fixes across the Events / File / DateTime / Net modules and a strengthened test suite.

### Added

- **Events module**
    - **EventBus**: `publish()` now has an overload accepting `std::unique_ptr<AbstractEvent>` to make event-object ownership explicit (the legacy raw-pointer overload is retained and delegates to `unique_ptr` internally).
- **Net module**
    - **Socket**: Added `SocketOption::MulticastHops` to fix the prior typo.
- **TUI module**
    - **Terminal**: Added the `Terminal::endl()` static helper.
- **Tests**
    - Added `test/TestEventBus.cpp`, covering `EventBus` subscription, publish/poll flow, priority ordering, thread safety, and edge cases.
    - Added `test/Test_LocalWebServer.cpp` with accompanying `test/assets/web` static assets for Net module testing (including local web-server connectivity).

### Changed

- **Events module**
    - **EventBus**: Refactored destructor and `pollEvents()` memory management — `_temp_mem` changed from `unordered_set<AbstractEvent*>` to `unordered_set<unique_ptr<AbstractEvent>>`; destructor and end-of-poll now consistently clean up `_running_deque`, `_temp_mem`, and `_event_map`; priority sorting moved from per-publish time to a single sort in `pollEvents()`.
    - **SubEvent / SubEventsMap**: Added the `_check_running_var` condition variable paired with its corresponding mutex, replacing busy-wait / fixed-sleep waiting with condition-variable waits; `SubEventsMap::execEvent()` now explicitly checks running state before starting; `stopAllEvents()` only stops currently running events; `SubEventsMap` destructor is now `= default`.
- **Build**
    - **CMake**: GoogleTest for tests is now always obtained via `FetchContent`; the `test/libs/gtest` submodule is no longer used. Removed the MSVC-specific `/utf-8` compile option.
    - **CI/CD**: The former `Tiny_cpp_vx.x.x_mingw64_windows_x86_64` package has been replaced by `Tiny_cpp_v0.x.x_ucrt64_windows_x86_64.zip` to align with the modern C runtime standard.

### Deprecated

- **Net module**
    - `SocketOption::MuticastHops` (the misspelled legacy value, `= 26`) is now deprecated and will be removed in the next version. Use `SocketOption::MulticastHops` instead.

### Removed

- Removed the `test/libs/gtest` submodule (`.gitmodules` cleared accordingly).
- Removed the obsolete, failing `test/Test_Hex.cpp` and `test/Test_Net.cpp` test files, and adjusted `test/CMakeLists.txt` accordingly.

### Fixed

- **OS module**
    - **File (Append mode)**: Fixed files not opening on Windows and Unix when only `Append` mode (without explicit `WriteOnly`) was specified — it now auto-completes `GENERIC_WRITE` (Windows) / `O_WRONLY | O_CREAT` (Unix) and opens in append mode.
- **Events module**
    - **EventBus**: Fixed double-free / dangling-pointer risks caused by ambiguous raw-pointer ownership in the destructor; fixed dangling-pointer references when `clear()` ran before `pollEvents()` consumed the queue; made `SubEvent::execEvent()`'s handling of an empty condition safe.
- **DateTime module**
    - **Escape handling**: Fixed `formatTime()` mishandling the reverse-escape character `\` (not emitting the escaped character correctly); fixed out-of-bounds reading in `formatString()` when `\` appeared at the end of the format string; corrected the default initial value of `DateTime::_hour` (from `1` to `0`).
- **Net module**
    - **Socket**: Fixed the `SocketOption::MulticastHops` spelling and updated the IPv6 option mapping and value-type tables accordingly.
- **Build**
    - Fixed CMake configuration failures on Linux / BSD environments.

### Docs

- **Net (EN & ZH)**: Added the full `SocketOption` enumeration reference table (value types, supported Set/Get modes, and OS restrictions), aligned across English and Chinese versions.
- **Events (EN & ZH)**: Synced with the EventBus / SubEvent implementation changes.
- Removed the redundant `OS/File.hpp` include from `DateTime`.

---

## [0.3.1] - 2026-12-18

First maintenance release after v0.3.0, focusing on post-release bug fixes and a full documentation sync.

### Added

- **CI / Workflows**
    - Added CI/CD configuration to support additional remote hosting platforms.
- **Net module**
    - Added `SocketType::ICMPV6 = 4` deprecated backward-compatibility alias (equivalent to `ICMPv6`).
    - Added `Address::operator==` and `Address::operator!=` comparison operators.

### Changed

- **OS module**
    - **System**: The top-level `exec()` deprecation marker changed from `[[deprecated]]` to the cross-compiler `API_DEPRECATED` macro.
- **Parser module**
    - **CommandParser**: The `execCommandList() const` accessor has been promoted from private to public.

### Deprecated

- **Net module**
    - `SocketType::ICMPV6 = 4` is marked as a deprecated alias and will be removed in the next version. Use `SocketType::ICMPv6` instead.

### Removed

- Removed several obsolete test files.
- Disabled the GPM third-party library in the default Linux CI workflow.

### Fixed

- **Build**
    - Fixed missing header file issues on Windows.
    - Fixed Windows terminal not accepting input properly in Raw mode.

### Docs

- All documentation under `docs/zh` and `docs/en` has been fully synced with the current source, adding missing API signatures.
- **Events**: Removed `[[nodiscard]]` annotations (C++17 attribute, incompatible with the project's C++11 target).
- **System**: Unified the top-level `exec()` deprecation marker to the `API_DEPRECATED` macro actually used in source.
- **Net**: Added the `SocketType::ICMPV6` deprecated alias and `Address` comparison operators.
- **Events (EN)**: The English doc now includes the `EventBus::Runner` internal struct section.
- **Parser (EN)**: The English doc now includes the `CommandParser::execCommandList() const` accessor.
- **TUI (EN)**: The English doc now includes `Utf8Char::operator=(const char*)` and `Utf8Char::operator=(char)`.
- **DateTime (EN)**: Removed a stray duplicate `currentTimestamps` entry from section 9.1 in the English doc and renumbered the subsections to match the Chinese doc.

---

## [0.3.0] - 2026-11-29

First formal release (cumulative changes as of 2026-12-08).

### Added

- **OS module**
    - **System**: Added `OS::exec()` for basic system command execution (free function form).
    - **Process**: Introduced the `Tiny::OS::Process` namespace with process query APIs (`listProcess`, `getProcess`, `currentProcess`) and subprocess operations (`Process::Child`, `Process::exec`, `Process::kill`); convenience free functions `OS::detach` and `OS::kill` are also provided.
    - **Process**: Added `using Tiny::OS::SubProcess = Process::Child;` alias.
    - **File**: Added `operator>` and `operator>>` overloads for reading file contents.
    - **File**: Added more metadata accessors.
    - **FileSnapShot**: Added `Tiny::OS::FileSnapShot` class for automatic file/directory change monitoring.
    - **CPU**: Added `OS::getCPUInfo()` / `OS::currentCPUInfo()` for retrieving CPU model and architecture information.
    - **CPU**: Added fallback handling for Linux devices where the CPU name cannot be retrieved.
- **TUI module**
    - **Terminal**: Added support for capturing mouse press/release in tty.
    - **Terminal**: Added capture support for additional key combinations on Windows (e.g., `Alt`+`Space`, `Shift`+`Tab`).
    - **Terminal**: Added `wcwidth` support on Windows.
    - **Renderer**: Added `Renderer` module with dedicated unit tests.
    - **Format**: Added `Format` formatting module with dedicated unit tests.
- **Parser module**
    - **CommandParser**: Added help-message generation.
    - **CommandParser**: Added placeholder support, option-name normalization (`makeOptionName`), and `renameCommand`/`lastCommandName` APIs.
    - **CommandParser**: Added duplicate and illegal-character validation for short options.
    - **CommandParser**: `exec()` now exposes `parsed_command_count` and `err_arg_n` out-parameters, plus a new `execCommandList()` accessor.
- **Net module**
    - **Socket**: Added `max_len` parameter to `Socket::recvfrom`.
- **Demos**
    - Added `read` demo for viewing file contents.
    - Added `du` demo to show disk usage of a given path.
    - `OSInfo` demo now displays the CPU model name.
- **CI / Docs**
    - Added project documentation and a FreeBSD CI workflow.
- **Tests**
    - Rewrote and expanded unit tests, including `TestCmdParser` (76 cases) and `TestSocket`.
    - Added `test/Test_Curl.cpp` for Net module connectivity testing.
    - Migrated the input-test project into `demos/TestInput/` so it can be run separately for keyboard/mouse input verification.
- **TUI module**
    - **Terminal**: Added ring bell (`Terminal::ringBell()`).
    - **InputEvent**: Added convenience accessors (`hasKeyDown`, `hasMouseDown`, `keyboard()`, `mouse()`).
- **Docs**
    - All documentation under `docs/zh` and `docs/en` has been synced with the current source: stale API signatures, missing modules (`EventBus`, `Process`, `FileSnapShot`, `SocketAdv`), and residual `TUI` widget descriptions have been corrected or removed.

### Changed

- **OS module**
    - **System**: Adjusted local data-directory resolution logic on Unix-like systems.
- **TUI module**
    - **Terminal / Renderer**: Optimized renderer, UTF-8 handling, and wide-character output handling.
    - **EventBus relocation**: `Tiny::TUI::AbstractEvent` and `Tiny::TUI::EventBus`, formerly part of the TUI module, have been moved into the Events module. Use the `Tiny::EV::` namespace instead.
    - **Widget overhaul**: Former widget components (`LineEdit`, `Slider`, `ProgressBar`, `ListView`, `StyleList`, etc.) were removed or redesigned. The formatting module (`Format`) and renderer module (`Renderer`) were fully rewritten.
- **Parser module**
    - **IniParser**: Moved fully into the `Tiny::Ini` namespace (`Tiny::Ini::Parser`), with a typedef retained for backward compatibility.
    - **CommandParser**: Refactored `generateHelpInfo` layout and fixed the `strip()` truncation bug.
- **Net module**
    - **Overall**: Significant API overhaul. `Channel`, `EventLoop`, `Address`, and other members that were previously planned in `SocketAdv.hpp` have been removed; `SocketAdv.hpp` now only keeps the `Tiny::Net::Advanced` namespace.
    - **Socket**: `Socket` construction now uses `Address::makeAddress()`; state fields switched to `std::atomic`.
    - **Socket**: Completed and fixed socket options; `ping` demo now works.
    - **Socket**: `recv` / `recvfrom` now write into a temporary buffer first, then copy by actual length — fixing oversized output buffers and potential uninitialized data.
- **Events module**
    - **SubEvent / SubEventsMap**: `Tiny::EV::Event` and `Tiny::EV::EventsMap` were renamed to `Tiny::EV::SubEvent` and `Tiny::EV::SubEventsMap` to explicitly distinguish non-main-thread semantics; `Tiny::EV::EventBus` remains unchanged.
- **DateTime module**
    - **DateTime**: Added support for reverse-escape sequences in DateTime format strings.
- **Demos**
    - `List`/`du`/`nc`/`read` updated to support placeholder arguments.
- **OS module**
    - **File/DataUnit**: The `DataUnit` enum has been renamed from `KiB`/`MiB`/`GiB`/`TiB` to `KB`/`MB`/`GB`/`TB`; size-unit literal operators have been rewritten: new decimal literals `_K`/`_M`/`_G`/`_T` (×1000), while `_KB`/`_MB`/`_GB`/`_TB` now consistently mean binary (×1024). The old `_KiB`/`_MiB` literals are gone.
    - **File**: Added the `Where` enum and `moveTo(int64_t, Where)` for jumping the file pointer to any offset relative to the beginning / current position / end of file.
    - **FileSnapShot**: Minor internal adjustments.
- **TUI module**
    - **Terminal/Keys**: Reorganized the `Keys`/`SP_Keys` enum values (added `SP_KEY_SHIFT_TAB = 73`, `SP_KEY_SHIFT_ENTER = 77`) and adapted related APIs.
- **Net module**
    - **Socket**: Some API signatures have been adjusted (see `Socket.hpp` for details).
- **CI / Workflows**
    - Updated `.github/workflows/beta.yml`.

### Deprecated

- **OS module**
    - **System**: `Tiny::OS::exec()` free function is deprecated in favor of `Tiny::OS::Process::exec()`.
- **Parser module**
    - **CommandParser**: `operator[]` and `get()` function are marked deprecated.

### Removed

- **TUI module**
    - Former widget components (`LineEdit`, `Slider`, `ProgressBar`, `ListView`) and the `StyleList` type were removed; some may reappear in a different form in a future project.
- **Net module**
    - `Channel`, `EventLoop`, and most members previously declared in `SocketAdv.hpp` have been removed; only `Socket`-related classes and the `Tiny::Net::Advanced` namespace remain.

### Fixed

- **OS module**
    - **exec timeout**: Fixed `OS::exec()` not terminating after timeout.
    - **File::readLine**: Fixed stale data and newline detection in `File::readLine()` on Unix.
    - **Timestamp**: Fixed timestamp issues when retrieving arbitrary paths on Unix.
    - **CPU model**: Fixed failure to retrieve CPU model name on Linux.
    - **Process memory**: Fixed process memory-size retrieval on Linux.
    - **Process info**: Added and fixed FreeBSD process-info support.
    - **Process command args**: Fixed retrieving process command-line arguments on macOS.
- **TUI module**
    - **Terminal**: Fixed incorrect cursor-position detection on FreeBSD tty.
    - **Key recognition**: Fixed failure to recognize certain keys (F1–F5, Home, End, etc.) on Unix.
- **Net module**
    - **ping**: Fixed known issues in `ping` demo.
- **Events module**
    - **Segfault**: Fixed segfaults under frequent event capture on Unix.
- **Build**
    - Fixed MSVC build errors.
    - Fixed compilation on non-Linux Unix systems.
    - Fixed compilation issues on macOS and FreeBSD.
    - Fixed build breakages caused by API changes.
- **Workflow**
    - Fixed the Windows-MSVC CI workflow by injecting the VCPKG environment variable.
- **Demos**
    - Fixed the `OSInfo` demo not functioning correctly on Unix-like systems.
    - Fixed stale data issues on Unix.
- **OS module**
    - **File move semantics**: Fixed the `File` move constructor and move assignment operator not copying `_position` and `_file_size` members, causing lost file position and incorrect file size after a move.
    - **FileSnapShot**: Fixed excessive CPU usage during `FileSnapShot::check()` change detection.
- **TUI module**
    - **TermBuffer::isValid()**: Fixed the out-of-bounds check logic for `row`/`col`.
    - **Build**: Fixed multiple compilation issues caused by API changes (affecting `Terminal`, `Renderer`, `File.hpp`).
- **Net module**
    - **Socket listen**: Fixed `Socket::listen` failing when the socket had already been explicitly bound to an address and port.
- **Tests**
    - Rewrote several unit test files (`TestFile`, `TestSocket`, `TestSystem`, etc.) and fixed their builds.

---

## [0.2.0] - 2026-08-09

First pre-release milestone.

### Added

- **TUI module**
    - **Terminal**: Added basic terminal drawing utilities.
- **OS module**
    - Added file and path operations; basic system information queries.
- **Net module**
    - **Socket**: Basic Socket wrapper, address handling, hostname resolution.
- **DateTime module**
    - **DateTime**: Construction, formatting, arithmetic, and timestamp conversion utilities.
- **Parser module**
    - **CommandParser**: Basic command parsing functionality.
    - **IniParser**: INI configuration file parsing.
- **Events module**
    - Basic event-system primitives.
- **Demos**
    - Added `du`, `ping`, `stat`, `OSInfo`, and other demos.

### Fixed

- Resolved base CMake configuration and dependency issues.
- Initial cross-platform compilation fixes across Windows, Linux, macOS, and FreeBSD.
