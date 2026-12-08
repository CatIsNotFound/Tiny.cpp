# OS::System Module

Namespace: `Tiny::OS`

---

## Table of Contents

1. [Module Overview](#1-module-overview)
2. [Header File](#2-header-file)
3. [Global Constants](#3-global-constants)
4. [Data Structures](#4-data-structures)
5. [System Information Functions](#5-system-information-functions)
6. [Process Submodule](#6-process-submodule)
7. [FileSystem Class](#7-filesystem-class)
8. [FileSnapShot Class](#8-filesnapshot-class)
9. [Usage Examples](#9-usage-examples)
10. [Notes](#10-notes)

---

## 1. Module Overview

The `OS::System` module provides system information retrieval, process management, file system operations, and change detection functionality:

- **System Information**: CPU, memory, disk, host information retrieval
- **Process Submodule**: Enumerate, query, spawn, and terminate processes
- **File System**: Directory creation, file copy/move/delete, path traversal
- **FileSnapShot**: Detect filesystem changes by monitoring one or more paths

---

## 2. Header File

```cpp
// CMake method
#include <Tiny/OS/System.hpp>
// Direct source copy method
#include "OS/System.hpp"
```

**p.s: On Windows, when compiling a single file, you need to manually include the `pdh` and `advapi32` static libraries.**

---

## 3. Global Constants

### Name

```cpp
constexpr const char* Name("...");
```

**Description**: Current operating system name constant, automatically defined based on compilation platform.

| Platform | Value |
|----------|-------|
| Windows | `"windows"` |
| Linux | `"linux"` |
| macOS | `"apple"` |
| Unix | `"unix"` |
| Android | `"android"` |
| FreeBSD | `"FreeBSD"` |
| Others | `"unknown"` |

**Usage Example**:
```cpp
#include "OS/System.hpp"
#include <iostream>

int main() {
    std::cout << "Current OS: " << Tiny::OS::Name << std::endl;
    return 0;
}
```

---

## 4. Data Structures

### 4.1 HostInfo Structure

```cpp
struct HostInfo {
    std::string host_name;   // Host name
    std::string user_name;   // Current user name
    std::string os_name;     // Operating system name
    std::string machine;     // Machine architecture
    std::string version;     // System version
};
```

| Field | Type | Description |
|-------|------|-------------|
| `host_name` | `std::string` | Computer name on the network |
| `user_name` | `std::string` | Current logged-in user name |
| `os_name` | `std::string` | Operating system name (e.g., "Windows 10", "Ubuntu") |
| `machine` | `std::string` | Hardware architecture (e.g., "x86_64") |
| `version` | `std::string` | Operating system version number |

### 4.2 CPU_Arch Enum

```cpp
enum class CPU_Arch {
    Unknown     = 0,
    X86         = 1,
    X86_64      = 2,
    ARM32       = 3,
    ARM64       = 4,
    LoongArch   = 5,  // Loongson architecture
    MIPS        = 6,  // MIPS architecture
    RISCV       = 7,  // RISC-V architecture
    IA64        = 8   // Intel Itanium
};
```

### 4.3 CPU Structure

```cpp
struct CPU {
    std::string name;           // CPU model name (e.g., "Intel(R) Core(TM) i7-10700")
    CPU_Arch machine;           // CPU architecture
    uint32_t cores;             // Number of cores
    uint32_t page_size;         // Memory page size (bytes)
    float total_usage;          // Total usage percentage
    std::vector<float> usages;  // Per-core usage
};
```

| Field | Type | Description |
|-------|------|-------------|
| `name` | `std::string` | CPU model name string (platform-provided) |
| `machine` | `CPU_Arch` | CPU architecture type |
| `cores` | `uint32_t` | Number of logical cores |
| `page_size` | `uint32_t` | System memory page size |
| `total_usage` | `float` | Total CPU usage (0-100) |
| `usages` | `std::vector<float>` | Usage of each core |

### 4.4 Memory Structure

```cpp
struct Memory {
    size_t total_ram;        // Total physical memory
    size_t free_ram;         // Free physical memory
    size_t available_ram;    // Available physical memory
    size_t used_ram;         // Used physical memory
    size_t total_swap;       // Total swap space
    size_t free_swap;        // Free swap space
    
    // macOS specific fields
    size_t app_free_mem;     // Application free memory
    size_t app_active_mem;   // Active memory
    size_t app_inactive_mem; // Inactive memory
    size_t app_wired_mem;    // Wired memory
    size_t app_compress_mem; // Compressed memory
    size_t app_speculative_mem; // Speculative memory
};
```

| Field | Type | Description | Platform Support |
|-------|------|-------------|------------------|
| `total_ram` | `size_t` | Total physical memory (bytes) | All |
| `free_ram` | `size_t` | Completely free memory (bytes) | All |
| `available_ram` | `size_t` | Available memory for applications (bytes) | All |
| `used_ram` | `size_t` | Used memory (bytes) | All |
| `total_swap` | `size_t` | Total swap space (bytes) | All |
| `free_swap` | `size_t` | Free swap space (bytes) | All |
| `app_*` | `size_t` | macOS specific memory statistics | macOS only |

### 4.5 DiskSpace Structure

```cpp
struct DiskSpace {
    size_t total_bytes;      // Total capacity
    size_t free_bytes;       // Free capacity
    size_t used_bytes;       // Used capacity
    size_t available_bytes;  // Available capacity (considering reserved space)
};
```

---

## 5. System Information Functions

### 5.1 getCPUArchName

```cpp
const char* getCPUArchName(CPU_Arch cpu_arch);
```
- **Function**: Get CPU architecture name string
- **Parameter**: `cpu_arch` - CPU architecture enum value
- **Return Value**: Architecture name (e.g., "x86_64", "arm64")

### 5.2 currentHostInfo

```cpp
HostInfo currentHostInfo();
```
- **Function**: Get current host information
- **Return Value**: `HostInfo` structure

### 5.3 currentCPUInfo

```cpp
CPU currentCPUInfo(size_t internal = 50);
```
- **Function**: Get current CPU information
- **Parameter**: `internal` - Sampling interval in milliseconds (default: `50`). Used when measuring usage, because a sample is needed to calculate delta.
- **Return Value**: `CPU` structure (with `name`, `machine`, `cores`, `page_size`, `total_usage`, and per-core `usages`)
- **Notes**: The function blocks for approximately `internal` ms while sampling CPU usage.

### 5.4 currentMemory

```cpp
Memory currentMemory();
```
- **Function**: Get current memory information
- **Return Value**: `Memory` structure

### 5.5 currentDiskSpace

```cpp
DiskSpace currentDiskSpace();
```
- **Function**: Get current disk space information
- **Return Value**: `DiskSpace` structure

### 5.6 getHostInfo

```cpp
bool getHostInfo(HostInfo& info);
```
- **Function**: Get host information to reference parameter
- **Parameter**: `info` - Output parameter
- **Return Value**: `true` means success

### 5.7 getCPUInfo

```cpp
bool getCPUInfo(CPU& info, size_t internal = 50);
```
- **Function**: Get CPU information
- **Parameter**: 
  - `info` - Output parameter
  - `internal` - Sampling interval (milliseconds), default 50ms
- **Return Value**: `true` means success

### 5.8 getMemory

```cpp
bool getMemory(Memory& memory);
```
- **Function**: Get memory information
- **Parameter**: `memory` - Output parameter
- **Return Value**: `true` means success

### 5.9 getDiskSpace

```cpp
bool getDiskSpace(DiskSpace& disk_space);
```
- **Function**: Get disk space information
- **Parameter**: `disk_space` - Output parameter
- **Return Value**: `true` means success

### 5.10 getCurrentCPUArch

```cpp
CPU_Arch getCurrentCPUArch();
```
- **Function**: Get current CPU architecture
- **Return Value**: `CPU_Arch` enum value

### 5.11 lastSystemError

```cpp
uint32_t lastSystemError(std::string* info = nullptr);
```
- **Function**: Get and optionally clear the last system error
- **Parameter**: `info` - Optional output parameter; when non-`nullptr`, receives a human-readable error description string
- **Return Value**: Raw numeric error code (`uint32_t`) — `GetLastError()` value on Windows, `errno` value on Unix/Linux. Returns `0` if there is no pending error.
- **Notes**:
  - On Windows, uses `GetLastError()` + `FormatMessageA()`
  - On Unix/Linux, uses `errno` + `strerror()`
  - This function also clears the pending error state (`SetLastError(0)` on Windows, `errno = 0` on Unix) so the next call will return 0 unless a new error occurs

### 5.12 isAdmin

```cpp
bool isAdmin();
```
- **Function**: Check whether the current process is running with administrator/root privileges
- **Return Value**: `true` means running with administrator/root privileges
- **Notes**:
  - On Windows, checks whether the current user is a member of the Administrators group
  - On Unix/Linux, checks whether the effective user ID is 0 (root)

### 5.13 exec (Deprecated top-level wrapper)

```cpp
// Deprecated in favor of Tiny::OS::Process::exec()
API_DEPRECATED("Please use `Tiny::OS::Process::exec()` function instead! It will be removed in next version.")
int exec(const std::string& command, size_t timeout_ms = 0,
         std::string* output = nullptr, std::string* error = nullptr);
```

> **Deprecated**: The top-level `Tiny::OS::exec()` is now a thin wrapper that forwards to `Tiny::OS::Process::exec()`. New code should call `Process::exec()` directly.

- **Function**: Execute an external command and wait for it to finish, with timeout control and output capture support
- **Parameters**:
  - `command` - Command line string to execute
  - `timeout_ms` - Timeout in milliseconds (`0` = wait forever)
  - `output` - Optional stdout capture
  - `error` - Optional stderr capture
- **Return Value**: Exit code (`int`). See [Process::exec](#6-process-submodule) for the detailed return code table.

---

## 6. Process Submodule

All process types and functions live inside `Tiny::OS::Process`. A convenience alias is also provided:

```cpp
using SubProcess = Process::Child;
```

### 6.1 Process::Status Enum

```cpp
namespace Tiny::OS::Process {
    enum class Status {
        Unknown,
        Running,
        Idle,
        Sleeping,
        UninterruptibleSleep,
        Stopped,
        Zombie,
        Terminated
    };
}
```

| Value | Description |
|-------|-------------|
| `Unknown` | Not detected or unsupported |
| `Running` | Actively running |
| `Idle` | Idle / waiting on CPU |
| `Sleeping` | Sleeping (interruptible) |
| `UninterruptibleSleep` | Uninterruptible sleep (usually I/O) |
| `Stopped` | Stopped by a signal |
| `Zombie` | Zombie (terminated but not reaped) |
| `Terminated` | Process has exited |

### 6.2 Process::Process Structure

```cpp
namespace Tiny::OS::Process {
    struct Process {
        size_t pid{};              // Process ID
        size_t ppid{};             // Parent Process ID
        std::string name{};        // Process name
        std::string command{};     // Command line (Windows may show execute path)
        Status status{};           // Process Status
        float cpu{};               // CPU Usage (%)
        size_t memory{};           // Memory Usage (bytes)
        std::string user_name{};   // User name
        uint32_t error_code{};     // Capture-time error code (Windows only, deprecated)

        explicit Process() = default;
        explicit Process(size_t pid, bool get_more = false, size_t delay_ms = 500);
        void update(size_t PID, bool get_more = false, size_t delay_ms = 500);
        void update(bool get_more = false, size_t delay_ms = 500);
        void reset();
        static Process currentProcess(bool get_more = false, size_t delay_ms = 500);
    };
}
```

| Field | Type | Description |
|-------|------|-------------|
| `pid` | `size_t` | Process ID |
| `ppid` | `size_t` | Parent Process ID |
| `name` | `std::string` | Process name (executable name without extension on some platforms) |
| `command` | `std::string` | Full command line; on Windows may be the executable path |
| `status` | `Status` | Current process status |
| `cpu` | `float` | CPU usage percentage (0–100) |
| `memory` | `size_t` | Working set / resident memory in bytes |
| `user_name` | `std::string` | Account name owning the process |
| `error_code` | `uint32_t` | Platform error code captured during enumeration (Windows only — subject to removal) |

| Constructor / Method | Signature | Description |
|----------------------|-----------|-------------|
| `Process(pid, get_more, delay_ms)` | `explicit` | Construct and immediately `update(pid, get_more, delay_ms)`. `delay_ms` controls the CPU sampling interval. |
| `update(PID, get_more, delay_ms)` | Instance method | Re-query information for the specified PID (does NOT change `pid`). |
| `update(get_more, delay_ms)` | Instance method | Re-query information for the PID already held in `pid`. |
| `reset()` | Instance method | Clear all fields to default / zero state. |
| `currentProcess(get_more, delay_ms)` | `static` | Build a `Process` snapshot for the calling process itself. |

### 6.3 Process Listing Functions

```cpp
namespace Tiny::OS::Process {
    // Returns a fresh vector of all running processes.
    std::vector<Process> listProcess(
        bool get_more = false,
        size_t delay_ms = 500,
        bool *ok = nullptr
    );

    // Fills the caller-supplied vector. Returns false if the initial snapshot failed.
    bool listProcess(
        std::vector<Process>& list,
        bool get_more = false,
        size_t delay_ms = 500,
        bool remove_terminated_process = true,
        std::vector<size_t>* remove_pid_list = nullptr
    );

    // Refresh an existing snapshot in place. Drops terminated PIDs by default.
    bool updateProcessList(
        std::vector<Process>& list,
        bool get_more = false,
        size_t delay_ms = 500,
        bool remove_terminated_process = true,
        std::vector<size_t>* remove_pid_list = nullptr
    );
}
```

| Function | Description |
|----------|-------------|
| `listProcess(get_more, delay_ms, ok)` | Allocation-style: returns a new vector of all visible processes. `ok` is set to `true` on success. |
| `listProcess(list, get_more, delay_ms, remove_terminated_process, remove_pid_list)` | In-place variant. Calls `updateProcessList` after the initial enumeration. `remove_pid_list` (optional) receives the PIDs that were pruned. |
| `updateProcessList(list, ...)` | Refresh each element of an existing snapshot. Elements whose PID has terminated are removed when `remove_terminated_process` is `true`. |

**Notes**:
- Enumeration and per-process detail gathering are OS calls that may take tens to hundreds of milliseconds.
- `get_more = true` gathers extra fields (owner name, command line, etc.) that are slower to collect.
- `delay_ms` controls how long to sleep when sampling CPU usage; `0` → skip CPU sampling.

### 6.4 Process::exec Function

```cpp
namespace Tiny::OS::Process {
    int exec(const std::string& command,
             size_t timeout_ms = 0,
             std::string* output = nullptr,
             std::string* error = nullptr);
}
```

- **Function**: Execute an external command synchronously, optionally capturing stdout/stderr
- **Parameters**:
  - `command` - Command line. On Windows passed to `CreateProcess`; on Unix split on whitespace (supports single/double-quoted arguments) and executed via `execvp`.
  - `timeout_ms` - Timeout in milliseconds. `0` = wait forever. When the timeout elapses, the child (and on Windows its entire job-object tree) is killed.
  - `output` - Optional. Captured standard output. Cleared before use.
  - `error` - Optional. Captured standard error. Cleared before use.
- **Return Value**:
  | Value | Meaning |
  |-------|---------|
  | `0 – 255` | Normal exit code of the child |
  | `-1` | Internal error (pipe creation / `fork` failure / empty command) |
  | `-2` | Windows only: process could not be started |
  | `127` | Timeout kill; on Unix also covers `execvp` failure |

**Notes**:
- No shell (`cmd.exe` / `/bin/sh`) is involved — pipes, redirections, wildcards are not interpreted.
- The calling thread blocks until the child exits or times out.

### 6.5 Process::detach

```cpp
bool detach(const std::string &programme, size_t* pid = nullptr);
```

- **Function**: Spawn a child process and return immediately, letting it run in the background
- **Parameters**:
  - `programme` - Executable path or command
  - `pid` - Optional. Receives the PID of the spawned child on success
- **Return Value**: `true` if the process was started

### 6.6 Process::kill

```cpp
bool kill(size_t pid, bool force = false);
```

- **Function**: Terminate a process by PID
- **Parameters**:
  - `pid` - Target process ID
  - `force` - If `true`, force-kills (`SIGKILL` on Unix, `TerminateProcess` on Windows). Default `false` asks nicely first.
- **Return Value**: `true` if the signal was sent / the process was terminated

### 6.7 Process::Child Class (SubProcess)

`Process::Child` spawns and manages a single subprocess with optional I/O capture. It wraps an internal platform-specific implementation and is **not copyable** (move-only via pimpl).

```cpp
namespace Tiny::OS::Process {
    class Child {
    public:
        explicit Child(bool catch_mode = true, bool use_pipe2 = true);
        explicit Child(const std::string& execute_path,
                       bool catch_mode = true, bool use_pipe2 = true);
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
}
```

| Method | Description |
|--------|-------------|
| `Child(catch_mode, use_pipe2)` | Default constructor — prepare pipes. `use_pipe2` is a Unix optimization that uses `pipe2(2)` when available. |
| `Child(execute_path, catch_mode, use_pipe2)` | Constructor that also pre-loads an executable path to run later. |
| `run(programme)` | Launch `programme` using the pre-set execute path (or the argument as-is). Returns `true` if spawn succeeded. |
| `exec(command)` | Launch `command` as a shell-style string. Returns `true` if spawn succeeded. |
| `wait()` | Block until the child exits; returns the exit code. |
| `stop(timeout_ms)` | Ask the child to terminate gracefully (SIGTERM / `TerminateProcess`); force-kill after `timeout_ms` if still alive. Returns exit code. |
| `terminate()` | Send a graceful termination request (non-blocking). |
| `kill()` | Force-kill the child immediately (non-blocking). |
| `pid()` | PID of the running child, or `0` if not running. |
| `running()` | Whether the child is currently alive. |
| `exitCode()` | Exit code of the last finished child. Behaviour undefined before first launch. |
| `catchOutput(timeout_ms, ok)` | Read all pending stdout (block up to `timeout_ms`; `0` = wait until EOF). |
| `catchError(timeout_ms, ok)` | Read all pending stderr. |
| `catchAll(output, error, timeout_ms)` | Read both stdout and stderr (thread-safe multiplexed internally). |
| `lastOutput(ok)` | Snapshot of captured stdout since the child started. |
| `lastError(ok)` | Snapshot of captured stderr since the child started. |
| `output(ok)` | Alias for stdout snapshot (same as `lastOutput`). |
| `errorOutput(ok)` | Alias for stderr snapshot (same as `lastError`). |

---

## 7. FileSystem Class

### 7.1 Class Overview

Provides static file system operation functions, including directory creation, file copy/move/delete, path traversal, etc.

### 7.2 Directory Operations

#### chDir

```cpp
static bool chDir(const Path& path);
static bool chDir(const std::string& path);
```
- **Function**: Change current working directory
- **Parameter**: `path` - Target directory path
- **Return Value**: `true` means success

#### mkDir

```cpp
static bool mkDir(const Path& path);
static bool mkDir(const std::string& path);
```
- **Function**: Create directory
- **Parameter**: `path` - Directory path
- **Return Value**: `true` means success
- **Constraint**: Parent directory must exist

### 7.3 File Operations

#### mkFile (overloads)

```cpp
static bool mkFile(const Path& path, const std::vector<uint8_t>& data = {});
static bool mkFile(const std::string& path, const std::vector<uint8_t>& data = {});
static bool mkFile(const Path& path, const std::string& data);
static bool mkFile(const std::string& path, const std::string& data);
```
- **Function**: Create file (with optional initial content)
- **Parameter**: 
  - `path` - File path
  - `data` - Initial content (optional)
- **Return Value**: `true` means success

#### mkLink

```cpp
static bool mkLink(const std::string& path, const std::string& link_dest);
static bool mkLink(const std::string& path, const Path& link_dest);
```
- **Function**: Create symbolic link
- **Parameter**: 
  - `path` - Link path
  - `link_dest` - Target path
- **Return Value**: `true` means success

#### cpFile

```cpp
static bool cpFile(const Path& src, const Path& dest);
static bool cpFile(const Path& src, const std::string& dest);
```
- **Function**: Copy file
- **Parameter**: 
  - `src` - Source file path
  - `dest` - Destination path
- **Return Value**: `true` means success

#### cpDir

```cpp
static bool cpDir(const Path& src, const Path& dest);
static bool cpDir(const Path& src, const std::string& dest);
```
- **Function**: Copy directory (recursive)
- **Parameter**: 
  - `src` - Source directory path
  - `dest` - Destination path
- **Return Value**: `true` means success

#### mvFile

```cpp
static bool mvFile(const Path& src, const Path& dest);
static bool mvFile(const Path& src, const std::string& dest);
```
- **Function**: Move/rename file
- **Parameter**: 
  - `src` - Source file path
  - `dest` - Destination path
- **Return Value**: `true` means success

#### mvDir

```cpp
static bool mvDir(const Path& src, const Path& dest);
static bool mvDir(const Path& src, const std::string& dest);
```
- **Function**: Move/rename directory
- **Parameter**: 
  - `src` - Source directory path
  - `dest` - Destination path
- **Return Value**: `true` means success

#### rmFile

```cpp
static bool rmFile(const Path& path);
static bool rmFile(const std::string& path);
```
- **Function**: Delete file
- **Parameter**: `path` - File path
- **Return Value**: `true` means success

#### rmDir

```cpp
static bool rmDir(const Path& path, bool recursion = false);
static bool rmDir(const std::string& path, bool recursion = false);
```
- **Function**: Delete directory
- **Parameter**: 
  - `path` - Directory path
  - `recursion` - Whether to recursively delete contents, default false
- **Return Value**: `true` means success
- **Constraint**: Directory must be empty in non-recursive mode

### 7.4 Path Queries

#### currentPath

```cpp
static Path currentPath();
```
- **Function**: Get current working directory
- **Return Value**: Path object of current directory

#### homePath

```cpp
static Path homePath();
```
- **Function**: Get user home directory
- **Return Value**: Path object of user home directory

#### cachePath

```cpp
static Path cachePath();
```
- **Function**: Get user cache directory
- **Return Value**: Path object of cache directory (`~/.cache` or Windows equivalent)

#### localDataPath

```cpp
static Path localDataPath();
```
- **Function**: Get user local data directory
- **Return Value**: Path object of local data directory (`~/.local/share` or Windows equivalent)

### 7.5 Directory Traversal

#### listPath (overloads)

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
- **Function**: List directory contents
- **Parameter**: 
  - `path` - Target directory path (optional, defaults to current directory)
  - `recursion_count` - Recursion depth, 0 or 255 means unlimited, default 1 (current level only)
  - `filter` - Filter function (optional)
- **Return Value**: Array of Path objects

#### listPathEx (overloads)

```cpp
using LayerMap = std::unordered_map<size_t, std::vector<Path>>;

static LayerMap listPathEx(const Path& path, 
                           uint8_t recursion_count = 1,
                           const std::function<bool(const Path&, bool&)>& found_event = {});
static LayerMap listPathEx(const std::string& path, 
                           uint8_t recursion_count = 1,
                           const std::function<bool(const Path&, bool&)>& found_event = {});
```
- **Function**: Enhanced directory traversal with layered results organized by depth
- **Parameter**: 
  - `path` - Target directory path
  - `recursion_count` - Recursion depth, 0 or 255 means unlimited, default 1 (current level only)
  - `found_event` - Callback function (optional) that receives:
    - `const Path&` - Current path being traversed
    - `bool& stop` - Set to `true` to halt traversal immediately
- **Return Value**: `LayerMap` (unordered_map<size_t, vector<Path>>) where the key is the depth level (0 = root directory, 1 = first subdirectory level, etc.) and the value is an array of Path objects at that depth
- **Notes**: 
  - Unlike `listPath`, this method organizes results by directory depth
  - The `found_event` callback allows early termination by setting the `stop` parameter to `true`
  - Useful for hierarchical directory analysis or depth-limited searches

---

## 8. FileSnapShot Class

`FileSnapShot` watches one or more `Path` objects and reports when they change.

```cpp
class FileSnapShot {
public:
    enum Trigger : uint8_t {
        None         = 0,
        Filename     = 1,   // Path / filename change
        Filesize     = 2,   // File size change
        Permission   = 4,   // Permission bits change
        Timestamp    = 8,   // Access / write / create time change
        Owner        = 16,  // Owner / group change
        Metadata     = 31,  // Bitmask: Filename | Filesize | Permission | Timestamp | Owner
        Context      = 32,  // File content change (detected via CRC32)
        All          = 63   // Metadata | Context
    };

    struct CaptureResult {
        size_t index{};      // Index into the watched-path list
        uint8_t trigger{};   // Bitmask of Trigger flags that fired
    };

    explicit FileSnapShot() = default;
    FileSnapShot(Trigger trigger);
    ~FileSnapShot() = default;

    // Add a path to watch (pointer reference kept; Path must outlive the snapshot)
    void addPath(Path* path);
    void addPath(Path& path);

    // Remove a watched path by string / pointer / reference
    void removePath(const std::string& path);
    void removePath(Path* path);
    void removePath(Path& path);

    void clearAll();           // Remove all watched paths AND saved snapshots
    void clearSnapshot();      // Keep paths, drop saved snapshots so next check treats all paths as "initial"
    void setTrigger(Trigger trigger);

    // Check once (or N times spaced `check_delay_ms` apart).
    // When a change is detected on any watched path, return true immediately.
    // If `result` is non-null, each firing path is recorded as a CaptureResult.
    bool check(uint32_t check_count = 1,
               uint32_t check_delay_ms = 1000,
               std::vector<CaptureResult> *result = nullptr);

    uint8_t trigger() const;

    // Access watched Path by index. Throws / undefined if index out of range.
    Path& operator[](size_t index) const;

    size_t count() const;  // Number of watched paths
    size_t size() const;   // Same as count()
};
```

| Member | Description |
|--------|-------------|
| `Trigger` | Bitmask controlling which kinds of changes fire detection. Combine with `|` (e.g. `Timestamp | Filesize`). |
| `CaptureResult` | Identifies a watched path that changed and which `Trigger` bits fired. |
| `FileSnapShot()` | Construct with `Trigger::None` — no monitoring enabled until `setTrigger` or paths are added. |
| `FileSnapShot(trigger)` | Construct and set the initial trigger mask. |
| `addPath(path)` | Register a path pointer to watch. Takes `Path*` or `Path&`. |
| `removePath(...)` | Unregister a watched path (by string, pointer, or reference). |
| `clearAll()` | Remove every registered path and its snapshot. |
| `clearSnapshot()` | Keep the path list but drop saved metadata — next `check()` is treated as the "first sample" for each still-watched path. |
| `setTrigger(trigger)` | Change which changes fire detection. |
| `check(check_count, check_delay_ms, result)` | Run one or more sampling cycles. Returns `true` on the first detected change. |
| `trigger()` | Returns the current trigger bitmask. |
| `operator[](index)` | Access the watched `Path` at `index`. |
| `count()` / `size()` | Number of watched paths. |

**Notes**
- `FileSnapShot` is not copyable, but is movable.
- The `Path*` pointers are borrowed. Callers must ensure watched `Path` objects outlive the `FileSnapShot`, otherwise use-after-free may occur.
- `Trigger::Context` reads and CRC32-sums the whole file; this is expensive on large files and may block.
- `Trigger::Metadata` is the union of metadata-only bits; `Trigger::All` adds content CRC32.

---

## 9. Usage Examples

### 9.1 System Information Retrieval Example

```cpp
#include "OS/System.hpp"
#include <iostream>

int main() {
    // Host information
    auto host = Tiny::OS::currentHostInfo();
    std::cout << "Host name: " << host.host_name << std::endl;
    std::cout << "User name: " << host.user_name << std::endl;
    std::cout << "OS: " << host.os_name << " " << host.version << std::endl;
    
    // CPU information
    auto cpu = Tiny::OS::currentCPUInfo();      // default internal = 50ms
    std::cout << "Model: " << cpu.name << std::endl;
    std::cout << "Architecture: " << Tiny::OS::getCPUArchName(cpu.machine) << std::endl;
    std::cout << "Cores: " << cpu.cores << std::endl;
    std::cout << "Usage: " << cpu.total_usage << "%" << std::endl;
    
    // Memory information
    auto mem = Tiny::OS::currentMemory();
    std::cout << "Total RAM: " << mem.total_ram / 1024 / 1024 << " MB" << std::endl;
    std::cout << "Available RAM: " << mem.available_ram / 1024 / 1024 << " MB" << std::endl;
    
    // Disk information
    auto disk = Tiny::OS::currentDiskSpace();
    std::cout << "Total capacity: " << disk.total_bytes / 1024 / 1024 / 1024 << " GB" << std::endl;
    std::cout << "Available capacity: " << disk.available_bytes / 1024 / 1024 / 1024 << " GB" << std::endl;

    // Last system error
    std::string err_msg;
    uint32_t code = Tiny::OS::lastSystemError(&err_msg);
    if (code) {
        std::cout << "Last error " << code << ": " << err_msg << std::endl;
    }
    
    return 0;
}
```

### 9.2 File System Operations Example

```cpp
#include "OS/System.hpp"
#include <iostream>

int main() {
    using namespace Tiny::OS;
    
    // Create directory
    FileSystem::mkDir("./test_dir");
    
    // Create file
    FileSystem::mkFile("./test_dir/file.txt", "Hello, World!");
    
    // Copy file
    FileSystem::cpFile("./test_dir/file.txt", "./test_dir/file_copy.txt");
    
    // List directory
    auto files = FileSystem::listPath("./test_dir");
    for (const auto& f : files) {
        std::cout << f.shortFileName() << std::endl;
    }
    
    // Delete files and directory
    FileSystem::rmFile("./test_dir/file.txt");
    FileSystem::rmFile("./test_dir/file_copy.txt");
    FileSystem::rmDir("./test_dir");
    
    // Get special paths
    std::cout << "Home: " << FileSystem::homePath().path() << std::endl;
    std::cout << "Current: " << FileSystem::currentPath().path() << std::endl;
    
    return 0;
}
```

### 9.3 Process Enumeration Example

```cpp
#include "OS/System.hpp"
#include <iostream>

int main() {
    using namespace Tiny::OS;

    std::vector<Process::Process> procs;
    bool ok = Process::listProcess(procs, /*get_more=*/true, /*delay_ms=*/500);
    if (!ok) {
        std::cerr << "Failed to enumerate processes" << std::endl;
        return 1;
    }
    std::cout << "Total running: " << procs.size() << std::endl;
    for (const auto& p : procs) {
        std::cout << "  [pid=" << p.pid << "] " << p.name
                  << " cpu=" << p.cpu << "% mem=" << p.memory << std::endl;
    }

    // Refresh in place
    Process::updateProcessList(procs, /*get_more=*/true);
    return 0;
}
```

### 9.4 Running a Child Process Example

```cpp
#include "OS/System.hpp"
#include <iostream>

int main() {
    using namespace Tiny::OS;

    // Preferred: static helper (wait, capture output)
    std::string out, err;
    int code = Process::exec("git --version", /*timeout_ms=*/5000, &out, &err);
    std::cout << "exit=" << code << " out=" << out << " err=" << err << std::endl;

    // Or: use Child for fine-grained control
    Process::Child child(/*catch_mode=*/true);
    if (child.exec("git status")) {
        int rc = child.wait();
        std::string out2 = child.lastOutput();
        std::cout << "exit=" << rc << " status output:\n" << out2 << std::endl;
    }

    // Detach a background task
    size_t bg_pid = 0;
    if (Process::detach("notepad.exe", &bg_pid)) {
        std::cout << "Spawned notepad, pid=" << bg_pid << std::endl;
    }

    return 0;
}
```

### 9.5 FileSnapShot Example

```cpp
#include "OS/System.hpp"
#include <iostream>

int main() {
    using namespace Tiny::OS;

    Path file1("./logs/app.log");
    Path file2("./config.ini");

    FileSnapShot snap(FileSnapShot::Timestamp | FileSnapShot::Filesize | FileSnapShot::Context);
    snap.addPath(file1);
    snap.addPath(file2);

    std::vector<FileSnapShot::CaptureResult> results;
    while (true) {
        if (snap.check(/*check_count=*/1, /*check_delay_ms=*/0, &results)) {
            for (const auto& r : results) {
                std::cout << "Index " << r.index
                          << " changed (trigger=0x" << std::hex << (int)r.trigger << ")"
                          << std::endl;
            }
            results.clear();
        }
        // wait a bit...
    }
}
```

---

## 10. Notes

### 10.1 CPU Usage Retrieval

- `getCPUInfo()` and `currentCPUInfo()` require a sampling interval (default 50ms) — they block during the sample
- Longer intervals yield more accurate usage values
- Windows uses Performance Counter API
- Unix/Linux reads `/proc/stat`
- macOS uses `host_statistics()`

### 10.2 Memory Information Differences

- **Windows**: Uses `GlobalMemoryStatusEx()`
- **Linux**: Reads `/proc/meminfo`
- **macOS**: Uses `host_statistics64()`, provides additional memory categories

### 10.3 Process Management

- `Process::exec()` / `Process::Child` do NOT invoke a shell — no pipes, redirections, wildcards
- The deprecated top-level `Tiny::OS::exec()` simply forwards to `Process::exec()`
- `Process::Child` is move-only (pimpl-based), not copyable
- Platforms differ in what `Process::command` contains (full command line on Unix, often just the executable path on Windows)

### 10.4 FileSnapShot Safety

- Watched `Path` pointers are borrowed — ensure they outlive the snapshot
- `Trigger::Context` reads full file contents for CRC32; do not use on large files unless you know the cost
- After detecting a change, you may call `clearSnapshot()` to re-arm detection from the new state

### 10.5 File System Operation Permissions

- Creating/deleting directories requires write permission
- Cross-filesystem moves may fail
- Symbolic link creation requires administrator privileges on Windows

### 10.6 Special Paths

| Path | Windows | Unix/Linux | macOS |
|------|---------|------------|-------|
| Home | `%USERPROFILE%` | `$HOME` | `$HOME` |
| Cache | `%LOCALAPPDATA%\cache` | `~/.cache` | `~/Library/Caches` |
| Local Data | `%LOCALAPPDATA%` | `~/.local/share` | `~/Library/Application Support` |

### 10.7 lastSystemError Behaviour

- **Returns** the raw platform error code (`uint32_t`)
- **Also clears** the pending error state on both Windows and Unix
- Pass `&info` to receive a human-readable message, or `nullptr` if only the code is needed

### 10.8 Error Handling

- Query functions return `bool` indicating success/failure
- No exceptions thrown
- System-level errors can be inspected via `lastSystemError()` when available
