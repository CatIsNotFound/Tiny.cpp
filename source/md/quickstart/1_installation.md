# 快速安装

在这一节中，你将可以了解到 Tiny.cpp 的安装方法以及如何编译并安装库。

## 安装要求

请确保你已经安装了相关的开发套件，检查编译器是否为 64 位。

下表为编译器兼容性支持，以作为参考：

| 编译器 | 最低版本 | 支持状态 |
|--------|----------|----------|
| GCC | 7.0 | 完全支持 |
| Clang | 5.0 | 完全支持 |
| MSVC | 2017 | 完全支持 |
| MinGW-w64 | 12.0 | 完全支持 |

## 下载预编译库

目前支持如下链接，请点击如下任一图标即可跳转至 Release 最新页面。

[![Github](https://img.shields.io/badge/Github-black.svg?logo=github)](https://github.com/CatIsNotFound/Tiny.cpp/releases/latest)
[![Codeberg](https://img.shields.io/badge/Codeberg-blue.svg?logo=codeberg&logoColor=white)](https://codeberg.org/CatIsNotFound/Tiny.cpp/releases/latest)
[![Gitee](https://img.shields.io/badge/Gitee-red.svg?logo=gitee)](https://Gitee.com/CatIsNotFound/Tiny.cpp/releases/latest)
[![Gitea](https://img.shields.io/badge/Gitea-green.svg?logo=gitea&logoColor=white)](https://gitea.com/CatIsNotFound/Tiny.cpp/releases/latest)

**关于下载压缩包**

所有提供的二进制包均使用 CMake 进行配置编译。请根据当前的操作系统环境安装对应的压缩包即可，以下是各个包的描述：

p.s: 其中的 `0.x.x` 为版本号

| 包名 | 操作系统 | 硬件架构 | 使用的编译器 |
|-----|----------|---------|-------------|
|`Tiny_cpp_v0.x.x_MSVC_windows_x86_64.zip`|Windows|x86_64, AMD64| MSVC 编译器（用于 Microsoft Visual Studio 项目中） |
|`Tiny_cpp_v0.x.x_MSVC_windows_arm64.zip`|Windows|ARM64|MSVC 编译器（用于 Microsoft Visual Studio 项目中）|
|`Tiny_cpp_v0.x.x_ucrt64_windows_x86_64.zip`|Windows|x86_64, AMD64|MinGW-w64（GCC）编译器|
|`Tiny_cpp_v0.x.x_clangarm64_windows_arm64.zip`|Windows|ARM64|MinGW-w64（Clang）编译器|
|`Tiny_cpp_v.0.x.x_linux_x86_64.tar.gz`|Linux|x86_64, AMD64|GCC 编译器|
|`Tiny_cpp_v.0.x.x_linux_arm64.tar.gz`|Linux|ARM64|GCC 编译器|
|`Tiny_cpp_v.0.x.x_macos_x86_64.tar.gz`|macOS|Intel (x86_64)|Clang（Apple Clang）编译器|
|`Tiny_cpp_v.0.x.x_macos_arm64.tar.gz`|macOS|ARM64（Apple silicon）|Clang（Apple Clang）编译器|
|`Tiny_cpp_v.0.x.x_freebsd_x86_64.tar.gz`|FreeBSD|x86_64, AMD64|Clang 编译器|
|`Tiny_cpp_v.0.x.x_freebsd_arm64.tar.gz`|FreeBSD|ARM64|Clang 编译器|

:::{warning}
从 0.3.2 版本开始，在 Windows mingw-w64 开发套件下，基于 MSVCRT 运行时库（过时的运行库）已更换为 UCRT64 运行时库以适应现代 C 语言通用标准。

为了确保 Tiny.cpp 库在 Windows 下正常运行，请检查当前 MinGW-w64 的开发套件版本是否为 12.0.0 及以上。

了解更多，请参阅如下文档：
- [MinGW-w64 UCRT 与 MSVCRT 对比 - MinGW-w64 文档说明](https://github.com/mingw-w64/mingw-w64/blob/master/mingw-w64-doc/howto-build/ucrt-vs-msvcrt.txt)。
- [将代码升级到通用 CRT - Microsoft Learn](https://learn.microsoft.com/en-us/cpp/porting/upgrade-your-code-to-the-universal-crt?view=msvc-180)。
:::

没找到想要的二进制包或使用 XMake 管理项目？请通过下载本项目源代码以编译安装。


## 编译并安装


:::{important}

请确保优先安装了以下软件：
 
- [CMake](https://cmake.org/) (跨平台构建工具)
- [XMake](https://xmake.io/) (可选，与 CMake 类似)
- [Git](https://git-scm.com/) (版本控制系统)
- 开发工具（根据不同的操作系统安装对应的开发工具）

:::

你可通过如下渠道以克隆本项目。

[![Github](https://img.shields.io/badge/Github-black.svg?logo=github)](https://github.com/CatIsNotFound/Tiny.cpp)
[![Codeberg](https://img.shields.io/badge/Codeberg-blue.svg?logo=codeberg&logoColor=white)](https://codeberg.org/CatIsNotFound/Tiny.cpp)
[![Gitee](https://img.shields.io/badge/Gitee-red.svg?logo=gitee)](https://gitee.com/CatIsNotFound/Tiny.cpp)
[![Gitea](https://img.shields.io/badge/Gitea-green.svg?logo=gitea&logoColor=white)](https://gitea.com/CatIsNotFound/Tiny.cpp)


:::{note}

如果想使用最新（非稳定）版本，请克隆本库时指定 `beta` 分支。命令大致如下：

```bash
git clone https://example.com/CatIsNotFound/Tiny.cpp.git -b beta
```

:::


### 编译库

Tiny.cpp 库支持使用 CMake 和 XMake 构建项目。具体如下：

#### 配置项目

Tiny.cpp 支持如下特定配置选项，具体如下：

##### 构建选项

| 选项                         | CMake             | XMake          | 默认值 | 备注 |
|------------------------------|-------------------|----------------|--------|-----|
| 构建本地文档                 | `TINY_DOCS`       | `include_docs` | ON     | |
| 构建测试模块                 | `TINY_BUILD_TEST` | `build_test`   | ON     |  |
| 构建示例模块                 | `TINY_BUILD_DEMO` | `build_demo`   | ON     |  |
| 构建全部模块                 | `TINY_BUILD_ALL` | `build_all`    | ON     | 从 `v0.4.0` 版本开始支持 |
| 构建 DateTime 模块             | `TINY_BUILD_DT` | `build_dt` | OFF     | 从 `v0.4.0` 版本开始支持 |
| 构建 Events 模块             | `TINY_BUILD_EV` | `build_ev` | OFF     | 从 `v0.4.0` 版本开始支持 |
| 构建 Net 模块             | `TINY_BUILD_NET` | `build_net` | OFF     | 从 `v0.4.0` 版本开始支持 |
| 构建 OS 模块                 | `TINY_BUILD_OS`   | `build_os`     | OFF     | 从 `v0.4.0` 版本开始支持 |
| 构建 ini 配置文件模块             | `TINY_BUILD_INI` | `build_ini` | OFF     | 从 `v0.4.0` 版本开始支持 |
| 构建命令解析器模块             | `TINY_BUILD_CMD` | `build_cmd` | OFF     | 从 `v0.4.0` 版本开始支持 |
| 构建 TUI 模块                 | `TINY_BUILD_TUI`   | `build_tui`    | OFF     | 从 `v0.4.0` 版本开始支持 |

:::{note}
当启用了 `TINY_BUILD_ALL` 或 `build_all` 选项时，将构建所有模块（除测试模块与示例模块以外）。
:::

##### 测试模块

| 选项                         | CMake             | XMake          | 默认值 |
|------------------------------|-------------------|----------------|--------|
| GTest 导入（仅当构建测试模块时有效）         | `TINY_GTEST_SRC`  | /              | OFF    |

:::{note}
使用 CMake 配置项目，若 `TINY_GTEST_SRC` 选项为 `ON`，将自动在本地系统中搜索 Google test 库；否则将自动通过 CMake 下载 GTest 库。
:::

##### 其它选项

| 选项                         | CMake             | XMake          | 默认值 |
|------------------------------|------------------------------|----------------|--------|
| 导入 GPM 库（仅限 Linux 系统） | `TINY_USE_GPM`    | `use_gpm`      | OFF    |

:::{note}
`TINY_USE_GPM` 选项仅在启用构建 TUI 模块时有效。
:::

#### 编译与安装

:::{note}
在执行命令前，请记得修改以下内容：

- `/path/to/Tiny.cpp` 改为实际所在的目录
- `/path/to/install` 改为自定义安装目录

执行命令后，将在 `/path/to/install` 目录下得到编译后的二进制库。
:::

**CMake**

```bash
cd /path/to/Tiny.cpp
mkdir build
cd build
cmake .. -DCMAKE_INSTALL_PREFIX=/path/to/install -DTINY_BUILD_TEST=OFF
cmake --build . --target install
```

**XMake**

```bash
cd /path/to/Tiny.cpp
xmake f --build_test=n
xmake
xmake package -o /path/to/install
```

## 构建第一个程序

### 新建项目并导入库

**CMake**

若使用 CMake 作为主要的项目管理工具，建议直接采用 CMake 的方式导入库。

:::{note}
**CMake 下使用 `Tiny` 作为项目库名称，而不是 `Tiny.cpp`！**
:::

1. 新建新的项目（假如项目名为 `HelloWorld`），并在项目里新建 `CMakeLists.txt` 和 `main.cpp` 文件。

2. 编辑 `CMakeLists.txt` 文件，并添加如下内容：

:::{note}
这里的 `/path/to/Tiny.cpp` 替换为实际安装位置；`HelloWorld` 也替换为定义的项目名称。
:::

```cmake
cmake_minimum_required(VERSION 3.24)
project(HelloWorld) # TODO 1: ...

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_PREFIX_PATH "/path/to/Tiny.cpp") # TODO 2: ....
find_package(Tiny REQUIRED)

add_executable(${CMAKE_PROJECT_NAME} 
        main.cpp
        # ....
)

target_link_libraries(${CMAKE_PROJECT_NAME} PRIVATE
    Tiny::Tiny
)
```

**XMake**

0. XMake 允许将构建好的包作为本地仓库，以便于后续运用于项目中：

```bash
xmake repo -g -a tiny_repo /path/to/install
```

:::{note}
记得将 `/path/to/install` 替换为实际安装包的绝对路径。
:::

1. 新建新的项目（假如项目名为 `HelloWorld`），并在项目里新建 `xmake.lua` 和 `main.cpp` 文件。

2. 编辑 `xmake.lua` 文件，并添加如下内容：

```lua
add_rules("mode.debug", "mode.release")
set_languages("c++20")
add_requires("tiny.cpp")

target("HelloWorld")
    set_kind("binary")
    add_files("**.cpp")
    add_packages("tiny.cpp")
```

### 编写与构建测试程序

1. 编辑 `main.cpp` 文件：

```cpp
#include <Tiny/TUI/Terminal.hpp>

using ter = Tiny::TUI::Terminal;

int main() {
   ter::printLine("Hello, Tiny.cpp!");
   return 0;
}
```

2. 编译程序并运行

**CMake**

```bash
mkdir build
cd build
cmake ..
cmake --build .
./HelloWorld
```

**XMake**

```bash
xmake
xmake run
```


执行上述指令后，将在终端中输出如下内容：

```
Hello, Tiny.cpp!

```
