# Tiny.cpp

[简体中文](README_zh.md)

![C++11](https://img.shields.io/badge/C++-11-blue.svg)
![License](https://img.shields.io/github/license/CatIsNotFound/Tiny.cpp)
![Release](https://img.shields.io/github/release/CatIsNotFound/Tiny.cpp)
![Workflow](https://github.com/CatIsNotFound/Tiny.cpp/workflows/Build/badge.svg)

An extremely small, lightweight, and easy-to-use foundational library.

## Key Features

- Modular architecture, allowing independent reuse of any module in the `src` directory without any configuration;
- No dependencies on any third-party libraries, using only cross-platform architectural design;
- Simple and easy to use, adopting modern C++ standards (minimum support for C++11 standard)

## Included Modules

| Module            | Path           | Functionality                                                      |
|-------------------|----------------|--------------------------------------------------------------------|
| **TUI**           | `src/TUI`      | Terminal User Interface, providing basic terminal drawing functionality for easier terminal rendering |
| **OS**            | `src/OS`       | Operating System, supporting basic file and path operations as well as viewing system information |
| **Net**           | `src/Net`      | Network communication, providing Socket, Address, hostname resolution, and advanced socket options |
| **DateTime**      | `src/DateTime` | Date and time utilities, supporting construction, formatting, arithmetic, and timestamp conversion |
| **CMD**           | `src/Parser`   | Command parser, providing basic command parameter parsing functionality for easy implementation of command-line tools |
| **INI**           | `src/Parser`   | INI configuration file parser, supporting parsing, manipulating, and serializing INI files |
| **Events**        | `src/Events`   | Event system, providing basic components for easy implementation of timers, asynchronous functions, etc. |

## Quick Start

Please read the [Quick Start](https://tinycpp-en.readthedocs.io/md/quickstart/1_installation.html) guide to get started.

**P.S: To view API documentation, please [click here](docs/home.md).**

## License

`Tiny.cpp` is licensed under the [MIT License](LICENSE). You can view detailed information in the `LICENSE` file or any other header or source file.
