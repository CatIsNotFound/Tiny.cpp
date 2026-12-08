# Module Integration Guide

This project can be configured via CMake or XMake. Alternatively, you may directly copy any subdirectory under the `src` directory into your own project.

## Static Library Linkage List

Some modules require additional static libraries to be linked during compilation. See the table below for details:

| Module (Corresponding Directory) | Windows                                           | Unix (Linux/MacOS)                                              |
|----------------------------------|---------------------------------------------------|-----------------------------------------------------------------|
| `DateTime`                       | None                                              | None                                                            |
| `Event`                          | None                                              | `pthread` (Manual linkage required on BSD systems such as FreeBSD) |
| `Net`                            | `ws2_32`                                          | None                                                            |
| `OS`                             | `pdh` + `advapi32`                                | `pthread` (Manual linkage required on BSD systems such as FreeBSD) |
| `Parser`                         | None                                              | None                                                            |
| `TUI`                            | None                                              | None                                                            |

---

## Example: How to Compile Manually Imported Modules

Suppose your project imports the `OS` and `TUI` modules. The source directory layout **must** match the original:

```
/path/to/MyProject
├─ Tiny.hpp                       ← Aggregate header (optional)
├─ Tiny.cpp                       ← Aggregate source (optional)
├─ OS
│   ├─ File.hpp
│   ├─ File.cpp
│   ├─ System.hpp
│   └─ System.cpp
├─ TUI
│   ├─ Terminal.hpp
│   ├─ Terminal.cpp
│   ├─ Format.hpp                 ← Internal formatter (included by Terminal.hpp)
│   ├─ Renderer.hpp               ← TermBuffer class
│   ├─ Renderer.cpp
│   └─ win
│       ├─ wcwidth.c
│       └─ wcwidth.h
└─ main.cpp
```

> **Important**: The old guide referenced files that do **not** exist:
>
> | Removed (non-existent) | Added (actual files) |
> |------------------------|----------------------|
> | `TUI/TUI.hpp`          | `TUI/Terminal.hpp`, `TUI/Format.hpp`, `TUI/Renderer.hpp` |
> | `TUI/TUI.cpp`          | `TUI/Terminal.cpp`, `TUI/Renderer.cpp` |
> | `TUI/Terminal_Int.hpp` | (internal, not distributed) |

---

### GCC / Clang / MinGW

Taking `g++` as an example. Build the TUI helper `.c` file first, then compile all `.cpp` sources together.

```bash
gcc TUI/win/wcwidth.c -o TUI/win/wcwidth.o
g++ main.cpp \
    OS/File.cpp OS/System.cpp \
    TUI/Terminal.cpp TUI/Renderer.cpp TUI/win/wcwidth.o \
    -o main
```

> [!note]
> >
> > The Clang compiler works in a similar way — replace `gcc` with `clang` and `g++` with `clang++`.
>
> When compiling with **MinGW**, you must append both `-lpdh` **and** `-ladvapi32` to the link command because the `OS` module now uses both the PDH and AdvAPI APIs:
>
> ```bash
> g++ main.cpp OS/File.cpp OS/System.cpp TUI/Terminal.cpp TUI/Renderer.cpp TUI/win/wcwidth.o -o main -lpdh -ladvapi32 -lws2_32
> ```

---

### MSVC

First, compile each `.cpp` and the `wcwidth.c` helper to object files (only needed for the first build, or after clean):

```powershell
cl /EHsc /W3 /std:c++11 /c OS\File.cpp
cl /EHsc /W3 /std:c++11 /c OS\System.cpp
cl /EHsc /W3 /std:c++11 /c TUI\Terminal.cpp
cl /EHsc /W3 /std:c++11 /c TUI\Renderer.cpp
cl /c TUI\win\wcwidth.c
```

Then build your own `main.cpp` and link everything together:

```powershell
cl /EHsc /W3 /std:c++11 /c main.cpp
link main.obj OS\File.obj OS\System.obj TUI\Terminal.obj TUI\Renderer.obj TUI\win\wcwidth.obj pdh.lib advapi32.lib ws2_32.lib /out:app.exe
```

> [!note]
> >
> > The `OS` module requires linking **both** `pdh.lib` and `advapi32.lib`. If you also use `Net`, add `ws2_32.lib`.
