# Tiny.cpp

![C++11](https://img.shields.io/badge/C++-11-blue.svg)
![License](https://img.shields.io/github/license/CatIsNotFound/Tiny.cpp)
![Release](https://img.shields.io/github/release/CatIsNotFound/Tiny.cpp)
![Workflow](https://github.com/CatIsNotFound/Tiny.cpp/workflows/Build/badge.svg)

一个极度微小、极度轻量、简单易用的基础库。

## 主要特点

- 模块化架构，可复用 `src` 目录下的任一模块目录，无需额外繁杂配置；
- 不强制依赖任何第三方库，仅使用跨平台架构设计；
- 简单易用，采用现代 C++ 标准（最低支持 C++11 标准）

## 包含模块

| 模块                | 路径             | 功能                            |
|-------------------|----------------|-------------------------------|
| **TUI**           | `src/TUI`      | 终端用户界面，提供了基本的终端绘制功能，可更方便的渲染终端 |
| **OS**            | `src/OS`       | 操作系统，支持文件、路径的基本操作以及查看系统信息等基本功能 |
| **Net**           | `src/Net`      | 网络通信，提供 Socket、地址解析、主机名解析和高级套接字选项 |
| **DateTime**      | `src/DateTime` | 日期时间，支持获取系统日期时间、时间戳计算等基本功能    |
| **CMD** | `src/Parser`   | 命令解析器，提供基本的命令参数解析功能，可便于实现基本的命令行工具 |
| **INI**     | `src/Parser`   | INI 配置文件解析器，支持解析、操作和序列化 INI 文件 |
| **Events**        | `src/Events`   | 事件系统，提供基本的组件，可方便实现定时器、异步等功能   |

## 快速开始

请阅读[快速开始](https://tinycpp-zh.readthedocs.io/md/quickstart/1_installation.html)文档以进行实践。

**P.S: 要查看 API 相关文档，请[点击这里](docs/home_zh.md)。**

## 许可证说明

`Tiny.cpp` 采用 [MIT 许可证](LICENSE) 许可协议，您可以在 `LICENSE` 文件或其它任一头文件或源文件中查看详细信息。
