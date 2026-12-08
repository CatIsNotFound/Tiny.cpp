# OS::File Module

Namespace: `Tiny::OS`

---

## Table of Contents

1. [Module Overview](#1-module-overview)
2. [Header File](#2-header-file)
3. [Type Definitions](#3-type-definitions)
4. [Enum Definitions](#4-enum-definitions)
5. [Path Class](#5-path-class)
6. [File Class](#6-file-class)
7. [Usage Examples](#7-usage-examples)
8. [Notes](#8-notes)

---

## 1. Module Overview

The `OS::File` module provides cross-platform file and path operation functionality, containing two core classes:

- **Path Class**: Path handling, supports path resolution, type detection, path concatenation, etc.
- **File Class**: File operations, supports open, read, write, seek, etc.

---

## 2. Header File

```cpp
// CMake method
#include <Tiny/OS/File.hpp>
// Direct source copy method
#include "OS/File.hpp"
```

---

## 3. Type Definitions

```cpp
using FileData = std::vector<uint8_t>;
```

**Description**: Byte array type for file data, used for binary read/write.

---

## 4. Enum Definitions

### 4.1 FileType Enum

```cpp
enum class FileType : uint8_t {
    Unknown,      // Unknown type
    Directory,    // Directory
    File,         // Regular file
    SymbolLink,   // Symbolic link
    Device,       // Device file
    Socket        // Socket file
};
```

| Enum Value | Value | Description |
|------------|-------|-------------|
| `Unknown` | 0 | Path invalid or unrecognized |
| `Directory` | 1 | Directory/folder |
| `File` | 2 | Regular file |
| `SymbolLink` | 3 | Symbolic link/shortcut |
| `Device` | 4 | Device file |
| `Socket` | 5 | Socket file |

### fileTypeName Function

```cpp
inline const char* fileTypeName(FileType type);
```
- **Function**: Get file type name string
- **Parameter**: `type` - File type enum value
- **Return Value**: Type name string (e.g., "File", "Directory", "Symbol Link", etc.)
- **Example**:
```cpp
Tiny::OS::Path path("./test.txt");
std::cout << "Type: " << Tiny::OS::fileTypeName(path.fileType()) << std::endl;
```

### 4.2 OpenMode Enum

```cpp
enum OpenMode : uint8_t {
    Unknown   = 0,   // Unknown/not specified
    ReadOnly  = 1,   // Read-only mode
    WriteOnly = 2,   // Write-only mode
    ReadWrite = 3,   // Read-write mode
    Append    = 4,   // Append mode
    Truncate  = 8    // Truncate existing file on open (bit flag)
};
```

| Enum Value | Value | Description |
|------------|-------|-------------|
| `Unknown` | 0 | Open mode not specified |
| `ReadOnly` | 1 | Read-only mode |
| `WriteOnly` | 2 | Write-only mode |
| `ReadWrite` | 3 | Read-write mode |
| `Append` | 4 | Append mode (always write at end) |
| `Truncate` | 8 | Truncate existing file content on open (bitmask flag, can be combined with other modes) |

**Combined Usage**:
```cpp
uint8_t mode = Tiny::OS::WriteOnly | Tiny::OS::Truncate;
```

### 4.3 Size Unit Literals

```cpp
inline size_t operator""_B(unsigned long long n) noexcept;
inline size_t operator""_K(unsigned long long n) noexcept;
inline size_t operator""_KB(unsigned long long n) noexcept;
inline size_t operator""_M(unsigned long long n) noexcept;
inline size_t operator""_MB(unsigned long long n) noexcept;
inline size_t operator""_G(unsigned long long n) noexcept;
inline size_t operator""_GB(unsigned long long n) noexcept;
inline size_t operator""_T(unsigned long long n) noexcept;
inline size_t operator""_TB(unsigned long long n) noexcept;
```

| Literal | Factor (Decimal/Binary) | Example |
|---------|-------------------------|---------|
| `_B` | 1 | `512_B` |
| `_K` | 1000 (decimal kilo) | `5_K` |
| `_KB` | 1024 (binary Kibi) | `5_KB` |
| `_M` | 1000000 (decimal mega) | `10_M` |
| `_MB` | 1048576 (binary Mebi) | `10_MB` |
| `_G` | 1000000000 (decimal giga) | `2_G` |
| `_GB` | 1073741824 (binary Gibi) | `2_GB` |
| `_T` | 1000000000000 (decimal tera) | `1_T` |
| `_TB` | 1099511627776 (binary Tebi) | `1_TB` |

### 4.4 DataUnit Enum

```cpp
enum class DataUnit : int8_t {
    B,
    KB = 1,
    MB = 2,
    GB = 3,
    TB = 4
};
```

| Enum Value | Value | Description |
|------------|-------|-------------|
| `B` | 0 | Bytes |
| `KB` | 1 | Kilobytes (1024 bytes) |
| `MB` | 2 | Megabytes (1024² bytes) |
| `GB` | 3 | Gigabytes (1024³ bytes) |
| `TB` | 4 | Terabytes (1024⁴ bytes) |

### convertDataSize Function

```cpp
inline double convertDataSize(size_t size, DataUnit dst_unit, DataUnit src_unit = DataUnit::B);
```
- **Function**: Convert data size between different units
- **Parameters**:
  - `size` - Size value to convert
  - `dst_unit` - Target unit
  - `src_unit` - Source unit (default: `DataUnit::B`)
- **Return Value**: Converted size value
- **Example**:
```cpp
double size_in_mb = Tiny::OS::convertDataSize(1048576, Tiny::OS::DataUnit::MB);
// Returns: 1.0 (1048576 bytes = 1 MB)
```

### autoConvertDataSize Function

```cpp
inline long double autoConvertDataSize(size_t size, DataUnit& result_unit);
```
- **Function**: Automatically converts data size to the most appropriate unit
- **Parameters**:
  - `size` - Size value in bytes to convert
  - `result_unit` - Reference to a `DataUnit` variable that will be set to the appropriate unit
- **Return Value**: Converted value as `long double`
- **Notes**: The function automatically selects the largest unit where the value is >= 1. If the size exceeds TB range, it caps at TB.
- **Example**:
```cpp
Tiny::OS::DataUnit unit;
long double value = Tiny::OS::autoConvertDataSize(1048576, unit);
// Returns: 1.0, unit is set to DataUnit::MB
std::cout << "Size: " << value << " " << Tiny::OS::dataUnitName(unit) << std::endl;
```

### dataUnitName Function

```cpp
inline const char* dataUnitName(const DataUnit& data_unit);
```
- **Function**: Get the unit name string for a given `DataUnit`
- **Parameter**: `data_unit` - `DataUnit` enum value
- **Return Value**: Unit name string ("B", "KB", "MB", "GB", "TB"), or "NaN" for invalid values
- **Example**:
```cpp
const char* name = Tiny::OS::dataUnitName(Tiny::OS::DataUnit::MB);
// Returns: "MB"
```

### 4.5 Permission Enum

```cpp
enum Permission : uint8_t {
    P_None,        // No permissions
    P_Execute = 1, // Execute only
    P_Write = 2,   // Write only
    P_WriteExec = 3, // Write + Execute
    P_Read = 4,    // Read only
    P_ReadExec = 5,  // Read + Execute
    P_ReadWrite = 6, // Read + Write
    P_All = 7      // Read + Write + Execute
};
```

| Enum Value | Value | Description |
|------------|-------|-------------|
| `P_None` | 0 | No permissions |
| `P_Execute` | 1 | Execute permission only |
| `P_Write` | 2 | Write permission only |
| `P_WriteExec` | 3 | Write + Execute permissions |
| `P_Read` | 4 | Read permission only |
| `P_ReadExec` | 5 | Read + Execute permissions |
| `P_ReadWrite` | 6 | Read + Write permissions |
| `P_All` | 7 | Read + Write + Execute permissions |

**Notes**: This enum uses bit flags where Read=4, Write=2, Execute=1. Values can be combined using bitwise OR operations.

---

## 5. Path Class

### 5.1 Class Overview

Cross-platform path handling class, supports path resolution, file type detection, path concatenation, and other operations.

### 5.2 Constructors

```cpp
Path();
Path(std::string path);           // Construct from string
Path(const Path& path);           // Copy constructor
Path(Path&& path) noexcept;       // Move constructor
```

| Parameter | Type | Description |
|-----------|------|-------------|
| `path` | `std::string` | Path string |

### 5.3 Destructor

```cpp
~Path();
```

### 5.4 Assignment Operators

```cpp
Path& operator=(const Path& path);
Path& operator=(Path&& path) noexcept;
```

### 5.5 Member Functions

#### setPath

```cpp
void setPath(const std::string& path);
void setPath(const Path& path);
```
- **Function**: Set new path
- **Parameter**: New path string or Path object
- **Return Value**: None
- **Notes**: Re-detects path type

#### reset

```cpp
bool reset();
```
- **Function**: Clear and reset all path information (type, permissions, timestamps, size, etc.), and re-detect from the current path
- **Return Value**: `true` means the path is still valid after reset
- **Notes**: Use this after external changes to the filesystem to refresh cached metadata

#### unset

```cpp
void unset();
```
- **Function**: Clear path information
- **Return Value**: None

#### path

```cpp
const std::string& path() const;
```
- **Function**: Get full path
- **Return Value**: Normalized absolute path

#### extensionName

```cpp
std::string extensionName() const;
```
- **Function**: Get file extension
- **Return Value**: Extension (without dot), empty string for directories
- **Example**: `/path/file.txt` → `"txt"`

#### fileNameWithoutExtension

```cpp
std::string fileNameWithoutExtension() const;
```
- **Function**: Get file name without extension
- **Return Value**: File name (without extension)
- **Example**: `/path/file.txt` → `"file"`

#### shortFileName

```cpp
const std::string& shortFileName() const;
```
- **Function**: Get full file name (with extension)
- **Return Value**: File name
- **Example**: `/path/file.txt` → `"file.txt"`

#### parentDirectory

```cpp
std::string parentDirectory() const;
```
- **Function**: Get parent directory path
- **Return Value**: Full parent directory path
- **Example**: `/path/to/file.txt` → `/path/to`

#### isValid

```cpp
bool isValid() const;
```
- **Function**: Check if path is valid
- **Return Value**: `true` means path exists and is recognizable

#### isDirectory

```cpp
bool isDirectory() const;
```
- **Function**: Check if it is a directory
- **Return Value**: `true` means it is a directory

#### isFile

```cpp
bool isFile() const;
```
- **Function**: Check if it is a regular file
- **Return Value**: `true` means it is a regular file

#### isSymbolLink

```cpp
bool isSymbolLink() const;
```
- **Function**: Check if it is a symbolic link
- **Return Value**: `true` means it is a symbolic link

#### fileType

```cpp
FileType fileType() const;
```
- **Function**: Get file type
- **Return Value**: `FileType` enum value

#### fileSize

```cpp
size_t fileSize() const;
```
- **Function**: Get file size
- **Return Value**: File size in bytes, 0 for directories

#### nodeID

```cpp
size_t nodeID() const;
```
- **Function**: Get the filesystem node identifier (e.g., inode number on Unix, file index / file ID on Windows)
- **Return Value**: Platform-specific node ID value
- **Notes**: Used internally for change detection (e.g., by `FileSnapShot`)

#### uniqueID

```cpp
size_t uniqueID() const;
```
- **Function**: Get a unique identifier for this path object instance (stable across calls as long as the internal `Path` object identity does not change)
- **Return Value**: Internal unique ID value

#### lastAccessTime

```cpp
int64_t lastAccessTime() const;
```
- **Function**: Get the last access time of the file/directory
- **Return Value**: Timestamp as `int64_t` (platform-specific format, typically Unix epoch or Windows FILETIME)
- **Notes**: Returns 0 if the path is invalid or the time cannot be retrieved

#### lastWriteTime

```cpp
int64_t lastWriteTime() const;
```
- **Function**: Get the last modification time of the file/directory
- **Return Value**: Timestamp as `int64_t` (platform-specific format)
- **Notes**: Returns 0 if the path is invalid or the time cannot be retrieved

#### lastCreateTime

```cpp
int64_t lastCreateTime() const;
```
- **Function**: Get the creation time of the file/directory
- **Return Value**: Timestamp as `int64_t` (platform-specific format)
- **Notes**: Returns 0 if the path is invalid or the time cannot be retrieved. On some Unix systems, this may return the last metadata change time instead of creation time.

#### userPermission

```cpp
Permission userPermission() const;
```
- **Function**: Get the file/directory permissions for the owner (user)
- **Return Value**: `Permission` enum value
- **Notes**: Returns `P_None` if the path is invalid or permissions cannot be retrieved

#### groupPermission

```cpp
Permission groupPermission() const;
```
- **Function**: Get the file/directory permissions for the group
- **Return Value**: `Permission` enum value
- **Notes**: Returns `P_None` if the path is invalid or permissions cannot be retrieved

#### otherPermission

```cpp
Permission otherPermission() const;
```
- **Function**: Get the file/directory permissions for others (everyone else)
- **Return Value**: `Permission` enum value
- **Notes**: Returns `P_None` if the path is invalid or permissions cannot be retrieved

#### ownerName

```cpp
std::string ownerName(bool *ok = nullptr) const;
```
- **Function**: Get the file owner name (e.g., Unix UID→username, Windows SID→account name)
- **Parameter**: `ok` - Optional output parameter; set to `true` on success, `false` if the owner name cannot be resolved
- **Return Value**: Owner account name as a string; empty string if resolution fails
- **Notes**: This operation may be slow on some platforms (e.g., Windows requires active directory lookups).

#### groupName

```cpp
std::string groupName(bool *ok = nullptr) const;
```
- **Function**: Get the file group name
- **Parameter**: `ok` - Optional output parameter; set to `true` on success, `false` if the group name cannot be resolved
- **Return Value**: Group name as a string; empty string if resolution fails
- **Notes**: On Windows, there is no direct file group concept; the result may be empty or contain the owner's group.

#### operator/

```cpp
Path& operator/(const std::string& path);
```
- **Function**: Path concatenation operator
- **Parameter**: `path` - Sub-path to concatenate
- **Return Value**: Reference to self (supports chaining)
- **Example**: `path / "subdir" / "file.txt"`

#### join

```cpp
Path& join(const std::string& path);
```
- **Function**: Concatenate path (same as operator/)
- **Parameter**: `path` - Sub-path to concatenate
- **Return Value**: Reference to self

#### parent

```cpp
Path& parent();
```
- **Function**: Move to parent directory (keep trailing slash)
- **Return Value**: Reference to self
- **Example**: `/path/to/file` → `/path/to/`

#### upper

```cpp
Path& upper();
```
- **Function**: Move to parent directory (no trailing slash)
- **Return Value**: Reference to self
- **Example**: `/path/to/file` → `/path/to`

#### newPath

```cpp
Path newPath(const std::string& addition = ".") const;
```
- **Function**: Create a new `Path` by appending `addition` to the current path without modifying `*this`
- **Parameter**: `addition` - Sub-path to append (default: `"./"`)
- **Return Value**: A new `Path` object

### 5.6 Static Member Functions

#### exist

```cpp
static bool exist(const std::string& path);
```
- **Function**: Check if path exists
- **Parameter**: `path` - Path string
- **Return Value**: `true` means exists

#### isDirectory (static)

```cpp
static bool isDirectory(const std::string& path);
```
- **Function**: Check if specified path is a directory
- **Parameter**: `path` - Path string
- **Return Value**: `true` means it is a directory

#### isFile (static)

```cpp
static bool isFile(const std::string& path);
```
- **Function**: Check if specified path is a file
- **Parameter**: `path` - Path string
- **Return Value**: `true` means it is a file

#### isSymbolLink (static)

```cpp
static bool isSymbolLink(const std::string& path);
```
- **Function**: Check if specified path is a symbolic link
- **Parameter**: `path` - Path string
- **Return Value**: `true` means it is a symbolic link

---

## 6. File Class

### 6.1 Class Overview

Cross-platform file operation class, supports file open, read, write, seek, and other operations.

### 6.2 File::Where Enum

```cpp
enum class Where : uint8_t {
    Begin,     // From file beginning
    Current,   // From current read/write position
    End        // From file end
};
```

Used with `moveTo()` to specify the seek origin.

### 6.3 Constructors

```cpp
File(const std::string& path, uint8_t open_mode = Unknown);
File(Path path, uint8_t open_mode = Unknown);
File(File&& file) noexcept;  // Move constructor
```

| Parameter | Type | Description |
|-----------|------|-------------|
| `path` | `std::string` / `Path` | File path |
| `open_mode` | `uint8_t` | Open mode (`OpenMode` enum or bitmask) |

### 6.4 Destructor

```cpp
~File();
```
- Automatically closes file handle

### 6.5 Copy Control

```cpp
File(const File&) = delete;              // Copy prohibited
File& operator=(const File&) = delete;   // Copy assignment prohibited
File& operator=(File&& file) noexcept;   // Move assignment allowed
```

### 6.6 Member Functions

#### setPath

```cpp
void setPath(const std::string& path);
void setPath(const Path& path);
```
- **Function**: Change file path
- **Parameter**: New path
- **Constraint**: Closes original file if open

#### isFile

```cpp
bool isFile() const;
```
- **Function**: Check if the path points to a regular file
- **Return Value**: `true` means it is a file

#### isNull

```cpp
bool isNull() const;
```
- **Function**: Check if the file object has no valid path
- **Return Value**: `true` means the path is empty or invalid

#### isOpen

```cpp
bool isOpen() const;
```
- **Function**: Check if file is open
- **Return Value**: `true` means open

#### open

```cpp
bool open(uint8_t open_mode);
```
- **Function**: Open file in specified mode
- **Parameter**: `open_mode` - Open mode (`OpenMode` enum or bitmask, e.g., `WriteOnly | Truncate`)
- **Return Value**: `true` means success
- **Constraint**: Closes file first if already open

#### read

```cpp
FileData read(size_t length);
```
- **Function**: Read specified length of data
- **Parameter**: `length` - Number of bytes to read
- **Return Value**: Read data (vector<uint8_t>)
- **Constraint**: File must be valid and open

#### readAll

```cpp
FileData readAll();
```
- **Function**: Read entire file content
- **Return Value**: All file data
- **Constraint**: File must be valid and open

#### readText

```cpp
std::string readText(size_t length);
```
- **Function**: Read specified length as text
- **Parameter**: `length` - Number of characters
- **Return Value**: Read string

#### readLine

```cpp
std::string readLine(size_t limit_length = 0, bool discard_new_line_char = true);
```
- **Function**: Read one line of text (until newline)
- **Parameters**:
  - `limit_length` - Maximum characters to read, 0 means no limit (default: 0)
  - `discard_new_line_char` - Whether to strip the trailing `\n` / `\r\n` (default: `true`)
- **Return Value**: Line content

#### readAllText

```cpp
std::string readAllText();
```
- **Function**: Read entire file as text
- **Return Value**: All file content

#### write (overloads)

```cpp
bool write(const FileData& data, size_t length);
bool write(const char* data, size_t length);
bool write(const std::string& string);
bool write(const FileData& data);
```
- **Function**: Write data to file
- **Parameter**: 
  - `data` - Data to write
  - `length` - Write length (some overloads)
- **Return Value**: `true` means success
- **Constraint**: File must be opened in write mode

#### writeLine

```cpp
bool writeLine(const std::string& string);
```
- **Function**: Write one line of text (automatically adds CRLF)
- **Parameter**: `string` - Line content
- **Return Value**: `true` means success

#### close

```cpp
void close();
```
- **Function**: Close file
- **Return Value**: None

#### isEOF

```cpp
bool isEOF() const;
```
- **Function**: Check if end of file is reached
- **Return Value**: `true` means end reached

#### moveToStart

```cpp
void moveToStart();
```
- **Function**: Move read/write position to file start

#### moveToEnd

```cpp
void moveToEnd();
```
- **Function**: Move read/write position to file end

#### moveTo

```cpp
void moveTo(int64_t move_distance, Where where = Where::Begin);
```
- **Function**: Move read/write position by `move_distance` relative to `where`
- **Parameters**:
  - `move_distance` - Byte offset (can be negative)
  - `where` - Seek origin (`Begin`, `Current`, or `End`; default: `Begin`)
- **Example**: `file.moveTo(0, File::Where::End);` moves to the end.

#### moveFromBegin

```cpp
void moveFromBegin(size_t move_distance);
```
- **Function**: Move read/write position forward from the file beginning
- **Parameter**: `move_distance` - Number of bytes from start

#### flush

```cpp
bool flush();
```
- **Function**: Flush buffered write data to disk
- **Return Value**: `true` means success

#### Stream Operators (operator<<)

```cpp
File& operator<<(const std::string& data);
File& operator<<(const char* data);
File& operator<<(const FileData& data);
```
- **Function**: Stream-style write to file
- **Parameter**: Data to write
- **Return Value**: Reference to `*this` (supports chaining)
- **Example**: `file << "Hello" << " " << "World";`

#### Stream Operators (operator>)

```cpp
File& operator>(std::string& data);
File& operator>(char& data);
File& operator>(uint8_t& data);
```
- **Function**: Stream-style read a piece of data into `data`
- **Parameter**: Destination variable (string, single char, or single byte)
- **Return Value**: Reference to `*this`
- **Notes**: Behaviour differs per type — `std::string` reads a line; `char`/`uint8_t` read a single byte.

#### Stream Operators (operator>>)

```cpp
File& operator>>(std::string& data);
File& operator>>(FileData& data);
```
- **Function**: Stream-style read bulk data into `data`
- **Parameter**: Destination variable
- **Return Value**: Reference to `*this`
- **Notes**: `std::string` overload reads a whitespace-delimited token; `FileData` reads a block.

#### fileSize

```cpp
size_t fileSize() const;
```
- **Function**: Get file size
- **Return Value**: File size in bytes

#### path

```cpp
std::string path() const;
```
- **Function**: Get file path
- **Return Value**: Full path string

#### fileName

```cpp
std::string fileName() const;
```
- **Function**: Get file name
- **Return Value**: File name (with extension)

---

## 7. Usage Examples

### 7.1 Path Class Usage Example

```cpp
#include "OS/File.hpp"
#include <iostream>

int main() {
    Tiny::OS::Path path("./test.txt");
    
    if (path.isValid()) {
        std::cout << "Full path: " << path.path() << std::endl;
        std::cout << "File name: " << path.shortFileName() << std::endl;
        std::cout << "Extension: " << path.extensionName() << std::endl;
        std::cout << "File size: " << path.fileSize() << " bytes" << std::endl;
        std::cout << "Owner: " << path.ownerName() << std::endl;
    }
    
    // Path concatenation
    Tiny::OS::Path base("/home/user");
    base / "documents" / "file.txt";
    std::cout << "Concatenated: " << base.path() << std::endl;
    
    // Refresh metadata after external change
    path.reset();
    
    // Static check
    if (Tiny::OS::Path::exist("/etc/passwd")) {
        std::cout << "File exists" << std::endl;
    }
    
    return 0;
}
```

### 7.2 File Class Usage Example

```cpp
#include "OS/File.hpp"
#include <iostream>

int main() {
    // Write file (create or truncate if exists)
    {
        Tiny::OS::File file("test.txt", Tiny::OS::WriteOnly | Tiny::OS::Truncate);
        if (file.isOpen()) {
            file.writeLine("Hello, World!");
            file.write("Second line\r\n");
            file.flush();
        }
    }  // File automatically closes
    
    // Append to existing file
    {
        Tiny::OS::File file("test.txt", Tiny::OS::Append);
        if (file.isOpen()) {
            file.writeLine("Appended line");
        }
    }
    
    // Read file
    {
        Tiny::OS::File file("test.txt", Tiny::OS::ReadOnly);
        if (file.isOpen()) {
            std::string content = file.readAllText();
            std::cout << content << std::endl;
        }
    }
    
    // Binary read/write with seek
    {
        Tiny::OS::File file("data.bin", Tiny::OS::ReadWrite | Tiny::OS::Truncate);
        if (file.isOpen()) {
            Tiny::OS::FileData data = {0x01, 0x02, 0x03, 0x04};
            file.write(data);
            
            file.moveTo(0, Tiny::OS::File::Where::Begin);
            auto read_data = file.read(4);

            // Stream operators
            file.moveToStart();
            file << "streaming";
            file.moveToStart();
            std::string s;
            file >> s;
        }
    }
    
    return 0;
}
```

### 7.3 File Move Example

```cpp
#include "OS/File.hpp"

int main() {
    Tiny::OS::File file("source.txt", Tiny::OS::ReadOnly);
    
    // Move to another path
    file.setPath("destination.txt");
    file.open(Tiny::OS::WriteOnly | Tiny::OS::Truncate);
    file.write("New content");
    
    return 0;
}
```

### 7.4 Size Unit Literal and DataUnit Example

```cpp
#include "OS/File.hpp"
#include <iostream>

int main() {
    using namespace Tiny::OS;

    // Use user-defined literals for decimal vs binary factors
    size_t a = 1000_K;   // 1,000,000 bytes  (decimal kilo)
    size_t b = 1024_KB;  // 1,048,576 bytes  (binary Kibi)

    // Convert between DataUnits
    DataUnit unit;
    long double value = autoConvertDataSize(2'147'483'648, unit);
    std::cout << "Size: " << value << " " << dataUnitName(unit) << std::endl;  // "Size: 2 GB"
}
```

---

## 8. Notes

### 8.1 File Handle Management

- `File` class prohibits copying, use move semantics for transfer
- Destructor automatically closes file
- Explicitly call `close()` to release resources early
- Call `flush()` after writes when you need data persisted before the handle is closed

### 8.2 Path Handling

- Windows and Unix path separators are automatically handled
- Supports absolute and relative paths
- Path concatenation automatically adds separators

### 8.3 Open Modes

| Mode | Value | Description | File Not Exists | File Exists |
|------|-------|-------------|-----------------|-------------|
| `Unknown` | 0 | Not specified | — | — |
| `ReadOnly` | 1 | Read-only | Fail | Open |
| `WriteOnly` | 2 | Write-only | Create | Open (overwrite) |
| `ReadWrite` | 3 | Read-write | Create | Open |
| `Append` | 4 | Always write at end | Create | Open (append) |
| `Truncate` | 8 | Bitmask: truncate on open | Create (empty) | Open then truncate to empty |

`Truncate` is a bit flag and may be combined with `WriteOnly` / `ReadWrite` via `|`, e.g. `WriteOnly | Truncate`.

### 8.4 Size Literals vs DataUnit Enum

| Kind | Literals (`operator""`) | DataUnit enum |
|------|-------------------------|---------------|
| Decimal (SI) | `_K` = 1000, `_M` = 10⁶, `_G` = 10⁹, `_T` = 10¹² | — |
| Binary (IEC) | `_KB` = 1024, `_MB` = 1024², `_GB` = 1024³, `_TB` = 1024⁴ | `KB`, `MB`, `GB`, `TB` (all binary, base 1024) |

The `DataUnit` enum and `convertDataSize` / `autoConvertDataSize` / `dataUnitName` functions all operate in binary (base 1024).

### 8.5 Error Handling

- All operations return `bool` indicating success/failure
- No exceptions thrown
- Status can be checked via `isValid()` and `isOpen()`

### 8.6 Encoding Issues

- File paths use UTF-8 encoding
- Text read/write uses system default encoding
- Binary read/write preserves raw bytes
