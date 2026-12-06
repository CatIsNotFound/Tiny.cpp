/*************************************************************************************
 * MIT License                                                                       *
 *                                                                                   *
 * Copyright (c) 2026 CatIsNotFound                                                  *
 *                                                                                   *
 * Permission is hereby granted, free of charge, to any person obtaining a copy      *
 * of this software and associated documentation files (the "Software"), to deal     *
 * in the Software without restriction, including without limitation the rights      *
 * to use, copy, modify, merge, publish, distribute, sublicense, and/or sell         *
 * copies of the Software, and to permit persons to whom the Software is             *
 * furnished to do so, subject to the following conditions:                          *
 *                                                                                   *
 * The above copyright notice and this permission notice shall be included in all    *
 * copies or substantial portions of the Software.                                   *
 *                                                                                   *
 * THE SOFTWARE IS PROVIDED "AS IS", WITHOUT WARRANTY OF ANY KIND, EXPRESS OR        *
 * IMPLIED, INCLUDING BUT NOT LIMITED TO THE WARRANTIES OF MERCHANTABILITY,          *
 * FITNESS FOR A PARTICULAR PURPOSE AND NONINFRINGEMENT. IN NO EVENT SHALL THE       *
 * AUTHORS OR COPYRIGHT HOLDERS BE LIABLE FOR ANY CLAIM, DAMAGES OR OTHER            *
 * LIABILITY, WHETHER IN AN ACTION OF CONTRACT, TORT OR OTHERWISE, ARISING FROM,     *
 * OUT OF OR IN CONNECTION WITH THE SOFTWARE OR THE USE OR OTHER DEALINGS IN THE     *
 * SOFTWARE.                                                                         *
 *                                                                                   *
 *************************************************************************************/

#pragma once
#ifndef TINY_CPP_TUI_TERMINAL_HPP
#define TINY_CPP_TUI_TERMINAL_HPP
#include <string>
#include <sstream>
#include <vector>
#include <tuple>
#include <cstdint>
#include <cwchar>

/*******************************************************************************************
 * P.S: - To enabled using Windows32 lib, please use the macro below:                      *
 *      #define TINY_CPP_MY_OS_WINDOWS                                                     *
 *      - To enabled using Unix lib (for Linux, MacOS, etc.), please use the macro below:  *
 *      #define TINY_CPP_MY_OS_UNIX                                                        *
 *******************************************************************************************/

#if !defined(TINY_CPP_MY_OS_WINDOWS) && !defined(TINY_CPP_MY_OS_UNIX)
    #if defined(_WIN32) || defined(_WIN64)
        #define TINY_CPP_MY_OS_WINDOWS
    #elif defined(__APPLE__) || defined(__linux__) || defined(__unix__)
        #define TINY_CPP_MY_OS_UNIX
    #endif
#endif

#ifdef TINY_CPP_MY_OS_UNIX
struct termios;
#endif

#if defined(TINY_CPP_USE_GPM) && defined(TINY_CPP_MY_OS_UNIX)
struct Gpm_Connect;
#endif

#if defined(__clang__) || defined(__GNUC__)
#   define API_DEPRECATED(msg) __attribute__((deprecated(msg)))
#elif defined(_MSC_VER)
#   define API_DEPRECATED(msg) __declspec(deprecated(msg))
#else
#   define API_DEPRECATED(msg)
#endif

namespace Tiny {
    namespace U8Code {
#ifdef TINY_CPP_MY_OS_WINDOWS
        std::wstring string2Wide(const std::string& str, uint32_t codepage = 65001);
        std::string wide2String(const std::wstring& str, uint32_t codepage = 65001);
#else
        std::wstring string2Wide(const std::string& str);
        std::string wide2String(const std::wstring& str);
#endif
        size_t calcStrDisplayWidth(const std::string& str);
        std::string splitFront(const char* data);
        std::vector<std::string> splitUTF8(const char* data, size_t *display_size = nullptr);
        size_t calcDisplaySize(const std::string& str);
        std::string subUTF8(const char* data, size_t display_count, size_t offset = 0,
                            size_t *result_display_count = nullptr);
        size_t lastCharCount(const std::string& buf);
    }

    namespace TUI {
        struct Size {
            uint32_t width, height;
            Size(uint32_t width, uint32_t height) : width(width), height(height) {}
            Size() : width(0), height(0) {}
            bool operator==(const Size& other) const { return (width == other.width && height == other.height); }
            bool operator!=(const Size& other) const { return (width != other.width || height != other.height); }
            bool isEqual(const Size& other) const { return width * height == other.width * other.height; }
            int8_t compare(const Size& other) const {
                if (height < other.height) return 1;
                if (height == other.height) {
                    return (width < other.width) ? 1 : ((width > other.width) ? -1 : 0);
                }
                return -1;
            }
            Size& operator+(const Size& other) {
                width += other.width;
                height += other.height;
                return *this;
            }
            Size& operator+=(const Size& other) {
                width += other.width;
                height += other.height;
                return *this;
            }
            Size& operator-(const Size& other) {
                width -= other.width;
                height -= other.height;
                return *this;
            }
            Size& operator-=(const Size& other) {
                width -= other.width;
                height -= other.height;
                return *this;
            }
            Size& operator*(uint32_t value) {
                width *= value;
                height *= value;
                return *this;
            }
            Size& operator*=(uint32_t value) {
                width *= value;
                height *= value;
                return *this;
            }
        };
        struct Position {
            uint32_t row, column;
            Position() : row(0), column(0) {}
            Position(uint32_t row, uint32_t column) : row(row), column(column) {}
            Position(const Size& size) : row(size.height), column(size.width) {}
            Position calcEndPos(const Size& size) const {
                return { row + size.height, column + size.width };
            }
            bool operator==(const Position& other) const { return (row == other.row && column == other.column); }
            bool operator!=(const Position& other) const { return (row != other.row || column == other.column); }
            int8_t compare(const Position& other) const {
                if (row < other.row) return 1;
                if (row == other.row) {
                    return (column < other.column) ? 1 : ((column > other.column) ? -1 : 0);
                }
                return -1;
            }
            void swap(Position& other) noexcept {
                auto temp = other;
                other.row = row;
                other.column = column;
                row = temp.row;
                column = temp.column;
            }

            Position& operator+(const Position& other) {
                row += other.row;
                column += other.column;
                return *this;
            }

            Position& operator+=(const Position& other) {
                row += other.row;
                column += other.column;
                return *this;
            }

            Position& operator-(const Position& other) {
                row -= other.row;
                column -= other.column;
                return *this;
            }

            Position& operator-=(const Position& other) {
                row -= other.row;
                column -= other.column;
                return *this;
            }
        };
        enum class Color : uint8_t {
            Black = 0,
            Red = 1,
            Green = 2,
            Yellow = 3,
            Blue = 4,
            Magenta = 5,
            Cyan = 6,
            White = 7,
            Default = 9
        };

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
            KEY_BK          = 8,
            KEY_TAB         = 9,
            KEY_LF          = 10,
            KEY_VT          = 11,
            KEY_FF          = 12,
            KEY_CR          = 13,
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
            KEY_ESC         = 27,
            KEY_FS          = 28,
            KEY_GS          = 29,
            KEY_RS          = 30,
            KEY_US          = 31,
            KEY_SPACE       = 32,

            KEY_DEL              = 127,
            KEY_MODIFIER_ALTER   = 128,
            KEY_ALT_BACKSPACE    = 136,
            KEY_ALT_ENTER        = 141,
            KEY_ALT_SPACE        = 160,
            KEY_SPECIAL          = 255,

            ///////////////////////////////
            KEY_CTRL_A      = 1,
            KEY_CTRL_B      = 2,
            KEY_CTRL_C      = 3,
            KEY_CTRL_D      = 4,
            KEY_CTRL_E      = 5,
            KEY_CTRL_F      = 6,
            KEY_CTRL_G      = 7,
            KEY_CTRL_H      = 8,
            KEY_CTRL_I      = 9,
            KEY_CTRL_J      = 10,
            KEY_CTRL_K      = 11,
            KEY_CTRL_L      = 12,
            KEY_CTRL_M      = 13,
            KEY_CTRL_N      = 14,
            KEY_CTRL_O      = 15,
            KEY_CTRL_P      = 16,
            KEY_CTRL_Q      = 17,
            KEY_CTRL_R      = 18,
            KEY_CTRL_S      = 19,
            KEY_CTRL_T      = 20,
            KEY_CTRL_U      = 21,
            KEY_CTRL_V      = 22,
            KEY_CTRL_W      = 23,
            KEY_CTRL_X      = 24,
            KEY_CTRL_Y      = 25,
            KEY_CTRL_Z      = 26
        };

        constexpr bool KEY_BACKSPACE(uint8_t key) { return key == KEY_BK || key == KEY_DEL; }
        constexpr bool KEY_ENTER(uint8_t key)     { return key == KEY_CR || key == KEY_LF; }
        constexpr bool KEY_RETURN(uint8_t key)    { return key == KEY_CR || key == KEY_LF; }
        constexpr bool KEY_CONFIRM(uint8_t key)   { return key == KEY_SPACE || key == KEY_CR || key == KEY_LF; }
        constexpr bool KEY_CANCEL(uint8_t key)    { return key == KEY_BK || key == KEY_DEL || key == KEY_ESC; }

        enum SP_Keys : uint8_t {
            SP_KEY_UNKNOWN,
            SP_KEY_NONE         = 0,
            ////////////////////////////
            SP_KEY_CTRL_A       = 1,
            SP_KEY_CTRL_B       = 2,
            SP_KEY_CTRL_C       = 3,
            SP_KEY_CTRL_D       = 4,
            SP_KEY_CTRL_E       = 5,
            SP_KEY_CTRL_F       = 6,
            SP_KEY_CTRL_G       = 7,
            SP_KEY_CTRL_H       = 8,
            SP_KEY_CTRL_I       = 9,
            SP_KEY_CTRL_J       = 10,
            SP_KEY_CTRL_K       = 11,
            SP_KEY_CTRL_L       = 12,
            SP_KEY_CTRL_M       = 13,
            SP_KEY_CTRL_N       = 14,
            SP_KEY_CTRL_O       = 15,
            SP_KEY_CTRL_P       = 16,
            SP_KEY_CTRL_Q       = 17,
            SP_KEY_CTRL_R       = 18,
            SP_KEY_CTRL_S       = 19,
            SP_KEY_CTRL_T       = 20,
            SP_KEY_CTRL_U       = 21,
            SP_KEY_CTRL_V       = 22,
            SP_KEY_CTRL_W       = 23,
            SP_KEY_CTRL_X       = 24,
            SP_KEY_CTRL_Y       = 25,
            SP_KEY_CTRL_Z       = 26,
            ////////////////////////////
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
            /////////////////////////
            SP_KEY_PRINTSCR,
            SP_KEY_CTRL,
            SP_KEY_SHIFT,
            SP_KEY_ALT,
            SP_KEY_CAPSLOCK,
            SP_KEY_NUMLOCK,
            SP_KEY_SCROLL_LOCK,
            /////////////////////////
        }; 

        enum SP_Mouse : uint8_t {
            SP_MOUSE_UNKNOWN,
            SP_MOUSE_LEFT_BUTTON,
            SP_MOUSE_MIDDLE_BUTTON,
            SP_MOUSE_RIGHT_BUTTON,
            SP_MOUSE_WHEEL_UP,
            SP_MOUSE_WHEEL_DOWN,
            SP_MOUSE_MOVED,
            SP_MOUSE_RELEASE,
            ////////////////////////////////
            MOUSE_UNKNOWN       = 0,
            MOUSE_LEFT_BUTTON   = 1,
            MOUSE_MIDDLE_BUTTON = 2,
            MOUSE_RIGHT_BUTTON  = 3,
            MOUSE_WHEEL_UP      = 4,
            MOUSE_WHEEL_DOWN    = 5,
            MOUSE_MOVED         = 6,
            MOUSE_RELEASE       = 7
        };

        const char* getKeyName(const uint8_t &KEY, const uint8_t &SP);
        const char* getMouseName(const SP_Mouse &SP);
        bool   isPointInRect(const Position& point, const Position &start_pos, const Position &end_pos);
        bool   isPointInRect(const Position& point, const Position& start_pos, const Size& size);

        struct InputEvent {
            enum Type : uint8_t {
                None,
                N        = 0,
                Keyboard,
                Key      = 1,
                K        = 1,
                Mouse,
                M        = 2
            } type;
            union Input {
                struct Keyboard {
                    /// Store the ASCII values of the keys.
                    ///
                    /// p.s: Specifically, when `(key & KEY_MODIFIER_ALTER)` is matched,
                    /// it indicates that pressing a modifier key on top of the original.
                    uint8_t key;
                    uint8_t sp_key;
                    /// p.s: Only Windows can captured, otherwise it is always `true`!
                    bool is_pressed;
                } keyboard;
                struct Mouse {
                    Position position;
                    SP_Mouse button;
                    bool is_pressed;
                } mouse;
            } input;

            bool hasKeyDown() const {
                return type == Keyboard && input.keyboard.is_pressed;
            }

            bool hasMouseDown() const {
                return type == Mouse && input.mouse.is_pressed;
            }

            const Input::Keyboard& keyboard() const {
                return input.keyboard;
            }

            const Input::Mouse& mouse() const {
                return input.mouse;
            }
        };

        using KeyEvent = InputEvent::Input::Keyboard;
        using MouseEvent = InputEvent::Input::Mouse;

        class Terminal {
        public:
            static bool enterRawMode();
            static bool leaveRawMode();
            static bool isInRawMode();
            static Size screenSize();
            static Position cursorPosition();
            static bool print(char ch);
            static bool printW(wchar_t ch);
            static bool print(const std::string &text);
            static bool print(const char* text, size_t size);
            static bool printW(const std::wstring &text);
            static bool printW(const wchar_t* text, size_t size);
            static bool printLine(const std::string &text = {});
            static bool printLineW(const std::wstring &text = {});
            template<typename ... Args>
            static bool printFormat(const char* format, Args... args);
            template<typename ... Args>
            static std::string formatString(const char* format, Args... args);
            template<typename ... Args>
            static bool printError(const char* format, Args... args);
            static bool printError(const std::string& text);
            static bool printErrorW(const std::wstring& text);
            static bool ringBell();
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
            static std::string readLine();
            static std::wstring readLineW();
            static uint8_t getKey(uint8_t *sp_key = nullptr);

            static bool setMouseEnabled(bool enabled);
            static uint8_t getMouseButton(Position* mouse_pos = nullptr, bool* is_pressed = nullptr);

            static InputEvent getInput(size_t wait_ms = 50);

            static void setBackgroundColor(Color color, bool intensity = true);
            static void setBackgroundColor(uint8_t r, uint8_t g, uint8_t b);
            static void setForegroundColor(Color color, bool intensity = false);
            static void setForegroundColor(uint8_t r, uint8_t g, uint8_t b);
            static void setBolder(bool enable);
            static void setDark(bool enable);
            static void setItalic(bool enable);
            static void setUnderline(bool enable);
            static void setBlinking(bool enable);
            static void setReverseColor(bool enable);
            static void setCursorVisible(bool enable);
            static void setStrikethrough(bool enable);
            static void reset();

            static Terminal& self();
            static Terminal& print();
            static Terminal& perror();
            Terminal& operator<<(bool expr);
            Terminal& operator<<(const wchar_t* expr);
            template<typename T>
            Terminal& operator<<(const T& expr);
            Terminal& operator<<(Terminal&);
        private:
            template <typename T, typename... Args>
            static size_t parseSpec(std::string& dest, const char *byte, std::string *output, T value, Args&&... args);
            template <typename T, typename... Args>
            static void render(std::string& dest, const char *byte, T arg, Args&&... args);
            template <typename T>
            static size_t renderOnce(std::string& dest, const char* byte, T arg);
            static void render(std::string& dest, const char* byte);

            static bool printFormattedText(const std::string& str, bool use_output_term = true);
            static Terminal _terms;
            static bool _print_mode;
#ifdef TINY_CPP_MY_OS_WINDOWS
            static InputEvent parseInputRecord(void *input_record);
            static void* _old_console;
            static unsigned long _old_console_handle;
            static void* _old_input_handle;
        };
#elif defined(TINY_CPP_MY_OS_UNIX)
            static std::string readLineOnRawEX();
            static bool isReady(int fd);
            static bool pushBuffers(int fd, size_t msec);
            static bool nextBuffers(std::string& buffer);
            static ssize_t readAfterDelay(int fd, void* buffer, size_t size, size_t delay = 50);
            static ssize_t writeAfterDelay(int fd, void* buffer, size_t size, size_t delay = 50);
            static size_t removeLastCharCount(const std::string& buf);
            static InputEvent parseInputEvent(const char* signal);
            static KeyEvent parseKeyboardEvent(const std::string& buf, bool& ok);
            static MouseEvent parseMouseEvent(const std::string& buf, bool& ok);    
            static struct termios _old_terminal;
            static bool _is_in_raw_mode;
            static Position _last_cur_pos;
            static std::string _temp_buffers;
#ifdef TINY_CPP_USE_GPM
            static struct Gpm_Connect _gpm_connector;
            static int _gpm_fd;
#endif
        };
#endif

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
    }
}

#include "Format.hpp"
#endif //TINY_CPP_TUI_TERMINAL_HPP

/*************************************************************************************
 * MIT License                                                                       *
 *                                                                                   *
 * Copyright (c) 2026 CatIsNotFound                                                  *
 *                                                                                   *
 * Permission is hereby granted, free of charge, to any person obtaining a copy      *
 * of this software and associated documentation files (the "Software"), to deal     *
 * in the Software without restriction, including without limitation the rights      *
 * to use, copy, modify, merge, publish, distribute, sublicense, and/or sell         *
 * copies of the Software, and to permit persons to whom the Software is             *
 * furnished to do so, subject to the following conditions:                          *
 *                                                                                   *
 * The above copyright notice and this permission notice shall be included in all    *
 * copies or substantial portions of the Software.                                   *
 *                                                                                   *
 * THE SOFTWARE IS PROVIDED "AS IS", WITHOUT WARRANTY OF ANY KIND, EXPRESS OR        *
 * IMPLIED, INCLUDING BUT NOT LIMITED TO THE WARRANTIES OF MERCHANTABILITY,          *
 * FITNESS FOR A PARTICULAR PURPOSE AND NONINFRINGEMENT. IN NO EVENT SHALL THE       *
 * AUTHORS OR COPYRIGHT HOLDERS BE LIABLE FOR ANY CLAIM, DAMAGES OR OTHER            *
 * LIABILITY, WHETHER IN AN ACTION OF CONTRACT, TORT OR OTHERWISE, ARISING FROM,     *
 * OUT OF OR IN CONNECTION WITH THE SOFTWARE OR THE USE OR OTHER DEALINGS IN THE     *
 * SOFTWARE.                                                                         *
 *                                                                                   *
 *************************************************************************************/
