# TUI Module

Namespace: `Tiny::TUI`

---

## Table of Contents

1. [Module Overview](#1-module-overview)
2. [Header Files](#2-header-files)
3. [U8Code Namespace](#3-u8code-namespace)
4. [Helper Functions](#4-helper-functions)
5. [Enums](#5-enums)
6. [Data Structures](#6-data-structures)
7. [Terminal Class](#7-terminal-class)
8. [TermBuffer Class](#8-termbuffer-class)
9. [TStyle Namespace](#9-tstyle-namespace)
10. [Format Namespace](#10-format-namespace)
11. [Usage Examples](#11-usage-examples)
12. [Notes](#12-notes)

---

## 1. Module Overview

The `TUI` module provides low-level terminal user interface primitives. It does **not** include a widget system, layout engine, or application framework. Instead, it exposes:

- **UTF-8 Utilities** — `U8Code` namespace for display-width-aware string handling
- **Terminal Control** — Raw mode, screen control, cursor, colors, styles
- **Double-Buffered Renderer** — `TermBuffer` for efficient full-screen redrawing
- **Input Events** — Keyboard and mouse event structures and helpers
- **Format Utilities** — `Format` namespace for the internal `{}`-style formatter

> For a higher-level widget system, build one on top of these primitives, or use your own favorite TUI library alongside TheTiny.

---

## 2. Header Files

```cpp
// Aggregate header (includes both Terminal and Renderer)
#include "TUI/Terminal.hpp"

// Format helpers are already #include'd by Terminal.hpp
// Renderer (TermBuffer) is already #include'd by Terminal.hpp
```

Files under `TUI/`:
- `Terminal.hpp` — Terminal class, U8Code, enums, data structures, TStyle, Format
- `Format.hpp` — Formatter implementation (included by Terminal.hpp)
- `Renderer.hpp` — TermBuffer class (included by Terminal.hpp)
- `Terminal.cpp`, `Renderer.cpp` — Implementation files

---

## 3. U8Code Namespace

`Tiny::U8Code` provides UTF-8 aware string utilities. Defined in `Terminal.hpp`.

### 3.1 Wide String Conversion

```cpp
// Windows (with optional codepage, default 65001 = UTF-8)
std::wstring string2Wide(const std::string& str, uint32_t codepage = 65001);
std::string  wide2String(const std::wstring& str, uint32_t codepage = 65001);

// Unix
std::wstring string2Wide(const std::string& str);
std::string  wide2String(const std::wstring& str);
```

### 3.2 UTF-8 String Utilities

```cpp
// Extract the first character (may be multi-byte) from a UTF-8 string
std::string splitFront(const char* data);

// Split UTF-8 string into individual characters
std::vector<std::string> splitUTF8(const char* data, size_t* display_size = nullptr);

// Calculate terminal display width (CJK counts as 2 columns)
size_t calcStrDisplayWidth(const std::string& str);
size_t calcDisplaySize(const std::string& str);

// Extract a substring by display width and offset
std::string subUTF8(const char* data, size_t display_count,
                    size_t offset = 0, size_t* result_display_count = nullptr);

// Byte length of the last UTF-8 character in a buffer
size_t lastCharCount(const std::string& buf);
```

---

## 4. Helper Functions

All in `Tiny::TUI`.

### 4.1 Event Name Lookup

```cpp
const char* getKeyName(const uint8_t& KEY, const uint8_t& SP);
const char* getMouseName(const SP_Mouse& SP);
```

### 4.2 Point-in-Rectangle

```cpp
bool isPointInRect(const Position& point, const Position& start_pos, const Position& end_pos);
bool isPointInRect(const Position& point, const Position& start_pos, const Size& size);
```

### 4.3 Key Detection constexpr Functions

```cpp
constexpr bool KEY_BACKSPACE(uint8_t key);  // KEY_BK (8) or KEY_DEL (127)
constexpr bool KEY_ENTER(uint8_t key);      // KEY_CR (13) or KEY_LF (10)
constexpr bool KEY_RETURN(uint8_t key);     // Alias of KEY_ENTER
constexpr bool KEY_CONFIRM(uint8_t key);    // KEY_SPACE, KEY_CR, or KEY_LF
constexpr bool KEY_CANCEL(uint8_t key);     // KEY_BK, KEY_DEL, or KEY_ESC
```

Example:

```cpp
uint8_t key = Terminal::getKey();
if (KEY_BACKSPACE(key)) {
    // handle backspace
} else if (KEY_ENTER(key)) {
    // handle enter
}
```

---

## 5. Enums

### 5.1 Color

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

### 5.2 Keys (ASCII + Control Codes)

```cpp
enum Keys : uint8_t {
    KEY_NONE        = 0,
    KEY_NULL        = 0,
    KEY_SOH         = 1,   KEY_STX = 2,   KEY_ETX = 3,   KEY_EOT = 4,
    KEY_ENQ         = 5,   KEY_ACK = 6,   KEY_BELL = 7,  KEY_BK = 8,
    KEY_TAB         = 9,   KEY_LF = 10,   KEY_VT = 11,   KEY_FF = 12,
    KEY_CR          = 13,  KEY_SO = 14,   KEY_SI = 15,   KEY_DLE = 16,
    KEY_DC1         = 17,  KEY_DC2 = 18,  KEY_DC3 = 19,  KEY_DC4 = 20,
    KEY_NAK         = 21,  KEY_SYN = 22,  KEY_ETB = 23,  KEY_CAN = 24,
    KEY_EM          = 25,  KEY_SUB = 26,  KEY_ESC = 27,
    KEY_FS          = 28,  KEY_GS = 29,   KEY_RS = 30,   KEY_US = 31,
    KEY_SPACE       = 32,

    KEY_DEL              = 127,
    KEY_MODIFIER_ALTER   = 128,
    KEY_ALT_BACKSPACE    = 136,
    KEY_ALT_ENTER        = 141,
    KEY_ALT_SPACE        = 160,
    KEY_SPECIAL          = 255,

    // Ctrl key aliases
    KEY_CTRL_A = 1, KEY_CTRL_B = 2, KEY_CTRL_C = 3, ... KEY_CTRL_Z = 26
};
```

### 5.3 SP_Keys (Special Keys — function keys, arrows, etc.)

```cpp
enum SP_Keys : uint8_t {
    SP_KEY_UNKNOWN,
    SP_KEY_NONE         = 0,
    SP_KEY_SHIFT_TAB    = 73,
    SP_KEY_SHIFT_ENTER  = 77,
    SP_KEY_F1 = 128, SP_KEY_F2, ... SP_KEY_F12,
    SP_KEY_INSERT, SP_KEY_DELETE, SP_KEY_HOME, SP_KEY_END,
    SP_KEY_PAGE_UP, SP_KEY_PAGE_DOWN, SP_KEY_CENTER,
    SP_KEY_UP, SP_KEY_LEFT, SP_KEY_DOWN, SP_KEY_RIGHT,
    SP_KEY_PRINTSCR, SP_KEY_CTRL, SP_KEY_SHIFT, SP_KEY_ALT,
    SP_KEY_CAPSLOCK, SP_KEY_NUMLOCK, SP_KEY_SCROLL_LOCK
};
```

### 5.4 SP_Mouse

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

    // Aliases (same numeric values 0–7)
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

## 6. Data Structures

### 6.1 Size

```cpp
struct Size {
    uint32_t width, height;

    Size();                                // {0, 0}
    Size(uint32_t width, uint32_t height);

    bool operator==(const Size& other) const;
    bool operator!=(const Size& other) const;
    bool isEqual(const Size& other) const;
    int8_t compare(const Size& other) const;  // 1=smaller, -1=larger, 0=equal

    Size& operator+(const Size& other);
    Size& operator+=(const Size& other);
    Size& operator-(const Size& other);
    Size& operator-=(const Size& other);
    Size& operator*(uint32_t value);
    Size& operator*=(uint32_t value);
};
```

### 6.2 Position

```cpp
struct Position {
    uint32_t row, column;

    Position();                              // {0, 0}
    Position(uint32_t row, uint32_t column);
    Position(const Size& size);              // row=height, column=width

    Position calcEndPos(const Size& size) const;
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

### 6.3 RGB

```cpp
struct RGB {
    uint8_t r, g, b;

    RGB();                               // {0, 0, 0}
    RGB(uint8_t r, uint8_t g, uint8_t b);
    RGB(uint32_t code);                  // From 0xRRGGBB packed value

    bool operator==(const RGB& other) const;
    bool operator!=(const RGB& other) const;
    uint32_t toHex() const;
    void set(uint32_t code);
};
```

### 6.4 TermStyle

Describes the visual style of a rendered cell.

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

    enum Intensity : uint8_t { Back = 1, Fore = 2 };

    uint8_t property;    // Bitset of Property flags
    bool    used_rgb;    // true  → use colors.rgb; false → use colors.color
    union {
        struct { Color bg; Color fg; } color;
        struct { RGB   bg; RGB   fg; } rgb;
    } colors;
    uint8_t intensity;   // Bitset of Intensity flags

    TermStyle();
    bool isDefault() const;
    bool operator==(const TermStyle& other) const;
    bool operator!=(const TermStyle& other) const;
    void reset();
};
```

### 6.5 Utf8Char

A single (possibly multi-byte) UTF-8 character.

```cpp
class Utf8Char {
public:
    Utf8Char();
    Utf8Char(const char* string, uint8_t size = 0);
    Utf8Char(char c);

    Utf8Char& operator=(const char* str) noexcept;
    Utf8Char& operator=(char c) noexcept;

    void set(char c);
    void set(const char* string, uint8_t size = 0);
    void clear();

    const char* data() const;
    uint32_t size() const;          // Byte size
    uint32_t length() const;        // Same as size()
    uint32_t displayLength() const; // Terminal display width (CJK=2)
};
```

### 6.6 Border

Predefined box-drawing characters.

```cpp
struct Border {
    Utf8Char left_top{'+'};
    Utf8Char left{'|'};
    Utf8Char left_bottom{'+'};
    Utf8Char right_top{'+'};
    Utf8Char right{'|'};
    Utf8Char right_bottom{'+'};
    Utf8Char top{'-'};
    Utf8Char bottom{'-'};

    Border();
    void makeRect();       // Replace with Unicode box drawing: ┌┐└┘│─
    void makeRoundedRect(); // Replace with rounded Unicode box drawing
};
```

### 6.7 InputEvent

```cpp
struct InputEvent {
    enum Type : uint8_t {
        None, N    = 0,
        Keyboard, Key = 1, K = 1,
        Mouse, M   = 2
    } type;

    union Input {
        struct Keyboard {
            uint8_t key;
            uint8_t sp_key;
            bool is_pressed;   // Windows only; always true elsewhere
        } keyboard;
        struct Mouse {
            Position position;
            SP_Mouse button;
            bool is_pressed;
        } mouse;
    } input;

    bool hasKeyDown() const;
    bool hasMouseDown() const;
    const Input::Keyboard& keyboard() const;
    const Input::Mouse& mouse() const;
};

using KeyEvent   = InputEvent::Input::Keyboard;
using MouseEvent = InputEvent::Input::Mouse;
```

---

## 7. Terminal Class

### 7.1 Overview

All static members. Terminal-level control for raw mode, screen, cursor, colors, styles, and input.

```cpp
class Terminal {
public:
    static bool enterRawMode();
    static bool leaveRawMode();
    static bool isInRawMode();

    static Size screenSize();
    static Position cursorPosition();

    // Output
    static bool print(char ch);
    static bool printW(wchar_t ch);
    static bool print(const std::string& text);
    static bool print(const char* text, size_t size);
    static bool printW(const std::wstring& text);
    static bool printW(const wchar_t* text, size_t size);
    static bool printLine(const std::string& text = {});
    static bool printLineW(const std::wstring& text = {});
    template<typename ... Args> static bool     printFormat(const char* format, Args... args);
    template<typename ... Args> static std::string formatString(const char* format, Args... args);
    template<typename ... Args> static bool     printError(const char* format, Args... args);
    static bool printError(const std::string& text);
    static bool printErrorW(const std::wstring& text);
    static bool ringBell();

    // Screen control
    static bool clearScreen();
    static bool clearInRow(uint8_t row);
    static bool moveCursor(Position position);
    static bool moveCursor(uint32_t row, uint32_t column);
    static bool moveUpCursor(uint32_t rows = 1);
    static bool moveDownCursor(uint32_t rows = 1);
    static bool moveLeftCursor(uint32_t cols = 1);
    static bool moveRightCursor(uint32_t cols = 1);
    static bool setScrollRegion(uint32_t row_start, uint32_t row_end);
    static bool resetScrollRegion();
    static bool flushScreen();

    // Input
    static std::string readLine();
    static std::wstring readLineW();
    static uint8_t getKey(uint8_t* sp_key = nullptr);

    // Mouse
    static bool setMouseEnabled(bool enabled);
    static uint8_t getMouseButton(Position* mouse_pos = nullptr, bool* is_pressed = nullptr);
    static InputEvent getInput(size_t wait_ms = 50);

    // Colors (ANSI 16-color)
    static void setBackgroundColor(Color color, bool intensity = true);
    static void setForegroundColor(Color color, bool intensity = false);

    // Colors (RGB truecolor)
    static void setBackgroundColor(uint8_t r, uint8_t g, uint8_t b);
    static void setForegroundColor(uint8_t r, uint8_t g, uint8_t b);

    // Styles
    static void setBolder(bool enable);
    static void setDark(bool enable);
    static void setItalic(bool enable);
    static void setUnderline(bool enable);
    static void setBlinking(bool enable);
    static void setReverseColor(bool enable);
    static void setCursorVisible(bool enable);
    static void setStrikethrough(bool enable);
    static void reset();

    // Stream-style output
    static Terminal& self();      // Returns singleton reference
    static Terminal& print();      // Begin stdout stream
    static Terminal& perror();     // Begin stderr stream
    Terminal& operator<<(bool expr);
    Terminal& operator<<(const wchar_t* expr);
    template<typename T> Terminal& operator<<(const T& expr);
    Terminal& operator<<(Terminal&);
    static std::string endl();    // Returns a newline sequence (platform-independent)
};
```

### 7.2 Raw Mode

| Function | Purpose |
|----------|---------|
| `enterRawMode()` | Disable echo and line buffering. **Must call before `getKey()`** |
| `leaveRawMode()` | Restore terminal settings. **Always call before program exit** |
| `isInRawMode()` | Check current state |

### 7.3 Screen and Cursor

| Function | Purpose |
|----------|---------|
| `screenSize()` | Get terminal dimensions as `Size` |
| `cursorPosition()` | Get current cursor position |
| `clearScreen()` | Clear the entire screen |
| `clearInRow(row)` | Clear a single row |
| `moveCursor(row, col)` | Move cursor |
| `moveUp/Down/Left/Right(n)` | Move cursor by `n` steps |
| `setScrollRegion(start, end)` | Restrict scrolling to a row range |
| `resetScrollRegion()` | Remove scroll region restriction |
| `flushScreen()` | Flush output buffers to screen |

### 7.4 Input

| Function | Purpose |
|----------|---------|
| `readLine()` | Blocking read of a line (raw mode optional) |
| `getKey(sp_key)` | Read one key; stores special-key code in `sp_key` |
| `getInput(wait_ms)` | Non-blocking (with timeout) key or mouse event |

### 7.5 Mouse

| Function | Purpose |
|----------|---------|
| `setMouseEnabled(true)` | Enable mouse event reporting |
| `getMouseButton(pos, pressed)` | Synchronous mouse-button query |

### 7.6 Colors and Styles

```cpp
// ANSI 16 colors
Terminal::setForegroundColor(Color::Green);
Terminal::setBackgroundColor(Color::Black);

// RGB truecolor
Terminal::setForegroundColor(255, 128, 64);

Terminal::setBolder(true);
Terminal::setItalic(true);
Terminal::setUnderline(true);
Terminal::reset();  // Reset all colors and styles
```

### 7.7 Stream-Style Output

```cpp
using Tiny::TUI::Terminal;

// Print to stdout
Terminal::self() << "Hello, " << 42 << "\n";

// Print to stderr
Terminal::perror() << "Error: something failed\n";
```

---

## 8. TermBuffer Class

### 8.1 Overview

A **singleton** double-buffered renderer. Draw into the in-memory buffer, then call `present()` to flush it to the terminal. Defined in `Renderer.hpp`.

```cpp
class TermBuffer {
public:
    static TermBuffer& self();

    // Cell write
    void set(const Position& pos, uint8_t ch, TermStyle style = {});
    void set(uint32_t row, uint32_t col, uint8_t ch, TermStyle style = {});
    void set(const Position& pos, const char* str, TermStyle style = {});
    void set(uint32_t row, uint32_t col, const char* str, TermStyle style = {});

    // Style-only write
    void setStyle(const Position& pos, TermStyle style);
    void setStyle(uint32_t row, uint32_t col, TermStyle style);

    // Fill
    void fillScreen(const TermStyle& style = {});
    void fillRows(uint32_t start_row, uint32_t end_row, uint8_t ch = ' ', TermStyle style = {});
    void fillRows(uint32_t start_row, uint32_t end_row, const char* str, TermStyle style = {});
    void fillCols(uint32_t start_col, uint32_t end_col, uint8_t ch = ' ', TermStyle style = {});
    void fillCols(uint32_t start_col, uint32_t end_col, const char* str, TermStyle style = {});
    void fillRect(const Position& start_pos, const Position& end_pos, uint8_t ch = ' ', TermStyle style = {});
    void fillRect(const Position& start_pos, const Position& end_pos, const char* str, TermStyle style = {});

    // Border
    void drawBorder(const Position& start_pos, const Position& end_pos, Border border, TermStyle style = {});

    // Formatted string draw
    template<typename ... Args>
    size_t drawString(const Position& pos, const std::string& format, Args... args);

    template<typename ... Args>
    size_t drawString(const Position& pos, const std::string& format, const TermStyle& style, Args... args);

    template<typename ... Args>
    uint32_t drawString(const Position& pos, const std::string& format, const TermStyleList& styles, Args... args);

    // Resize callback
    void setResizeEvent(const std::function<void(TermBuffer&)>& event);

    // Lifecycle
    void clear();     // Clear buffer before redraw
    void present();   // Flush buffer to screen

    // Queries
    const Utf8Char& charAt(const Position& position) const;
    const Utf8Char& charAt(uint32_t row, uint32_t col) const;
    const TermStyle& styleAt(const Position& position) const;
    const TermStyle& styleAt(uint32_t row, uint32_t col) const;
    bool isValid(const Position& position) const;
    bool isValid(uint32_t row, uint32_t col) const;
    const Size& screenSize() const;

protected:
    TermBuffer();
    virtual ~TermBuffer();               // Protected destructor — singleton
    virtual void renderEvent();          // Hook: called on present()
    virtual void resizeEvent();          // Hook: called on terminal resize

    TermBuffer(const TermBuffer&) = delete;
    TermBuffer& operator=(const TermBuffer&) = delete;
};
```

### 8.2 Basic Rendering Loop

```cpp
using namespace Tiny::TUI;

Terminal::enterRawMode();

while (true) {
    TermBuffer::self().clear();
    TermBuffer::self().fillScreen(TermStyle{});
    TermBuffer::self().drawBorder({1, 1}, {20, 40}, Border{}.makeRect());
    TermBuffer::self().drawString({2, 3}, "Hello, TermBuffer!", TermStyle{});
    TermBuffer::self().present();

    InputEvent ev = Terminal::getInput(50);
    if (ev.type == InputEvent::Keyboard && KEY_ESC(ev.input.keyboard.key)) break;
}

Terminal::leaveRawMode();
```

---

## 9. TStyle Namespace

Stream-style interface for setting terminal colors/styles. All functions return `Terminal&` for method chaining.

```cpp
namespace TStyle {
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

Example:

```cpp
Terminal::self()
    << TStyle::fg(Color::Green)
    << TStyle::bold()
    << "Success!"
    << TStyle::reset()
    << "\n";
```

---

## 10. Format Namespace

The TUI module includes a small `{}`-style format parser used internally by `Terminal::formatString` and `TermBuffer::drawString`.

### 10.1 Align Enum

```cpp
namespace Tiny::TUI::Format {
    enum class Align : uint8_t { Auto, Left, Center, Right };
}
```

### 10.2 FmtSpec

```cpp
struct FmtSpec {
    char fill{' '};
    Align align{};
    bool sharp{};           // For base codes: enable x/d/o/b prefix
    char data_type{};       // 'd','x','X','o','b','f','e','g','s','c','p','P'
    int32_t width{-1};      // -1 means unspecified
    int32_t precision{-1};  // -1 means unspecified
};
```

### 10.3 digitToString

```cpp
template <typename T>
std::string digitToString(T value, uint8_t base = 10, bool upper_letter = false, bool* ok = nullptr);
```

### 10.4 Formatter Template

```cpp
template <typename T>
struct Formatter {
    static void format(std::string& dest, const T& value, const FmtSpec& fmt);
};
// Specialized for integral, floating-point, and generic types
```

### 10.5 Syntax

Format strings follow this grammar:

```
{[:[fill][align][#][width][.precision][type]]}
```

| Token | Meaning |
|-------|---------|
| `<` `^` `>` | Align: left, center, right |
| `*X` | Fill with character X |
| `#` | Sharp (enable 0x, 0b, etc. for base formats) |
| `width` | Integer literal |
| `.precision` | Decimal precision (float) or max width (string) |
| `d` `x` `X` `o` `b` | Integer base |
| `f` `e` `g` | Float notation |
| `s` | String |
| `c` | Character |
| `p` `P` | Pointer |

Example:

```cpp
Terminal::printFormat("{:*>10d} hex={:#x}\n", 42, 42);
// Output: *******42 hex=0x2a
```

---

## 11. Usage Examples

### 11.1 Basic Terminal I/O

```cpp
#include "TUI/Terminal.hpp"
using namespace Tiny::TUI;

int main() {
    Terminal::enterRawMode();
    Terminal::clearScreen();

    Terminal::printFormat("Screen size: {}x{}\n",
        Terminal::screenSize().width,
        Terminal::screenSize().height);

    Terminal::setForegroundColor(Color::Cyan);
    Terminal::printLine("Press any key...");
    Terminal::reset();

    uint8_t sp_key;
    uint8_t key = Terminal::getKey(&sp_key);
    Terminal::printFormat("Key: {} (0x{:02x}) SP: {}\n",
        getKeyName(key, sp_key), (int)key, (int)sp_key);

    Terminal::leaveRawMode();
    return 0;
}
```

### 11.2 Double-Buffered Full-Screen Drawing

```cpp
#include "TUI/Terminal.hpp"
using namespace Tiny::TUI;

int main() {
    Terminal::enterRawMode();

    TermBuffer& buf = TermBuffer::self();
    Border border;
    border.makeRect();   // ┌ ┐ └ ┘ │ ─
    TermStyle title_style;
    title_style.property = TermStyle::Bolder;
    title_style.colors.color.fg = Color::Yellow;

    while (true) {
        buf.clear();
        buf.fillScreen(TermStyle{});
        buf.drawBorder({1, 1}, {24, 78}, border);
        buf.drawString({2, 3}, "My TUI App — Press ESC to exit", title_style);
        buf.present();

        InputEvent ev = Terminal::getInput(30);
        if (ev.type == InputEvent::Keyboard && ev.input.keyboard.key == KEY_ESC) break;
    }

    Terminal::leaveRawMode();
    return 0;
}
```

### 11.3 Stream-Style Output with TStyle

```cpp
#include "TUI/Terminal.hpp"
using namespace Tiny::TUI;

int main() {
    Terminal::self()
        << TStyle::fg(Color::Green) << TStyle::bold()
        << "✓ All tests passed\n"
        << TStyle::reset();

    Terminal::self()
        << TStyle::fg(Color::Red)
        << "✗ Build failed at step 3\n"
        << TStyle::reset();
}
```

### 11.4 Handling Input Events

```cpp
Terminal::setMouseEnabled(true);

while (true) {
    InputEvent ev = Terminal::getInput(50);

    if (ev.type == InputEvent::Keyboard) {
        uint8_t key = ev.input.keyboard.key;
        uint8_t sp  = ev.input.keyboard.sp_key;

        if (KEY_ENTER(key)) { /* confirm */ }
        else if (KEY_BACKSPACE(key)) { /* delete */ }
        else if (KEY_ESC) { /* cancel / exit */ }
        else if (sp == SP_KEY_F1) { /* help */ }
    } else if (ev.type == InputEvent::Mouse) {
        auto& m = ev.input.mouse;
        // m.position.row, m.position.column, m.button, m.is_pressed
    }
}
```

---

## 12. Notes

### 12.1 Raw Mode Always Pairing

After calling `Terminal::enterRawMode()`, always call `Terminal::leaveRawMode()` before exiting. Use RAII if possible:

```cpp
struct RawGuard {
    RawGuard()  { Terminal::enterRawMode(); }
    ~RawGuard() { Terminal::leaveRawMode(); }
};
```

### 12.2 Terminal Compatibility

- Requires an ANSI-compatible terminal.
- Windows 10+ console, WSL, Linux terminals, and macOS Terminal are supported.
- Windows 7/8 may need virtual terminal processing enabled.
- Mouse events are more reliable with `TINY_CPP_USE_GPM` (Linux non-desktop console).

### 12.3 Thread Safety

`Terminal` static methods are not thread-safe. `TermBuffer` is also not thread-safe. All TUI operations should happen on a single thread.

### 12.4 What Is NOT In This Module

The TUI module is intentionally low-level. The following features are deliberately **not** provided:

- Object hierarchy (`Object`, parent/children, type info)
- Widgets (`Label`, `Button`, `LineEdit`, `Slider`, `ProgressBar`, `ListView`, etc.)
- Layouts (`AbstractLayout`, `SizePolicy`, `Alignment`, `Orientation`)
- Event bus / pub-sub
- `Application` or `EventLoop` framework

Build your own framework on top of `Terminal` + `TermBuffer`, or use a dedicated TUI library.
