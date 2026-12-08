# OS::File 模块

命名空间: `Tiny::OS`

---

## 目录

1. [模块简介](#1-模块简介)
2. [头文件](#2-头文件)
3. [类型定义](#3-类型定义)
4. [枚举定义](#4-枚举定义)
5. [Path 类](#5-path-类)
6. [File 类](#6-file-类)
7. [使用示例](#7-使用示例)
8. [注意事项](#8-注意事项)

---

## 1. 模块简介

`OS::File` 模块提供跨平台的文件与路径操作功能，包含两个核心类：

- **Path 类**: 路径处理，支持路径解析、类型检测、路径拼接等
- **File 类**: 文件操作，支持打开、读取、写入、定位等

---

## 2. 头文件

```cpp
// CMake 方式
#include <Tiny/OS/File.hpp>
// 直接复制源代码方式
#include "OS/File.hpp"
```

---

## 3. 类型定义

```cpp
using FileData = std::vector<uint8_t>;
```

**说明**: 文件数据的字节数组类型，用于二进制读写。

---

## 4. 枚举定义

### 4.1 FileType 枚举

```cpp
enum class FileType : uint8_t {
    Unknown,      // 未知类型
    Directory,    // 目录
    File,         // 普通文件
    SymbolLink,   // 符号链接
    Device,       // 设备文件
    Socket        // 套接字
};
```

| 枚举值 | 数值 | 说明 |
|--------|------|------|
| `Unknown` | 0 | 路径无效或无法识别 |
| `Directory` | 1 | 目录/文件夹 |
| `File` | 2 | 普通文件 |
| `SymbolLink` | 3 | 符号链接/快捷方式 |
| `Device` | 4 | 设备文件 |
| `Socket` | 5 | 套接字文件 |

### fileTypeName 函数

```cpp
inline const char* fileTypeName(FileType type);
```
- **功能**: 获取文件类型名称字符串
- **参数**: `type` - 文件类型枚举值
- **返回值**: 类型名称字符串（如 "File"、"Directory"、"Symbol Link" 等）
- **示例**:
```cpp
Tiny::OS::Path path("./test.txt");
std::cout << "Type: " << Tiny::OS::fileTypeName(path.fileType()) << std::endl;
```

### 4.2 OpenMode 枚举

```cpp
enum OpenMode : uint8_t {
    Unknown   = 0,   // 未知/未指定
    ReadOnly  = 1,   // 只读模式
    WriteOnly = 2,   // 只写模式
    ReadWrite = 3,   // 读写模式
    Append    = 4,   // 追加模式
    Truncate  = 8    // 截断模式（打开时清空文件）
};
```

**组合使用**:
```cpp
uint8_t mode = Tiny::OS::ReadOnly | Tiny::OS::Append;
```

### 4.3 容量单位字面量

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

| 字面量 | 换算系数 | 示例 |
|--------|----------|------|
| `_B` | 1 | `512_B` |
| `_K` | 1000 | `5_K` |
| `_KB` | 1024 | `5_KB` |
| `_M` | 1000000 | `10_M` |
| `_MB` | 1048576 | `10_MB` |
| `_G` | 1000000000 | `2_G` |
| `_GB` | 1073741824 | `2_GB` |
| `_T` | 1000000000000 | `1_T` |
| `_TB` | 1099511627776 | `1_TB` |

### 4.4 DataUnit 枚举

```cpp
enum class DataUnit : int8_t {
    B,
    KB  = 1,
    MB  = 2,
    GB  = 3,
    TB  = 4
};
```

| 枚举值 | 数值 | 说明 |
|--------|------|------|
| `B` | 0 | 字节 |
| `KB` | 1 | 千字节（1024 字节） |
| `MB` | 2 | 兆字节（1024² 字节） |
| `GB` | 3 | 吉字节（1024³ 字节） |
| `TB` | 4 | 太字节（1024⁴ 字节） |

### convertDataSize 函数

```cpp
inline double convertDataSize(size_t size, DataUnit dst_unit, DataUnit src_unit = DataUnit::B);
```
- **功能**: 在不同单位之间转换数据大小
- **参数**:
  - `size` - 要转换的大小值
  - `dst_unit` - 目标单位
  - `src_unit` - 源单位（默认：`DataUnit::B`）
- **返回值**: 转换后的大小值
- **示例**:
```cpp
double size_in_mb = Tiny::OS::convertDataSize(1048576, Tiny::OS::DataUnit::MB);
// 返回：1.0（1048576 字节 = 1 MB）
```

### autoConvertDataSize 函数

```cpp
inline long double autoConvertDataSize(size_t size, DataUnit& result_unit);
```
- **功能**: 自动将数据大小转换为最合适的单位
- **参数**:
  - `size` - 要转换的字节大小值
  - `result_unit` - `DataUnit` 变量的引用，将被设置为合适的单位
- **返回值**: 转换后的 `long double` 类型值
- **注意事项**: 函数自动选择值 >= 1 的最大单位。如果大小超过 TB 范围，则限制为 TB。
- **示例**:
```cpp
Tiny::OS::DataUnit unit;
long double value = Tiny::OS::autoConvertDataSize(1048576, unit);
// 返回：1.0，unit 被设置为 DataUnit::MB
std::cout << "Size: " << value << " " << Tiny::OS::dataUnitName(unit) << std::endl;
```

### dataUnitName 函数

```cpp
inline const char* dataUnitName(const DataUnit& data_unit);
```
- **功能**: 获取给定 `DataUnit` 的单位名称字符串
- **参数**: `data_unit` - `DataUnit` 枚举值
- **返回值**: 单位名称字符串（"B"、"KB"、"MB"、"GB"、"TB"），无效值返回 "NaN"
- **示例**:
```cpp
const char* name = Tiny::OS::dataUnitName(Tiny::OS::DataUnit::MB);
// 返回："MB"
```

### 4.5 Permission 枚举

```cpp
enum Permission : uint8_t {
    P_None,        // 无权限
    P_Execute = 1, // 仅执行
    P_Write = 2,   // 仅写入
    P_WriteExec = 3, // 写入 + 执行
    P_Read = 4,    // 仅读取
    P_ReadExec = 5,  // 读取 + 执行
    P_ReadWrite = 6, // 读取 + 写入
    P_All = 7      // 读取 + 写入 + 执行
};
```

| 枚举值 | 数值 | 说明 |
|--------|------|------|
| `P_None` | 0 | 无权限 |
| `P_Execute` | 1 | 仅执行权限 |
| `P_Write` | 2 | 仅写入权限 |
| `P_WriteExec` | 3 | 写入 + 执行权限 |
| `P_Read` | 4 | 仅读取权限 |
| `P_ReadExec` | 5 | 读取 + 执行权限 |
| `P_ReadWrite` | 6 | 读取 + 写入权限 |
| `P_All` | 7 | 读取 + 写入 + 执行权限 |

**注意事项**: 此枚举使用位标志，其中 Read=4、Write=2、Execute=1。可以使用按位或运算组合值。

### 4.6 File::Where 枚举

```cpp
enum class Where : uint8_t {
    Begin,     // 相对于文件开头
    Current,   // 相对于当前位置
    End        // 相对于文件末尾
};
```

---

## 5. Path 类

### 5.1 类简介

跨平台路径处理类，支持路径解析、文件类型检测、路径拼接等操作。

### 5.2 构造函数

```cpp
Path();                           // 默认构造
Path(std::string path);           // 从字符串构造
Path(const Path& path);           // 拷贝构造
Path(Path&& path) noexcept;       // 移动构造
```

| 参数 | 类型 | 说明 |
|------|------|------|
| `path` | `std::string` | 路径字符串 |

### 5.3 析构函数

```cpp
~Path();
```

### 5.4 赋值运算符

```cpp
Path& operator=(const Path& path);
Path& operator=(Path&& path) noexcept;
```

### 5.5 成员函数

#### setPath

```cpp
void setPath(const std::string& path);
void setPath(const Path& path);
```
- **功能**: 设置新路径
- **参数**: 新的路径字符串或 Path 对象
- **返回值**: 无
- **注意事项**: 会重新检测路径类型

#### reset

```cpp
bool reset();
```
- **功能**: 重新解析并刷新当前路径的所有属性信息
- **返回值**: `true` 表示路径仍然有效并刷新成功

#### unset

```cpp
void unset();
```
- **功能**: 清空路径信息
- **返回值**: 无

#### path

```cpp
const std::string& path() const;
```
- **功能**: 获取完整路径
- **返回值**: 规范化后的绝对路径

#### extensionName

```cpp
std::string extensionName() const;
```
- **功能**: 获取文件扩展名
- **返回值**: 扩展名（不含点号），目录返回空字符串
- **示例**: `/path/file.txt` → `"txt"`

#### fileNameWithoutExtension

```cpp
std::string fileNameWithoutExtension() const;
```
- **功能**: 获取不含扩展名的文件名
- **返回值**: 文件名（不含扩展名）
- **示例**: `/path/file.txt` → `"file"`

#### shortFileName

```cpp
const std::string& shortFileName() const;
```
- **功能**: 获取完整文件名（含扩展名）
- **返回值**: 文件名
- **示例**: `/path/file.txt` → `"file.txt"`

#### parentDirectory

```cpp
std::string parentDirectory() const;
```
- **功能**: 获取父目录路径
- **返回值**: 父目录完整路径
- **示例**: `/path/to/file.txt` → `/path/to`

#### isValid

```cpp
bool isValid() const;
```
- **功能**: 检查路径是否有效
- **返回值**: `true` 表示路径存在且可识别

#### isDirectory

```cpp
bool isDirectory() const;
```
- **功能**: 检查是否为目录
- **返回值**: `true` 表示是目录

#### isFile

```cpp
bool isFile() const;
```
- **功能**: 检查是否为普通文件
- **返回值**: `true` 表示是普通文件

#### isSymbolLink

```cpp
bool isSymbolLink() const;
```
- **功能**: 检查是否为符号链接
- **返回值**: `true` 表示是符号链接

#### fileType

```cpp
FileType fileType() const;
```
- **功能**: 获取文件类型
- **返回值**: `FileType` 枚举值

#### fileSize

```cpp
size_t fileSize() const;
```
- **功能**: 获取文件大小
- **返回值**: 文件大小（字节），目录返回 0

#### nodeID

```cpp
size_t nodeID() const;
```
- **功能**: 获取文件/目录的节点 ID（Unix 下为 inode，Windows 下为文件索引）
- **返回值**: 节点 ID，路径无效时返回 0

#### lastAccessTime

```cpp
int64_t lastAccessTime() const;
```
- **功能**: 获取文件/目录的最后访问时间
- **返回值**: 时间戳，类型为 `int64_t`（平台特定格式，通常为 Unix 时间戳或 Windows FILETIME）
- **注意事项**: 如果路径无效或无法获取时间，返回 0

#### lastWriteTime

```cpp
int64_t lastWriteTime() const;
```
- **功能**: 获取文件/目录的最后修改时间
- **返回值**: 时间戳，类型为 `int64_t`（平台特定格式）
- **注意事项**: 如果路径无效或无法获取时间，返回 0

#### lastCreateTime

```cpp
int64_t lastCreateTime() const;
```
- **功能**: 获取文件/目录的创建时间
- **返回值**: 时间戳，类型为 `int64_t`（平台特定格式）
- **注意事项**: 如果路径无效或无法获取时间，返回 0。在某些 Unix 系统上，可能返回元数据更改时间而非创建时间。

#### userPermission

```cpp
Permission userPermission() const;
```
- **功能**: 获取文件/目录的所有者（用户）权限
- **返回值**: `Permission` 枚举值
- **注意事项**: 如果路径无效或无法获取权限，返回 `P_None`

#### groupPermission

```cpp
Permission groupPermission() const;
```
- **功能**: 获取文件/目录的组权限
- **返回值**: `Permission` 枚举值
- **注意事项**: 如果路径无效或无法获取权限，返回 `P_None`

#### otherPermission

```cpp
Permission otherPermission() const;
```
- **功能**: 获取文件/目录的其他人权限（除所有者和组之外的所有人）
- **返回值**: `Permission` 枚举值
- **注意事项**: 如果路径无效或无法获取权限，返回 `P_None`

#### ownerName

```cpp
std::string ownerName(bool *ok = nullptr) const;
```
- **功能**: 获取文件/目录的所有者用户名
- **参数**: `ok` - 可选输出参数，成功时设为 `true`
- **返回值**: 所有者用户名，路径无效或无法获取时返回空字符串
- **注意事项**: Windows 下需要通过 SID 转换，可能较慢

#### groupName

```cpp
std::string groupName(bool *ok = nullptr) const;
```
- **功能**: 获取文件/目录的所属组名称
- **参数**: `ok` - 可选输出参数，成功时设为 `true`
- **返回值**: 组名称，路径无效或无法获取时返回空字符串
- **注意事项**: Windows 下需要通过 SID 转换，可能较慢

#### uniqueID

```cpp
size_t uniqueID() const;
```
- **功能**: 获取路径的唯一标识符（库内部使用的路径 ID）
- **返回值**: 唯一 ID

#### operator/

```cpp
Path& operator/(const std::string& path);
```
- **功能**: 路径拼接运算符
- **参数**: `path` - 要拼接的子路径
- **返回值**: 自身引用（支持链式调用）
- **示例**: `path / "subdir" / "file.txt"`

#### join

```cpp
Path& join(const std::string& path);
```
- **功能**: 拼接路径（功能同 operator/）
- **参数**: `path` - 要拼接的子路径
- **返回值**: 自身引用

#### parent

```cpp
Path& parent();
```
- **功能**: 移动到父目录（保留末尾斜杠）
- **返回值**: 自身引用
- **示例**: `/path/to/file` → `/path/to/`

#### upper

```cpp
Path& upper();
```
- **功能**: 移动到上级目录（不保留斜杠）
- **返回值**: 自身引用
- **示例**: `/path/to/file` → `/path/to`

#### newPath

```cpp
Path newPath(const std::string& addition = ".") const;
```
- **功能**: 基于当前路径创建新的 Path 对象，可附加额外路径
- **参数**: `addition` - 要附加的路径字符串（默认 `"."`，仅复制当前路径）
- **返回值**: 新的 Path 对象

### 5.6 静态成员函数

#### exist

```cpp
static bool exist(const std::string& path);
```
- **功能**: 检查路径是否存在
- **参数**: `path` - 路径字符串
- **返回值**: `true` 表示存在

#### isDirectory (static)

```cpp
static bool isDirectory(const std::string& path);
```
- **功能**: 检查指定路径是否为目录
- **参数**: `path` - 路径字符串
- **返回值**: `true` 表示是目录

#### isFile (static)

```cpp
static bool isFile(const std::string& path);
```
- **功能**: 检查指定路径是否为文件
- **参数**: `path` - 路径字符串
- **返回值**: `true` 表示是文件

#### isSymbolLink (static)

```cpp
static bool isSymbolLink(const std::string& path);
```
- **功能**: 检查指定路径是否为符号链接
- **参数**: `path` - 路径字符串
- **返回值**: `true` 表示是符号链接

---

## 6. File 类

### 6.1 类简介

跨平台文件操作类，支持文件的打开、读取、写入、定位等操作。

### 6.2 构造函数

```cpp
File(const std::string& path, uint8_t open_mode = Unknown);
File(Path path, uint8_t open_mode = Unknown);
File(File&& file) noexcept;  // 移动构造
```

| 参数 | 类型 | 说明 |
|------|------|------|
| `path` | `std::string` / `Path` | 文件路径 |
| `open_mode` | `uint8_t` | 打开模式（Unknown/ReadOnly/WriteOnly/ReadWrite/Append/Truncate） |

### 6.3 析构函数

```cpp
~File();
```
- 自动关闭文件句柄

### 6.4 拷贝控制

```cpp
File(const File&) = delete;              // 禁止拷贝
File& operator=(const File&) = delete;   // 禁止拷贝赋值
File& operator=(File&& file) noexcept;   // 允许移动赋值
```

### 6.5 成员函数

#### setPath

```cpp
void setPath(const std::string& path);
void setPath(const Path& path);
```
- **功能**: 更改文件路径
- **参数**: 新的路径
- **约束**: 文件打开时会先关闭原文件

#### isFile

```cpp
bool isFile() const;
```
- **功能**: 检查路径是否指向普通文件
- **返回值**: `true` 表示是文件

#### isNull

```cpp
bool isNull() const;
```
- **功能**: 检查文件对象是否没有有效路径
- **返回值**: `true` 表示路径为空或无效

#### isOpen

```cpp
bool isOpen() const;
```
- **功能**: 检查文件是否已打开
- **返回值**: `true` 表示已打开

#### open

```cpp
bool open(uint8_t open_mode);
```
- **功能**: 以指定模式打开文件
- **参数**: `open_mode` - 打开模式（Unknown/ReadOnly/WriteOnly/ReadWrite/Append/Truncate）
- **返回值**: `true` 表示成功
- **约束**: 文件已打开时会先关闭

#### read

```cpp
FileData read(size_t length);
```
- **功能**: 读取指定长度数据
- **参数**: `length` - 要读取的字节数
- **返回值**: 读取的数据（vector<uint8_t>）
- **约束**: 文件必须有效且已打开

#### readAll

```cpp
FileData readAll();
```
- **功能**: 读取整个文件内容
- **返回值**: 文件全部数据
- **约束**: 文件必须有效且已打开

#### readText

```cpp
std::string readText(size_t length);
```
- **功能**: 以文本形式读取指定长度
- **参数**: `length` - 字符数
- **返回值**: 读取的字符串

#### readLine

```cpp
std::string readLine(size_t limit_length = 0, bool discard_new_line_char = true);
```
- **功能**: 读取一行文本（到换行符为止）
- **参数**:
  - `limit_length` - 最大读取字符数，0 表示无限制（默认值：0）
  - `discard_new_line_char` - 是否丢弃换行符（默认：`true`）
- **返回值**: 行内容

#### readAllText

```cpp
std::string readAllText();
```
- **功能**: 以文本形式读取整个文件
- **返回值**: 文件全部内容

#### write (重载)

```cpp
bool write(const FileData& data, size_t length);
bool write(const char* data, size_t length);
bool write(const std::string& string);
bool write(const FileData& data);
```
- **功能**: 写入数据到文件
- **参数**: 
  - `data` - 要写入的数据
  - `length` - 写入长度（部分重载）
- **返回值**: `true` 表示成功
- **约束**: 文件必须以写模式打开

#### writeLine

```cpp
bool writeLine(const std::string& string);
```
- **功能**: 写入一行文本（自动添加换行符）
- **参数**: `string` - 行内容
- **返回值**: `true` 表示成功

#### close

```cpp
void close();
```
- **功能**: 关闭文件
- **返回值**: 无

#### isEOF

```cpp
bool isEOF() const;
```
- **功能**: 检查是否到达文件末尾
- **返回值**: `true` 表示已到末尾

#### moveToStart

```cpp
void moveToStart();
```
- **功能**: 移动读写位置到文件开头

#### moveToEnd

```cpp
void moveToEnd();
```
- **功能**: 移动读写位置到文件末尾

#### moveTo

```cpp
void moveTo(int64_t move_distance, Where where = Where::Begin);
```
- **功能**: 移动读写位置到指定偏移处
- **参数**: 
  - `move_distance` - 偏移量（字节），可正可负
  - `where` - 偏移基准位置（默认 `Where::Begin`）
- **说明**: 这是更灵活的定位方法，支持从文件开头、当前位置或文件末尾进行偏移

#### moveFromBegin

```cpp
void moveFromBegin(size_t move_distance);
```
- **功能**: 从文件开头移动读写位置指定字节数
- **参数**: `move_distance` - 从开头开始的偏移量（字节，非负）
- **说明**: 等效于 `moveTo(move_distance, Where::Begin)`

#### flush

```cpp
bool flush();
```
- **功能**: 刷新文件缓冲区，确保写入的数据落盘
- **返回值**: `true` 表示成功

#### operator<< (写入流重载)

```cpp
File& operator<<(const std::string& data);
File& operator<<(const char* data);
File& operator<<(const FileData& data);
```
- **功能**: 流式写入数据到文件
- **参数**: 要写入的字符串、C 字符串或二进制数据
- **返回值**: 当前 File 对象引用（支持链式调用）
- **示例**:
```cpp
file << "Hello" << " " << "World!";
file << Tiny::OS::FileData{0x00, 0xFF};
```

#### operator> (读取单个元素)

```cpp
File& operator>(std::string& data);
File& operator>(char& data);
File& operator>(uint8_t& data);
```
- **功能**: 流式读取单个元素
- **参数**: 输出参数，接收读取的数据
- **返回值**: 当前 File 对象引用

#### operator>> (读取流重载)

```cpp
File& operator>>(std::string& data);
File& operator>>(FileData& data);
```
- **功能**: 流式读取数据
- **参数**: 输出参数，接收读取的数据
- **返回值**: 当前 File 对象引用
- **说明**: `operator>>(std::string&)` 通常读取到空格/换行符为止；`operator>>(FileData&)` 读取剩余全部字节

#### fileSize

```cpp
size_t fileSize() const;
```
- **功能**: 获取文件大小
- **返回值**: 文件大小（字节）

#### path

```cpp
std::string path() const;
```
- **功能**: 获取文件路径
- **返回值**: 完整路径字符串

#### fileName

```cpp
std::string fileName() const;
```
- **功能**: 获取文件名
- **返回值**: 文件名（含扩展名）

---

## 7. 使用示例

### 7.1 Path 类使用示例

```cpp
#include "OS/File.hpp"
#include <iostream>

int main() {
    Tiny::OS::Path path("./test.txt");
    
    if (path.isValid()) {
        std::cout << "完整路径: " << path.path() << std::endl;
        std::cout << "文件名: " << path.shortFileName() << std::endl;
        std::cout << "扩展名: " << path.extensionName() << std::endl;
        std::cout << "文件大小: " << path.fileSize() << " bytes" << std::endl;
        std::cout << "节点 ID: " << path.nodeID() << std::endl;
        
        std::string owner;
        bool ok;
        owner = path.ownerName(&ok);
        if (ok) std::cout << "所有者: " << owner << std::endl;
    }
    
    // 路径拼接
    Tiny::OS::Path base("/home/user");
    base / "documents" / "file.txt";
    std::cout << "拼接后: " << base.path() << std::endl;
    
    // 创建新路径
    Tiny::OS::Path new_path = base.newPath("/other.txt");
    
    // 静态检查
    if (Tiny::OS::Path::exist("/etc/passwd")) {
        std::cout << "文件存在" << std::endl;
    }
    
    return 0;
}
```

### 7.2 File 类使用示例

```cpp
#include "OS/File.hpp"
#include <iostream>

int main() {
    // 写入文件
    {
        Tiny::OS::File file("test.txt", Tiny::OS::WriteOnly);
        if (file.isOpen()) {
            file.writeLine("Hello, World!");
            file.write("Second line\r\n");
            file.flush();  // 确保数据落盘
        }
    }  // 文件自动关闭
    
    // 读取文件
    {
        Tiny::OS::File file("test.txt", Tiny::OS::ReadOnly);
        if (file.isOpen()) {
            std::string content = file.readAllText();
            std::cout << content << std::endl;
        }
    }
    
    // 二进制读写
    {
        Tiny::OS::File file("data.bin", Tiny::OS::ReadWrite);
        if (file.isOpen()) {
            Tiny::OS::FileData data = {0x01, 0x02, 0x03, 0x04};
            file.write(data);
            
            file.moveToStart();
            auto read_data = file.read(4);
        }
    }
    
    // 使用流操作符
    {
        Tiny::OS::File file("stream.txt", Tiny::OS::WriteOnly);
        file << "Stream " << "write " << "test";
    }
    {
        Tiny::OS::File file("stream.txt", Tiny::OS::ReadOnly);
        Tiny::OS::FileData buf;
        file >> buf;
    }
    
    // 灵活定位
    {
        Tiny::OS::File file("seek.txt", Tiny::OS::ReadWrite);
        file.moveTo(10);                      // 从开头偏移 10
        file.moveTo(-5, Tiny::OS::File::Where::End);   // 从末尾倒数 5
        file.moveTo(3, Tiny::OS::File::Where::Current); // 从当前位置前进 3
        file.moveFromBegin(0);                 // 回到开头
    }
    
    return 0;
}
```

### 7.3 容量单位使用示例

```cpp
#include "OS/File.hpp"
#include <iostream>

int main() {
    using namespace Tiny::OS;
    
    // 使用字面量
    size_t size1 = 512_B;
    size_t size2 = 4_KB;      // 4 * 1024
    size_t size3 = 2_MB;      // 2 * 1048576
    size_t size4 = 1_GB;      // 1 * 1073741824
    size_t size5 = 10_K;      // 10 * 1000 (十进制)
    size_t size6 = 5_M;       // 5 * 1000000 (十进制)
    
    // 单位转换
    DataUnit unit;
    long double val = autoConvertDataSize(size3, unit);
    std::cout << size3 << " bytes = " << val << " " << dataUnitName(unit) << std::endl;
    
    return 0;
}
```

---

## 8. 注意事项

### 8.1 文件句柄管理

- `File` 类禁止拷贝，使用移动语义传递
- 析构函数自动关闭文件
- 显式调用 `close()` 可提前释放资源
- 调用 `flush()` 可强制将缓冲区数据写入磁盘

### 8.2 路径处理

- Windows 和 Unix 路径分隔符自动处理
- 支持绝对路径和相对路径
- 路径拼接自动添加分隔符
- `nodeID()` 在文件移动/重命名后可能改变

### 8.3 打开模式

| 模式 | 说明 | 文件不存在 | 文件已存在 |
|------|------|------------|------------|
| `ReadOnly` | 只读 | 失败 | 打开 |
| `WriteOnly` | 只写 | 创建 | 清空 |
| `ReadWrite` | 读写 | 创建 | 打开 |
| `Append` | 追加 | 创建 | 追加 |
| `Truncate` | 截断 | 创建 | 清空 |

**注意**: `Truncate` 可以与其他模式组合使用，例如 `WriteOnly | Truncate` 或 `ReadWrite | Truncate`。

### 8.4 错误处理

- 所有操作返回 `bool` 指示成功/失败
- 不抛出异常
- 可通过 `isValid()` 和 `isOpen()` 检查状态
- `readLine()` 的参数 `discard_new_line_char` 默认为 `true`，会丢弃换行符

### 8.5 编码问题

- 文件路径使用 UTF-8 编码
- 文本读写使用系统默认编码
- 二进制读写保持原始字节

### 8.6 容量单位说明

- `_K`/`_M`/`_G`/`_T` 为十进制单位（1000 进制），对应 SI 标准
- `_KB`/`_MB`/`_GB`/`_TB` 为二进制单位（1024 进制），对应 IEC 标准
- `DataUnit` 枚举使用 `B`/`KB`/`MB`/`GB`/`TB`，全部为 1024 进制
