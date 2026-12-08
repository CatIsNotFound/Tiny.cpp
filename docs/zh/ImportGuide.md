# 导入模块指南

本项目不仅可以通过 CMake、XMake 方式来配置项目，你仍可以直接复制 `src` 目录下的任一目录到你的项目之中。

## 完整源码目录结构

```
src/
├── DateTime/
│   ├── DateTime.cpp
│   └── DateTime.hpp
├── Events/
│   ├── Events.cpp
│   └── Events.hpp
├── Net/
│   ├── Socket.cpp
│   ├── Socket.hpp
│   └── SocketAdv.hpp          ← 高级扩展头文件
├── OS/
│   ├── File.cpp
│   ├── File.hpp
│   ├── System.cpp
│   └── System.hpp
├── Parser/
│   ├── CommandParser.cpp
│   ├── CommandParser.hpp
│   ├── IniParser.cpp
│   └── IniParser.hpp
├── TUI/
│   ├── Format.hpp              ← 格式定义头文件
│   ├── Renderer.cpp            ← 渲染器实现
│   ├── Renderer.hpp            ← 渲染器头文件
│   ├── Terminal.cpp
│   ├── Terminal.hpp
│   └── win/
│       ├── wcwidth.c
│       └── wcwidth.h
├── Tiny.cpp                    ← 全模块聚合源文件
├── Tiny.hpp                    ← 全模块聚合头文件
└── README.txt
```

### 关于 Tiny.hpp / Tiny.cpp

`src/` 根目录下的 `Tiny.hpp` 和 `Tiny.cpp` 是全模块聚合文件：

- **`Tiny.hpp`**：通过 `#include` 将所有模块的头文件聚合在一起。如果你只使用 CMake/XMake 方式构建，可以直接 `#include "Tiny.hpp"` 引入全部模块。
- **`Tiny.cpp`**：包含所有模块的 `.cpp` 实现。如果你将整个 `src/` 目录复制到项目中，可以直接编译 `Tiny.cpp` 而无需逐个编译各模块的源文件。

## 静态库链接列表

对于部分模块，你仍需在编译时添加静态库的链接才能使用，详细信息见下表：

| 模块（对应目录） | Windows                | Unix (Linux/MacOS)                               |
| ---------------- | ---------------------- | ------------------------------------------------ |
| `DateTime`       | 无                     | 无                                               |
| `Events`         | 无                     | `pthread`（FreeBSD 等 BSD 类系统下必需手动链接） |
| `Net`            | `ws2_32`               | 无                                               |
| `OS`             | `pdh` + `advapi32`     | `pthread`（FreeBSD 等 BSD 类系统下必需手动链接） |
| `Parser`         | 无                     | 无                                               |
| `TUI`            | 无                     | 无                                               |

> [!note]
>
> **OS 模块在 Windows 下需要两个库**：`pdh.lib`（来自 `System.cpp`，用于性能计数器）和 `advapi32.lib`（来自 `File.cpp`，用于高级 Windows API）。

## 示例：如何编译手动导入的模块

假设你的项目导入了 `OS` 和 `TUI` 模块，目录结构如下：

```
/path/to/MyProject
├─ OS
│   ├─ File.cpp
│   ├─ File.hpp
│   ├─ System.cpp
│   └─ System.hpp
├─ TUI
│   ├─ Format.hpp
│   ├─ Renderer.cpp
│   ├─ Renderer.hpp
│   ├─ Terminal.cpp
│   ├─ Terminal.hpp
│   └─ win
│       ├─ wcwidth.c
│       └─ wcwidth.h
└─ main.cpp
```

根据不同的编译器，你需要进行如下操作：

**GCC / Clang / MinGW**

以使用 `g++` 编译器为例，要编译示例中的项目，需要执行如下：

```bash
gcc TUI/win/wcwidth.c -o TUI/win/wcwidth.o
g++ main.cpp TUI/Terminal.cpp TUI/Renderer.cpp TUI/win/wcwidth.o OS/File.cpp OS/System.cpp -o main
```

> [!note]
>
> Clang 编译器也是类似如上那样执行，但请记得将 `gcc` 替换为 `clang`，`g++` 替换为 `clang++` 后再执行。
>
> 若使用 MinGW 进行编译，需要在使用 `g++` 编译时额外在尾部添加 `-lpdh -ladvapi32` 才能正确链接！

**MSVC**

首先，将导入的模块进行一一构建（仅需第一次构建时执行）

```powershell
cl /EHsc /W3 /std:c++11 /c OS\File.cpp
cl /EHsc /W3 /std:c++11 /c OS\System.cpp
cl /EHsc /W3 /std:c++11 /c TUI\Terminal.cpp
cl /EHsc /W3 /std:c++11 /c TUI\Renderer.cpp
cl /c TUI\win\wcwidth.c
```

后续每次构建项目，只需执行如下命令即可：

```powershell
cl /EHsc /W3 /std:c++11 /c main.cpp
link main.obj OS\File.obj OS\System.obj TUI\Terminal.obj TUI\Renderer.obj TUI\win\wcwidth.obj pdh.lib advapi32.lib /out:app.exe
```

> [!note]
>
> 其中，OS 模块在 Windows 下需要同时链接 `pdh.lib` 和 `advapi32.lib` 才能正确执行。

## 进阶：使用 Tiny.cpp 聚合编译

如果你复制了整个 `src/` 目录，最简单的方式是直接编译 `Tiny.cpp`：

```bash
# GCC / Clang
g++ main.cpp Tiny.cpp -o main

# MinGW
g++ main.cpp Tiny.cpp -o main -lpdh -ladvapi32 -lws2_32 -lpthread

# MSVC
cl /EHsc /W3 /std:c++11 /c main.cpp
cl /EHsc /W3 /std:c++11 /c Tiny.cpp
link main.obj Tiny.obj pdh.lib advapi32.lib ws2_32.lib /out:app.exe
```

记得根据你实际使用的模块添加相应的链接库。
