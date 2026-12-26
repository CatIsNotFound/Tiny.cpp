# Tiny.cpp API 手册

![C++11](https://img.shields.io/badge/C++-11-blue.svg)
![License](https://img.shields.io/github/license/CatIsNotFound/Tiny.cpp)
![Release](https://img.shields.io/github/release/CatIsNotFound/Tiny.cpp)
![Workflow](https://github.com/CatIsNotFound/Tiny.cpp/workflows/Build/badge.svg)

---

## 目录

1. [库简介](#1-库简介)
2. [主要特点](#2-主要特点)
3. [API 文档](#7-api-文档)
9. [许可证说明](#9-许可证说明)

---

## 1. 库简介

**Tiny.cpp** 是一个极度微小、极度轻量、简单易用的基础库。提供事件系统、文件操作、系统信息获取、命令行解析和终端用户界面（TUI）等核心功能。该库采用现代 C++ 设计，支持 Windows 和 Unix-like 系统（Linux、macOS 等）。

---

## 2. 主要特点

- 模块化架构，可复用 `src` 目录下的任一模块目录，无需额外繁杂配置；
- 不强制依赖任何第三方库，仅使用跨平台架构设计；
- 简单易用，采用现代 C++ 标准（最低支持 C++11 标准）

---

## 3. API 文档

### 3.1 DateTime 模块

日期时间处理工具。

- [DateTime 模块详细文档](zh/DateTime/DateTime.md)

### 3.2 Events 模块

异步事件管理系统。

- [Event 类详细文档](zh/Events/Event.md)

### 3.3 OS 模块

操作系统相关功能。

- [File 模块 - 文件操作](zh/OS/File.md)
- [System 模块 - 系统信息](zh/OS/System.md)

### 3.4 Net 模块

网络通信工具。

- [Net 模块详细文档](zh/Net/Net.md)

### 3.5 CMD 模块

- [CommandParser 类详细文档](zh/Parser/CommandParser.md)


### 3.6 INI 模块

- [IniParser 类详细文档](zh/Parser/IniParser.md)

### 3.7 TUI 模块

终端用户界面。

- [TUI 模块详细文档](zh/TUI/TUI.md)

---

## 4. 许可证说明

`Tiny.cpp` 采用 [MIT 许可证](../LICENSE) 许可协议，您可以在 `LICENSE` 文件或其它任一头文件或源文件中查看详细信息。


