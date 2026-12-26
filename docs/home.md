# Tiny.cpp API Documentation

![C++11](https://img.shields.io/badge/C++-11-blue.svg)
![License](https://img.shields.io/github/license/CatIsNotFound/Tiny.cpp)
![Release](https://img.shields.io/github/release/CatIsNotFound/Tiny.cpp)
![Workflow](https://github.com/CatIsNotFound/Tiny.cpp/workflows/Build/badge.svg)

---

## Table of Contents

1. [Library Overview](#1-library-overview)
2. [Key Features](#2-key-features)
3. [API Documentation](#3-api-documentation)
4. [License](#4-license)

---

## 1. Library Overview

**Tiny.cpp** is an extremely tiny, lightweight, and easy-to-use foundational library. It provides core functionalities including an event system, file operations, system information retrieval, command-line parsing, and Terminal User Interface (TUI). The library is designed with modern C++ and supports Windows and Unix-like systems (Linux, macOS, etc.).

---

## 2. Key Features

- Modular architecture, allowing independent reuse of any module in the `src` directory without any configuration;
- No dependencies on any third-party libraries, using only cross-platform architectural design;
- Simple and easy to use, adopting modern C++ standards (minimum support for C++11 standard)

---

## 3. API Documentation

### 3.1 DateTime Module

Date and time handling utilities.

- [DateTime Module Detailed Documentation](en/DateTime/DateTime.md)

### 3.2 Events Module

Asynchronous event management system.

- [Event Class Detailed Documentation](en/Events/Event.md)

### 3.3 OS Module

Operating system related functions.

- [File Module - File Operations](en/OS/File.md)
- [System Module - System Information](en/OS/System.md)

### 3.4 Net Module

Network communication utilities.

- [Net Module Detailed Documentation](en/Net/Net.md)

### 3.5 CMD Module

- [CommandParser Class Detailed Documentation](en/Parser/CommandParser.md)

### 3.6 INI Module

- [IniParser Class Detailed Documentation](en/Parser/IniParser.md)

### 3.7 TUI Module

Terminal user interface.

- [TUI Module Detailed Documentation](en/TUI/TUI.md)

---

## 4. License

`Tiny.cpp` is licensed under the [MIT License](../LICENSE). You can view detailed information in the `LICENSE` file or any other header or source file.
