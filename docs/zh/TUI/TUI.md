# TUI 模块

命名空间: `Tiny::TUI`

---

## 目录

1. [模块概述](#1-模块概述)
2. [头文件](#2-头文件)
3. [U8Code 命名空间](#3-u8code-命名空间)
4. [辅助函数与常量](#4-辅助函数与常量)
5. [数据结构](#5-数据结构)
6. [枚举定义](#6-枚举定义)
7. [Terminal 类](#7-terminal-类)
8. [TermBuffer 类](#8-termbuffer-类)
9. [TStyle 命名空间](#9-tstyle-命名空间)
10. [Format 命名空间](#10-format-命名空间)
11. [使用示例](#11-使用示例)
12. [注意事项](#12-注意事项)
13. [如何在 Linux 控制台下使用 GPM 库](#13-如何在-linux-控制台下使用-gpm-库)

---

## 1. 模块概述

`TUI` 模块提供终端用户界面功能，包括：

- **终端控制**: 原始模式切换、屏幕清除、光标定位与移动
- **颜色与样式**: ANSI 16 色、RGB 真彩色、粗体、下划线、斜体等文本属性
- **输入处理**: 原始模式按键读取、特殊键解析、鼠标事件捕获
- **双缓冲渲染**: `TermBuffer` 提供高效的离屏绘制，`present()` 时一次性输出
- **UTF-8 完整支持**: 字符串宽度计算、按显示宽度截取子串、CJK 字符占 2 列
- **格式化输出**: 自研轻量级 format，支持宽度、对齐、填充、进制等

模块通过条件编译同时支持 Windows 和类 Unix 系统（Linux、macOS）。

---

## 2. 头文件

### 2.1 包含关系

```
Tiny.hpp
  └─ TUI/Terminal.hpp
       ├─ (平台检测)
       └─ Format.hpp          // Terminal.hpp 末尾 #include
  └─ TUI/Renderer.hpp         // 单独 include
       └─ TUI/Terminal.hpp
```

### 2.2 引入方式

```cpp
// CMake 方式
#include <Tiny/TUI/Terminal.hpp>   // 主入口：Terminal + U8Code + 枚举/结构体
#include <Tiny/TUI/Renderer.hpp>   // TermBuffer 类
#include <Tiny/TUI/Format.hpp>     // Format 命名空间（Terminal.hpp 已自动包含）

// 直接源码复制方式
#include "TUI/Terminal.hpp"
#include "TUI/Renderer.hpp"
```

**p.s: 如果只使用 `Terminal` 类做简单输出，包含 `Terminal.hpp` 即可。**

### 2.3 平台宏定义

- `TINY_CPP_MY_OS_WINDOWS` — 启用 Windows 终端支持
- `TINY_CPP_MY_OS_UNIX` — 启用 Unix 终端支持（Linux、macOS 等）
- `TINY_CPP_USE_GPM` — 在 Linux 下启用 GPM 鼠标库（配合 Unix）

如果未显式定义，模块会根据 `_WIN32`、`_WIN64`、`__APPLE__`、`__linux__`、`__unix__` 自动检测平台。

---

## 3. U8Code 命名空间

`Tiny::U8Code` 命名空间提供 UTF-8 字符串处理工具，定义在 `Terminal.hpp` 中。

### 3.1 宽字符串转换

```cpp
// Windows 版本（带 codepage 参数，默认 65001 = UTF-8）
std::wstring string2Wide(const std::string& str, uint32_t codepage = 65001);
std::string wide2String(const std::wstring& str, uint32_t codepage = 65001);

// Unix 版本
std::wstring string2Wide(const std::string& str);
std::string wide2String(const std::wstring& str);
```

### 3.2 UTF-8 工具函数

#### splitFront

```cpp
std::string splitFront(const char* data);
```

- **功能**: 提取 UTF-8 字符串的第一个字符（支持 1~4 字节）
- **参数**: `data` - UTF-8 字符串起始指针
- **返回值**: 第一个字符（可能多字节）

#### splitUTF8

```cpp
std::vector<std::string> splitUTF8(const char* data, size_t* display_size = nullptr);
```

- **功能**: 将 UTF-8 字符串分割为字符数组
- **参数**:
  - `data` - UTF-8 字符串
  - `display_size` - 可选输出参数，返回总显示宽度（CJK 计 2）
- **返回值**: 分割后的 UTF-8 字符数组

#### calcStrDisplayWidth

```cpp
size_t calcStrDisplayWidth(const std::string& str);
```

- **功能**: 计算 UTF-8 字符串的终端显示宽度（列数）
- **规则**: ASCII 字符占 1 列，CJK 等宽字符占 2 列，控制字符不计入
- **返回值**: 总显示列数

#### calcDisplaySize

```cpp
size_t calcDisplaySize(const std::string& str);
```

- **功能**: 计算 UTF-8 字符串的显示大小（底层实现，被 `Format` 格式化使用）

#### subUTF8

```cpp
std::string subUTF8(const char* data, size_t display_count, size_t offset = 0,
                    size_t* result_display_count = nullptr);
```

- **功能**: 按**显示宽度**截取 UTF-8 子串
- **参数**:
  - `data` - 源 UTF-8 字符串
  - `display_count` - 要截取的显示列数
  - `offset` - 起始显示列偏移（默认：0）
  - `result_display_count` - 可选输出：实际截取的显示列数
- **返回值**: 截取后的 UTF-8 子串（不会切断多字节字符）

#### lastCharCount

```cpp
size_t lastCharCount(const std::string& buf);
```

- **功能**: 获取缓冲区中最后一个 UTF-8 字符的**字节长度**（用于退格键正确处理）
- **返回值**: 1~4 的正整数

---

## 4. 辅助函数与常量

### 4.1 getKeyName

```cpp
const char* getKeyName(const uint8_t& KEY, const uint8_t& SP);
```

- **功能**: 根据 `Keys` 键码和 `SP_Keys` 特殊键返回可读名称
- **参数**:
  - `KEY` - 按键码（Keys 枚举值或 ASCII）
  - `SP` - 特殊键类型（SP_Keys 枚举值）
- **返回值**: 按键名称字符串，例如 `"Enter"`、`"F1"`、`"a"`

### 4.2 getMouseName

```cpp
const char* getMouseName(const SP_Mouse& SP);
```

- **功能**: 获取鼠标事件的可读名称
- **参数**: `SP` - 鼠标事件类型（SP_Mouse 枚举）
- **返回值**: 事件名称字符串

### 4.3 isPointInRect

```cpp
bool isPointInRect(const Position& point, const Position& start_pos, const Position& end_pos);
bool isPointInRect(const Position& point, const Position& start_pos, const Size& size);
```

- **功能**: 判断点是否位于矩形内（含边界）
- **参数**:
  - `point` - 待判断的位置点
  - `start_pos` - 矩形左上角
  - `end_pos` - 矩形右下角（第一个重载）
  - `size` - 矩形尺寸（第二个重载）
- **返回值**: `true` 表示点在矩形内

### 4.4 constexpr 按键匹配函数

编译期常量函数，用于判断按键是否属于某一类：

```cpp
constexpr bool KEY_BACKSPACE(uint8_t key);   // key == KEY_BK(8) || key == KEY_DEL(127)
constexpr bool KEY_ENTER(uint8_t key);       // key == KEY_CR(13) || key == KEY_LF(10)
constexpr bool KEY_RETURN(uint8_t key);      // 同 KEY_ENTER
constexpr bool KEY_CONFIRM(uint8_t key);     // key == KEY_SPACE(32) || KEY_CR || KEY_LF
constexpr bool KEY_CANCEL(uint8_t key);      // key == KEY_BK || KEY_DEL || KEY_ESC(27)
```

---

## 5. 数据结构

### 5.1 Size 结构体

```cpp
struct Size {
    uint32_t width;   // 宽度（列数）
    uint32_t height;  // 高度（行数）

    Size();                         // {0, 0}
    Size(uint32_t width, uint32_t height);

    bool operator==(const Size& other) const;
    bool operator!=(const Size& other) const;
    bool isEqual(const Size& other) const;       // 总面积相同
    int8_t compare(const Size& other) const;     // 小返回 1，大返回 -1，相等返回 0

    Size& operator+(const Size& other);          // 原地修改
    Size& operator+=(const Size& other);
    Size& operator-(const Size& other);
    Size& operator-=(const Size& other);
    Size& operator*(uint32_t value);
    Size& operator*=(uint32_t value);
};
```

### 5.2 Position 结构体

```cpp
struct Position {
    uint32_t row;      // 行号（0-based）
    uint32_t column;   // 列号（0-based）

    Position();                         // {0, 0}
    Position(uint32_t row, uint32_t column);
    Position(const Size& size);         // row = height, column = width

    Position calcEndPos(const Size& size) const;  // row+size.height, column+size.width

    bool operator==(const Position& other) const;
    bool operator!=(const Position& other) const;
    int8_t compare(const Position& other) const;
    void swap(Position& other) noexcept;

    Position& operator+(const Position& other);
    Position& operator+=(const Position& other);
    Position& operator-(const Position& other);
    Position& operator-=(const Position& other);
};
```

### 5.3 RGB 结构体

定义在 `Renderer.hpp` 中。

```cpp
struct RGB {
    uint8_t r, g, b;

    RGB();                         // {0, 0, 0}
    RGB(uint8_t r, uint8_t g, uint8_t b);
    RGB(uint32_t code);            // 从 0xRRGGBB 打包值构造

    bool operator==(const RGB& other) const;
    bool operator!=(const RGB& other) const;

    uint32_t toHex() const;        // 打包为 0xRRGGBB
    void set(uint32_t code);       // 从打包值赋值
};
```

### 5.4 TermStyle 结构体

定义在 `Renderer.hpp` 中，表示单个单元格的样式。

```cpp
struct TermStyle {
    enum Property : uint8_t {
        Bolder        = 1,
        Dark          = 2,
        Italic        = 4,
        Underline     = 8,
        Blinking      = 16,
        Reverse       = 32,
        Strikethrough = 64
    };

    enum Intensity : uint8_t {
        Back = 1,   // 背景色应用
        Fore = 2    // 前景色应用
    };

    uint8_t property;      // 属性位掩码（Property 的按位或）
    bool    used_rgb;      // true = 使用 rgb 字段；false = 使用 color 字段
    union {
        struct { Color bg; Color fg; } color;    // ANSI 16 色
        struct { RGB   bg; RGB   fg; } rgb;     // RGB 真彩色
    } colors;
    uint8_t intensity;     // Intensity 位掩码，默认 Fore

    TermStyle();
    bool operator==(const TermStyle& other) const;
    bool operator!=(const TermStyle& other) const;
    bool isDefault() const;  // 是否为默认样式
    void reset();            // 重置为默认样式
};
```

### 5.5 Border 结构体

定义在 `Renderer.hpp` 中，用于 `TermBuffer::drawBorder()`。

```cpp
struct Border {
    Utf8Char left_top;      // 左上角字符
    Utf8Char left;          // 左侧边框字符
    Utf8Char left_bottom;   // 左下角字符
    Utf8Char right_top;     // 右上角字符
    Utf8Char right;         // 右侧边框字符
    Utf8Char right_bottom;  // 右下角字符
    Utf8Char top;           // 上边框字符
    Utf8Char bottom;        // 下边框字符

    Border();               // 默认 "+" / "|" / "-" 风格
    void makeRect();        // 切换为 Unicode 实线框 ┌─┐│└─┘
    void makeRoundedRect(); // 切换为 Unicode 圆角框 ╭─╮│╰─╯
};
```

### 5.6 Utf8Char 类

定义在 `Renderer.hpp` 中，封装单个 UTF-8 字符。

```cpp
class Utf8Char {
public:
    Utf8Char();
    Utf8Char(const char* string, uint8_t size = 0);
    Utf8Char(char c);

    Utf8Char& operator=(const char* str) noexcept;
    Utf8Char& operator=(char c) noexcept;

    void set(char C);
    void set(const char* string, uint8_t size = 0);
    void clear();

    const char* data() const;       // 原始字节
    uint32_t size() const;          // 字节数
    uint32_t length() const;        // UTF-8 字符数（始终 1）
    uint32_t displayLength() const; // 终端显示宽度（1 或 2）
};
```

### 5.7 InputEvent 结构体

定义在 `Terminal.hpp` 中，表示键盘或鼠标输入事件。

```cpp
struct InputEvent {
    enum Type : uint8_t {
        None,
        N       = 0,   // None 别名
        Keyboard,
        Key     = 1,   // Keyboard 别名
        K       = 1,   // Keyboard 别名
        Mouse,
        M       = 2    // Mouse 别名
    } type;

    union Input {
        struct Keyboard {
            uint8_t key;           // ASCII 值或 Keys 枚举值
            uint8_t sp_key;        // SP_Keys 枚举值（特殊键，0 表示无）
            bool    is_pressed;    // 按键是否按下（仅 Windows 可捕获，其他平台始终为 true）
        } keyboard;
        struct Mouse {
            Position position;     // 鼠标位置（行列）
            SP_Mouse button;       // 鼠标按钮/事件类型
            bool     is_pressed;   // 按钮是否按下
        } mouse;
    } input;

    // 便捷成员函数
    bool hasKeyDown() const;                 // type == Keyboard && is_pressed
    bool hasMouseDown() const;               // type == Mouse && is_pressed
    const Input::Keyboard& keyboard() const; // 获取键盘事件引用
    const Input::Mouse& mouse() const;       // 获取鼠标事件引用
};
```

### 5.8 类型别名

```cpp
using KeyEvent    = InputEvent::Input::Keyboard;
using MouseEvent  = InputEvent::Input::Mouse;
using TermStyleList = std::vector<TermStyle>;
```

---

## 6. 枚举定义

### 6.1 Color 枚举

```cpp
enum class Color : uint8_t {
    Black   = 0,
    Red     = 1,
    Green   = 2,
    Yellow  = 3,
    Blue    = 4,
    Magenta = 5,
    Cyan    = 6,
    White   = 7,
    Default = 9
};
```

### 6.2 Keys 枚举（按键码）

```cpp
enum Keys : uint8_t {
    KEY_NONE        = 0,
    KEY_NULL        = 0,
    KEY_SOH         = 1,
    KEY_STX         = 2,
    KEY_ETX         = 3,
    KEY_EOT         = 4,
    KEY_ENQ         = 5,
    KEY_ACK         = 6,
    KEY_BELL        = 7,
    KEY_BK          = 8,      // 退格
    KEY_TAB         = 9,
    KEY_LF          = 10,     // 换行
    KEY_VT          = 11,
    KEY_FF          = 12,
    KEY_CR          = 13,     // 回车
    KEY_SO          = 14,
    KEY_SI          = 15,
    KEY_DLE         = 16,
    KEY_DC1         = 17,
    KEY_DC2         = 18,
    KEY_DC3         = 19,
    KEY_DC4         = 20,
    KEY_NAK         = 21,
    KEY_SYN         = 22,
    KEY_ETB         = 23,
    KEY_CAN         = 24,
    KEY_EM          = 25,
    KEY_SUB         = 26,
    KEY_ESC         = 27,
    KEY_FS          = 28,
    KEY_GS          = 29,
    KEY_RS          = 30,
    KEY_US          = 31,
    KEY_SPACE       = 32,

    KEY_DEL              = 127,
    KEY_MODIFIER_ALTER   = 128,   // Alt 修饰标志
    KEY_ALT_BACKSPACE    = 136,
    KEY_ALT_ENTER        = 141,
    KEY_ALT_SPACE        = 160,
    KEY_SPECIAL          = 255,   // 特殊键前缀

    // Ctrl+X 别名（值 1~26）
    KEY_CTRL_A = 1, KEY_CTRL_B = 2, /* ... */ KEY_CTRL_Z = 26
};
```

**判断按键类型的便捷函数**: 见 [4.4 constexpr 按键匹配函数](#44-constexpr-按键匹配函数)

### 6.3 SP_Keys 枚举（特殊键）

```cpp
enum SP_Keys : uint8_t {
    SP_KEY_UNKNOWN,
    SP_KEY_NONE         = 0,
    SP_KEY_SHIFT_TAB    = 73,
    SP_KEY_SHIFT_ENTER  = 77,
    SP_KEY_F1           = 128,
    SP_KEY_F2,
    SP_KEY_F3,
    SP_KEY_F4,
    SP_KEY_F5,
    SP_KEY_F6,
    SP_KEY_F7,
    SP_KEY_F8,
    SP_KEY_F9,
    SP_KEY_F10,
    SP_KEY_F11,
    SP_KEY_F12,
    SP_KEY_INSERT,
    SP_KEY_DELETE,
    SP_KEY_HOME,
    SP_KEY_END,
    SP_KEY_PAGE_UP,
    SP_KEY_PAGE_DOWN,
    SP_KEY_CENTER,
    SP_KEY_UP,
    SP_KEY_LEFT,
    SP_KEY_DOWN,
    SP_KEY_RIGHT,
    SP_KEY_PRINTSCR,
    SP_KEY_CTRL,
    SP_KEY_SHIFT,
    SP_KEY_ALT,
    SP_KEY_CAPSLOCK,
    SP_KEY_NUMLOCK,
    SP_KEY_SCROLL_LOCK,
};
```

### 6.4 SP_Mouse 枚举（鼠标事件）

```cpp
enum SP_Mouse : uint8_t {
    SP_MOUSE_UNKNOWN,
    SP_MOUSE_LEFT_BUTTON,
    SP_MOUSE_MIDDLE_BUTTON,
    SP_MOUSE_RIGHT_BUTTON,
    SP_MOUSE_WHEEL_UP,
    SP_MOUSE_WHEEL_DOWN,
    SP_MOUSE_MOVED,
    SP_MOUSE_RELEASE,
    // 别名（相同值，便于已有代码）
    MOUSE_UNKNOWN       = 0,
    MOUSE_LEFT_BUTTON   = 1,
    MOUSE_MIDDLE_BUTTON = 2,
    MOUSE_RIGHT_BUTTON  = 3,
    MOUSE_WHEEL_UP      = 4,
    MOUSE_WHEEL_DOWN    = 5,
    MOUSE_MOVED         = 6,
    MOUSE_RELEASE       = 7
};
```

---

## 7. Terminal 类

### 7.1 类概述

`Terminal` 是一个**纯静态接口**类，通过 `Terminal::xxx()` 调用。所有方法都是 `static`，同时支持通过 `self()` / `print()` / `perror()` 返回引用后使用 `operator<<` 链式输出。

**平台说明**：
- **Windows**: 使用 Win32 Console API
- **Unix**: 使用 ANSI 转义序列 + termios
- **原始模式**：需手动处理回显、回车换行、特殊键等

### 7.2 原始模式控制

```cpp
static bool enterRawMode();
```
进入原始模式（禁用行缓冲、回显、信号处理）。成功返回 `true`。

```cpp
static bool leaveRawMode();
```
退出原始模式，恢复终端到调用 `enterRawMode` 前的状态。成功返回 `true`。

```cpp
static bool isInRawMode();
```
返回当前是否处于原始模式。

### 7.3 屏幕信息

```cpp
static Size screenSize();
```
返回终端屏幕尺寸（列数 × 行数）。

```cpp
static Position cursorPosition();
```
查询当前光标位置（0-based）。

### 7.4 输出函数

#### print / printW

```cpp
static bool print(char ch);
static bool printW(wchar_t ch);
static bool print(const std::string& text);
static bool print(const char* text, size_t size);
static bool printW(const std::wstring& text);
static bool printW(const wchar_t* text, size_t size);
```

输出单个字符或文本，**不自动换行**。成功返回 `true`。

#### printLine / printLineW

```cpp
static bool printLine(const std::string& text = {});
static bool printLineW(const std::wstring& text = {});
```

输出文本后自动换行。参数为空字符串时相当于只输出一个换行。

#### printFormat / formatString

```cpp
template<typename ... Args>
static bool printFormat(const char* format, Args... args);

template<typename ... Args>
static std::string formatString(const char* format, Args... args);
```

**format 字符串语法**（详见 [Format 命名空间](#10-format-命名空间)）：
- `{}` — 占位符
- `{:>10}` — 宽度 10，右对齐
- `{:<10}` — 宽度 10，左对齐
- `{:^10}` — 宽度 10，居中
- `{:#010x}` — 十六进制（带前缀 `0x`），宽度 10，前导零填充
- `{:#5b}` — 二进制
- `{:.2f}` — 浮点数，保留 2 位小数
- `{:*>10}` — 指定填充字符 `*`

`printFormat` 直接输出，`formatString` 返回字符串。

#### printError

```cpp
template<typename ... Args>
static bool printError(const char* format, Args... args);

static bool printError(const std::string& text);
static bool printErrorW(const std::wstring& text);
```

向 **stderr** 输出错误消息。

#### ringBell

```cpp
static bool ringBell();
```
播放终端铃声（BEL `\x07`）。

#### 运算符重载（流式输出）

```cpp
static Terminal& self();     // 获取单例引用（stdout 模式）
static Terminal& print();    // 同上，返回 stdout 模式单例
static Terminal& perror();   // 返回 stderr 模式单例

Terminal& operator<<(bool expr);
Terminal& operator<<(const wchar_t* expr);
template<typename T>
Terminal& operator<<(const T& expr);
Terminal& operator<<(Terminal&);

static std::string endl();   // 返回换行符序列（与平台无关的换行符）
```

**使用示例**:
```cpp
// 向 stdout 链式输出
Terminal::self() << "Hello " << 42 << "\n";

// 使用 endl 输出换行
Terminal::print() << "一行文本" << Terminal::endl();

// 混合样式
using namespace Tiny::TUI::TStyle;
Terminal::print() << fg(Color::Green) << bold() << "绿色粗体文本" << reset();
```

### 7.5 屏幕控制

```cpp
static bool clearScreen();              // 清屏，光标移到 (0, 0)
static bool clearInRow(uint8_t row);    // 清除指定行的内容
static bool flushScreen();              // 刷新屏幕缓冲区
```

### 7.6 光标移动

```cpp
static bool moveCursor(Position position);
static bool moveCursor(uint32_t row, uint32_t column);
static bool moveUpCursor(uint32_t rows = 1);
static bool moveDownCursor(uint32_t rows = 1);
static bool moveLeftCursor(uint32_t cols = 1);
static bool moveRightCursor(uint32_t cols = 1);
```

### 7.7 滚动区域

```cpp
static bool setScrollRegion(uint32_t row_start, uint32_t row_end);
static bool resetScrollRegion();
```

设置终端的可滚动行范围（`row_start` ≤ 光标所在行 ≤ `row_end`）。重置则恢复整个屏幕。

### 7.8 输入函数

#### readLine / readLineW

```cpp
static std::string readLine();
static std::wstring readLineW();
```

读取一行文本（非原始模式下使用终端行缓冲；原始模式下会被自动调用 `enterRawMode` 管理）。

#### getKey

```cpp
static uint8_t getKey(uint8_t* sp_key = nullptr);
```

阻塞读取一个按键。
- 返回值：按键码（ASCII 或 Keys 枚举）
- `sp_key` 输出参数：如果检测到特殊键，填入 SP_Keys 值；否则填 `SP_KEY_NONE`

#### getInput

```cpp
static InputEvent getInput(size_t wait_ms = 50);
```

轮询式读取输入事件（键盘或鼠标），超时返回 `Type::None`。
- `wait_ms`: 等待超时毫秒数，默认 50ms
- **返回值**: `InputEvent` 结构体，`type` 字段区分键盘/鼠标

### 7.9 鼠标控制

```cpp
static bool setMouseEnabled(bool enabled);
```
启用/禁用鼠标事件捕获。

```cpp
static uint8_t getMouseButton(Position* mouse_pos = nullptr, bool* is_pressed = nullptr);
```
查询当前鼠标状态（Windows 最可靠；Unix 下建议使用 `getInput()` 配合 `TINY_CPP_USE_GPM`）。

### 7.10 颜色与样式

#### 颜色设置

```cpp
// ANSI 16 色
static void setBackgroundColor(Color color, bool intensity = true);
static void setForegroundColor(Color color, bool intensity = false);

// RGB 真彩色
static void setBackgroundColor(uint8_t r, uint8_t g, uint8_t b);
static void setForegroundColor(uint8_t r, uint8_t g, uint8_t b);
```

`intensity = true` 启用亮色版本。

#### 文本属性

```cpp
static void setBolder(bool enable);     // 粗体
static void setDark(bool enable);       // 暗色
static void setItalic(bool enable);     // 斜体
static void setUnderline(bool enable);  // 下划线
static void setBlinking(bool enable);    // 闪烁
static void setReverseColor(bool enable); // 反色（前景/背景交换）
static void setStrikethrough(bool enable); // 删除线
```

#### 其他控制

```cpp
static void setCursorVisible(bool enable);
static void reset();   // 重置所有颜色和属性为终端默认
```

---

## 8. TermBuffer 类

定义在 `Renderer.hpp` 中。是**单例**的双缓冲渲染器，所有绘制操作先写入内存中的缓冲区，调用 `present()` 时一次性输出到终端。

### 8.1 类概述

- 继承链：不继承任何基类（注释说明 `extends nothing`）
- 单例访问：`TermBuffer::self()`
- 拷贝/移动：全部禁止
- 子类化：受保护构造函数 + 虚函数，可继承自定义渲染行为

### 8.2 单例与生命周期

```cpp
static TermBuffer& self();
virtual ~TermBuffer();
```

### 8.3 基础绘制

#### set（字符/字符串）

```cpp
void set(const Position& pos, uint8_t ch, TermStyle style = {});
void set(uint32_t row, uint32_t col, uint8_t ch, TermStyle style = {});
void set(const Position& pos, const char* str, TermStyle style = {});
void set(uint32_t row, uint32_t col, const char* str, TermStyle style = {});
```

将单个字符或 UTF-8 字符串绘制到指定位置。

#### setStyle

```cpp
void setStyle(const Position& pos, TermStyle style);
void setStyle(uint32_t row, uint32_t col, TermStyle style);
```

仅设置指定单元格的样式，不修改字符内容。

### 8.4 填充函数

```cpp
void fillScreen(const TermStyle& style = {});

void fillRows(uint32_t start_row, uint32_t end_row, uint8_t ch = ' ', TermStyle style = {});
void fillRows(uint32_t start_row, uint32_t end_row, const char* str, TermStyle style = {});

void fillCols(uint32_t start_col, uint32_t end_col, uint8_t ch = ' ', TermStyle style = {});
void fillCols(uint32_t start_col, uint32_t end_col, const char* str, TermStyle style = {});

void fillRect(const Position& start_pos, const Position& end_pos, uint8_t ch = ' ', TermStyle style = {});
void fillRect(const Position& start_pos, const Position& end_pos, const char* str, TermStyle style = {});
```

- 字符版本 `uint8_t ch`：用单个 ASCII 字符填充
- 字符串版本 `const char* str`：用 UTF-8 字符填充，自动按显示宽度覆盖

### 8.5 边框绘制

```cpp
void drawBorder(const Position& start_pos, const Position& end_pos,
                Border border, TermStyle style = {});
```

在指定矩形区域绘制边框，`Border` 对象可自定义每个角和边的字符。

### 8.6 格式化字符串绘制

```cpp
template<typename ... Args>
size_t drawString(const Position& pos, const std::string& format, Args... args);

template<typename ... Args>
size_t drawString(const Position& pos, const std::string& format,
                  const TermStyle& style, Args... args);

template<typename ... Args>
uint32_t drawString(const Position& pos, const std::string& format,
                    const TermStyleList& styles, Args... args);
```

- 前两个重载返回**绘制占用的显示宽度**（列数）
- 第三个重载支持**每段样式**（TermStyleList），通过 `Terminal::formatString` 内部的解析提取带样式片段
- `format` 语法与 `Terminal::formatString` 相同

### 8.7 事件与刷新

```cpp
void setResizeEvent(const std::function<void(TermBuffer&)>& event);
```
注册终端窗口大小改变回调。回调接收当前 `TermBuffer` 引用。

```cpp
void clear();
void present();
```
- `clear()` — 清空内存缓冲区（不立即清空终端）
- `present()` — 将缓冲区中**有变化的单元格**输出到终端（差异渲染）

### 8.8 查询函数

```cpp
const Utf8Char& charAt(const Position& position) const;
const Utf8Char& charAt(uint32_t row, uint32_t col) const;
const TermStyle& styleAt(const Position& position) const;
const TermStyle& styleAt(uint32_t row, uint32_t col) const;
bool isValid(const Position& position) const;
bool isValid(uint32_t row, uint32_t col) const;
const Size& screenSize() const;
```

### 8.9 受保护虚函数（扩展点）

```cpp
protected:
    TermBuffer();
    virtual void renderEvent();    // present() 时内部调用
    virtual void resizeEvent();    // 终端尺寸变化时调用
```

---

## 9. TStyle 命名空间

流式样式 API。所有函数返回 `Terminal&`，可链式调用并配合 `Terminal::print()` / `Terminal::self()` 使用。

```cpp
namespace Tiny::TUI::TStyle {
    Terminal& bg(Color color, bool intense = false);
    Terminal& bg(uint8_t r, uint8_t g, uint8_t b);
    Terminal& fg(Color color, bool intense = true);
    Terminal& fg(uint8_t r, uint8_t g, uint8_t b);
    Terminal& bold(bool enabled = true);
    Terminal& italic(bool enabled = true);
    Terminal& underline(bool enabled = true);
    Terminal& blink(bool enabled = true);
    Terminal& reverse(bool enabled = true);
    Terminal& showcur();
    Terminal& hidecur();
    Terminal& striketh(bool enabled = true);
    Terminal& reset();
}
```

**使用示例**:
```cpp
using namespace Tiny::TUI;
using namespace Tiny::TUI::TStyle;

Terminal::print() << fg(Color::Green) << bold() << "绿色粗体文本\n"
                  << bg(255, 0, 0) << "红色背景"
                  << reset();
```

---

## 10. Format 命名空间

定义在 `Format.hpp` 中，被 `Terminal::formatString` 和 `TermBuffer::drawString` 内部使用。

### 10.1 Align 枚举

```cpp
enum class Align : uint8_t {
    Auto,    // 默认，等同于 Right
    Left,
    Center,
    Right
};
```

### 10.2 FmtSpec 结构体

```cpp
struct FmtSpec {
    char   fill{' '};     // 填充字符
    Align  align{};       // 对齐方式
    bool   sharp{};       // 是否启用 # 前缀（b/o/x/X 进制）
    char   data_type{};   // 数据类型：d x X o b f e g s c p P
    int32_t width{-1};    // 宽度（-1 表示未指定）
    int32_t precision{-1}; // 浮点数精度
};
```

### 10.3 digitToString

```cpp
template<typename T>
static std::string digitToString(T value, uint8_t base = 10, bool upper_letter = false,
                                 bool* ok = nullptr);
```

将整数转换为指定进制的字符串（2 ≤ base ≤ 16）。

### 10.4 Formatter 模板特化

`Formatter<T>::format(dest, value, fmt)` 为不同类型提供专门的格式化逻辑：

| 类型 | 特化 | 行为 |
|------|------|------|
| `bool` | integral | 默认输出 `"1"` / `"0"`；`s` 输出 `"true"` / `"false"` |
| `char` | integral | 默认输出字符本身；`c` 重复 width 次该字符；sharp 下输出整数值 |
| 其他整数 | integral | 默认十进制；sharp 下按 data_type 输出进制 |
| 浮点数 | floating_point | `f` 固定精度、`e` 科学计数、`g` 自动 |
| 其他 | default | 调用 `formatTo` 处理字符串，指针类型输出地址 |

---

## 11. 使用示例

### 11.1 基本终端输出

```cpp
#include "TUI/Terminal.hpp"

int main() {
    using namespace Tiny::TUI;

    Terminal::enterRawMode();
    Terminal::clearScreen();

    // 使用 Terminal::xxx() 静态 API
    Terminal::setForegroundColor(Color::Green);
    Terminal::printLine("Hello, TUI!");

    // 格式化输出
    Terminal::printFormat("Screen size: {}x{}\n",
        Terminal::screenSize().width,
        Terminal::screenSize().height);

    // 流式输出
    Terminal::print() << fg(Color::Cyan) << bold()
                      << "位置 (5, 10)" << reset();

    Terminal::leaveRawMode();
    return 0;
}
```

### 11.2 键盘输入处理

```cpp
#include "TUI/Terminal.hpp"

int main() {
    using namespace Tiny::TUI;

    Terminal::enterRawMode();

    Terminal::printLine("Press ESC to exit, any key to see info...");
    while (true) {
        uint8_t sp_key;
        uint8_t key = Terminal::getKey(&sp_key);

        if (KEY_CANCEL(key) && sp_key == SP_KEY_NONE) break;

        Terminal::printFormat(
            "Key: {} (code={}, sp={})\n",
            getKeyName(key, sp_key), (int)key, (int)sp_key
        );
    }

    Terminal::leaveRawMode();
    return 0;
}
```

### 11.3 InputEvent 轮询

```cpp
#include "TUI/Terminal.hpp"

int main() {
    using namespace Tiny::TUI;
    Terminal::enterRawMode();
    Terminal::setMouseEnabled(true);

    while (true) {
        auto ev = Terminal::getInput(50);  // 每 50ms 轮询

        if (ev.type == InputEvent::None) continue;

        if (ev.type == InputEvent::Keyboard) {
            if (KEY_CANCEL(ev.input.keyboard.key)) break;
            Terminal::printFormat("Keyboard: {} (press={})\n",
                getKeyName(ev.input.keyboard.key, ev.input.keyboard.sp_key),
                ev.input.keyboard.is_pressed ? "down" : "up");
        }
        else if (ev.type == InputEvent::Mouse) {
            Terminal::printFormat("Mouse at ({},{}) button={} pressed={}\n",
                ev.input.mouse.position.row, ev.input.mouse.position.column,
                (int)ev.input.mouse.button, ev.input.mouse.is_pressed);
        }
    }

    Terminal::leaveRawMode();
    return 0;
}
```

### 11.4 TermBuffer 双缓冲渲染

```cpp
#include "TUI/Terminal.hpp"
#include "TUI/Renderer.hpp"

int main() {
    using namespace Tiny::TUI;

    Terminal::enterRawMode();
    Terminal::clearScreen();

    auto& buf = TermBuffer::self();

    // 填充背景
    TermStyle bg_style;
    bg_style.colors.color.bg = Color::Blue;
    buf.fillScreen(bg_style);

    // 绘制边框
    Border border;
    border.makeRect();  // 使用 Unicode 实线
    buf.drawBorder({2, 2}, {10, 30}, border);

    // 绘制标题
    TermStyle title_style;
    title_style.colors.color.fg = Color::White;
    title_style.property = TermStyle::Property::Bolder;
    buf.drawString({4, 4}, "Hello, TermBuffer!", title_style);

    // 绘制 RGB 彩色文本
    TermStyle rgb_style;
    rgb_style.used_rgb = true;
    rgb_style.colors.rgb.fg = RGB(255, 128, 0);  // 橙色
    buf.drawString({6, 4}, "RGB 真彩色支持", rgb_style);

    // 刷新到终端
    buf.present();

    // 等待按键
    Terminal::getKey();

    Terminal::leaveRawMode();
    return 0;
}
```

### 11.5 终端尺寸自适应

```cpp
#include "TUI/Renderer.hpp"

int main() {
    auto& buf = Tiny::TUI::TermBuffer::self();

    buf.setResizeEvent([](Tiny::TUI::TermBuffer& buffer) {
        // 终端尺寸改变时重绘
        buffer.clear();
        auto sz = buffer.screenSize();
        buffer.fillScreen();
        buffer.drawString({0, 0}, "Screen: {}x{}",
            Tiny::TUI::Color::Default, sz.height, sz.width);
        buffer.present();
    });

    // 主循环（略）
    return 0;
}
```

---

## 12. 注意事项

### 12.1 原始模式规范

- 进入原始模式后：
  - 终端**不会自动**处理回显、换行、信号
  - 退格键不会自动删除，需要自行处理
  - Ctrl+C 不会触发 SIGINT
  - 必须处理 ESC 序列（F1~F12、方向键等发送多字节序列）
- **退出前务必调用 `leaveRawMode()`**，否则终端会卡在原始状态
- 建议在程序入口设置 `atexit(Terminal::leaveRawMode)` 作为兜底

### 12.2 终端兼容性

- 需要支持 ANSI 转义序列的终端
- **Windows**: Windows 10+ 默认启用虚拟终端处理
- **Linux**: Xterm、GNOME Terminal、Konsole、Alacritty 等主流终端
- **macOS**: Terminal.app、iTerm2
- Windows 7/8 可能需要通过 SetConsoleMode 手动启用 `ENABLE_VIRTUAL_TERMINAL_PROCESSING`

### 12.3 原始模式 vs 非原始模式

| 场景 | 建议 |
|------|------|
| 简单命令行输出、格式化打印 | 直接 `Terminal::print()` / `printLine()` 即可 |
| 实时按键、方向键、鼠标事件 | 必须先 `enterRawMode()`，使用 `getKey()` / `getInput()` |
| 接收换行结束的单行输入 | 非原始模式下直接 `Terminal::readLine()` |
| 全屏 UI、光标精确定位 | 进入原始模式后使用 `TermBuffer` |

### 12.4 TermBuffer 渲染性能

- `TermBuffer` 使用双缓冲，`present()` 时只输出**变化的单元格**（脏标记）
- 大量绘制时先 `clear()` → 批量 `set()` / `fill()` → `present()`
- 每帧都 `fillScreen()` 会消除脏标记优势，尽量只更新变化区域
- 多线程下 `present()` 内部有互斥锁，调用线程安全

### 12.5 UTF-8 与显示宽度

- `calcStrDisplayWidth` / `subUTF8` / `drawString` 都基于**显示列数**，不是字节数
- 处理 CJK 字符时用 `U8Code` 命名空间，不要自己数字节
- `Utf8Char::displayLength()` 返回 1 或 2，适合布局计算

### 12.6 已弃用符号

| 符号 | 状态 | 替代 |
|------|------|------|
| `Tiny::Code` 命名空间 | 不存在 | — |
| `Renderer::Style` | 不存在 | `TermStyle` |
| `Renderer::Corner` | 不存在 | `Border` |
| `Alignment` / `TextAlignment` / `SizePolicy` / `Orientation` | 不存在 | — |
| `Object` / `AbstractWidget` / `Application` / `EventBus` | 不存在 | — |
| `CurBlock` / `Label` / `Button` / `LineEdit` / `Slider` / `ProgressBar` / `ListView` | 不存在 | — |
| `AbstractLayout` | 不存在 | — |

---

## 13. 如何在 Linux 控制台下使用 GPM 库

见配套文档 [GPM_In_Linux.md](GPM_In_Linux.md)，介绍如何在 Linux 无桌面环境下通过 `TINY_CPP_USE_GPM` 宏启用 GPM 鼠标事件支持。
