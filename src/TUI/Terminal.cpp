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

#include "../TUI/Terminal.hpp"
#include <cstdint>



#if defined(TINY_CPP_MY_OS_WINDOWS)
#include <windows.h>
#include <conio.h>
#include "win/wcwidth.h"
#elif defined(TINY_CPP_MY_OS_UNIX)
#include <cstring>
#include <clocale>
#include <unistd.h>
#include <fcntl.h>
#include <sys/ioctl.h>
#include <termios.h>
#ifdef TINY_CPP_USE_GPM
#include <gpm.h>
#define HAS_GPM
#define NEED_USE_GPM() !strcmp(getenv("TERM"), "linux")
#endif
#endif

#if defined(TINY_CPP_MY_OS_WINDOWS)
class InitU8Page {
public:
    explicit InitU8Page() {
        SetConsoleCP(65001);
        SetConsoleOutputCP(65001);
    }
};

static InitU8Page __init_u8_acp__{};
#endif

namespace Tiny {
#if defined(TINY_CPP_MY_OS_WINDOWS)
    std::wstring U8Code::string2Wide(const std::string& str, uint32_t codepage) {
        auto len = MultiByteToWideChar(codepage, 0, str.data(),
        str.size(), nullptr, 0);
        std::wstring w_str(len, 0);
        MultiByteToWideChar(codepage, 0, str.data(), str.size(),
            &w_str[0], len);
        return w_str;
    }

    std::string U8Code::wide2String(const std::wstring& w_str, uint32_t codepage) {
        auto len = WideCharToMultiByte(codepage, 0, w_str.data(), w_str.size(),
            nullptr, 0, nullptr, nullptr);
        std::string str(len, 0);
        WideCharToMultiByte(codepage, 0, w_str.data(), w_str.size(),
            &str[0], len, nullptr, nullptr);
        return str;
    }
    
#elif defined(TINY_CPP_MY_OS_UNIX)
    std::wstring U8Code::string2Wide(const std::string& str) {
        setlocale(LC_ALL, "");
        std::mbstate_t state{};
        auto data = str.data();
        auto len = std::mbsrtowcs(nullptr, &data, 0, &state);
        if (len == (size_t)-1) return {};
        std::wstring w_str(len, 0);
        std::mbsrtowcs(&w_str[0], &data, w_str.size(), &state);
        return w_str;
    }

    std::string U8Code::wide2String(const std::wstring& w_str) {
        setlocale(LC_ALL, "");
        std::mbstate_t state{};
        auto data = w_str.data();
        auto len = std::wcsrtombs(nullptr, &data, 0, &state);
        if (len == -1) return {};
        std::string str(len, 0);
        std::wcsrtombs(&str[0], &data, len, &state);
        return str;
    }
#endif

    size_t U8Code::calcStrDisplayWidth(const std::string& data) {
        return wcwidth(*Tiny::U8Code::string2Wide(data).c_str());
    }

    std::string U8Code::splitFront(const char *data) {
        std::string str;
        if (data == nullptr) return str; 
        uint8_t ch = *data;
        if ((ch & 0xE0) == 0xc0) {
            str += *data++;
            str += *data;
        } else if ((ch & 0xF0) == 0xE0) {
            str += *data++;
            str += *data++;
            str += *data;
        } else if ((ch & 0xF8) == 0xF0) {
            str += *data++;
            str += *data++;
            str += *data++;
            str += *data;
        } else {
            str += *data;
        }
        return str;
    }

    std::vector<std::string> U8Code::splitUTF8(const char *data, size_t *display_size) {
        std::vector<std::string> result;
        if (display_size) *display_size = 0;
        if (data == nullptr) return result;
        while (*data) {
            std::string str;
            uint8_t ch = *data;
            if ((ch & 0xE0) == 0xc0) {
                str += *data++;
                str += *data++;
            } else if ((ch & 0xF0) == 0xE0) {
                str += *data++;
                str += *data++;
                str += *data++;
            } else if ((ch & 0xF8) == 0xF0) {
                str += *data++;
                str += *data++;
                str += *data++;
                str += *data++;
            } else {
                str += *data++;
            }
            result.push_back(str);
            if (display_size) *display_size += calcStrDisplayWidth(str);
        }
        return result;
    }

    size_t U8Code::calcDisplaySize(const std::string &str) {
        size_t display_size = 0;
        auto data = str.data();
        while (*data) {
            uint8_t ch = *data;
            if ((ch & 0xE0) == 0xc0) {
                data += 2;
            } else if ((ch & 0xF0) == 0xE0) {
                data += 3;
            } else if ((ch & 0xF8) == 0xF0) {
                data += 4;
            } else {
                data++;
            }
            display_size += calcStrDisplayWidth(str);
        }
        return display_size;
    }

    std::string U8Code::subUTF8(const char* data, size_t display_count, size_t offset, size_t *result_display_count) {
        if (!data || display_count == 0) return {};
        std::string result;
        size_t now_cnt = 0, sum_offset = 0;
        bool add_list = offset == 0;
        while (*data) {
            std::string str;
            uint8_t ch = *data;
            if ((ch & 0xE0) == 0xc0) {
                str += *data++;
                str += *data++;
            } else if ((ch & 0xF0) == 0xE0) {
                str += *data++;
                str += *data++;
                str += *data++;
            } else if ((ch & 0xF8) == 0xF0) {
                str += *data++;
                str += *data++;
                str += *data++;
                str += *data++;
            } else {
                str += *data++;
            }
            auto add = calcStrDisplayWidth(str);
            if (add_list) {
                if (now_cnt + add > display_count) break;
                now_cnt += add;
                result.append(str);
            } else {
                if (++sum_offset >= offset) {
                    add_list = true;
                }
            }
        }
        if (result_display_count) *result_display_count = now_cnt;
        return result;
    }

    size_t U8Code::lastCharCount(const std::string &buf) {
        if (buf.empty()) return 0;
        auto esc_pos = buf.rfind('\x1b');
        static auto is_csi = [](char c) -> bool {
            const auto& U = static_cast<uint8_t>(c);
            return U >= 0x40 && U <= 0x7e;
        };
        if (esc_pos != std::string::npos) {
            size_t dis = buf.size() - esc_pos;
            if (dis >= 3 && buf[esc_pos + 1] == '[') {
                size_t i = 3;   // find end of csi char.
                size_t t = 0;
                do {
                    t = esc_pos + i;
                    if (is_csi(buf[t])) break;
                } while (++i < dis && t < buf.size());
                if (esc_pos + i == buf.size() - 1) return i;
            }
        }
        size_t cnt = 0;
        for (size_t i = buf.size() - 1; ; --i) {
            cnt++;
            if ((static_cast<uint8_t>(buf[i]) & 0xc0) != 0x80) {
                break;
            }
            if (i == 0) break;
        }
        return cnt;
    }
}

namespace Tiny {
    static const char* printControlName(const uint8_t& CON_KEY) {
        switch (CON_KEY) {
        case TUI::KEY_NONE:
            return "NONE";
        case TUI::KEY_SOH:
            return "SOH";
        case TUI::KEY_STX:
            return "STX";
        case TUI::KEY_ETX:
            return "ETX";
        case TUI::KEY_EOT:
            return "EOT";
        case TUI::KEY_ENQ:
            return "ENQ";
        case TUI::KEY_ACK:
            return "ACK";
        case TUI::KEY_BELL:
            return "BELL";
        case TUI::KEY_BK:
            return "BK";
        case TUI::KEY_TAB:
            return "TAB";;
        case TUI::KEY_LF:
            return "LF";
        case TUI::KEY_VT:
            return "VT";
        case TUI::KEY_FF:
            return "FF";
        case TUI::KEY_CR:
            return "CR";
        case TUI::KEY_SO:
            return "SO";
        case TUI::KEY_SI:
            return "SI";
        case TUI::KEY_DLE:
            return "DLE";
        case TUI::KEY_DC1:
            return "DC1";
        case TUI::KEY_DC2:
            return "DC2";
        case TUI::KEY_DC3:
            return "DC3";
        case TUI::KEY_DC4:
            return "DC4";
        case TUI::KEY_NAK:
            return "NAK";
        case TUI::KEY_SYN:
            return "SYN";
        case TUI::KEY_ETB:
            return "ETB";
        case TUI::KEY_CAN:
            return "CAN";
        case TUI::KEY_EM:
            return "EM";
        case TUI::KEY_SUB:
            return "SUB";
        case TUI::KEY_ESC:
            return "ESC";
        case TUI::KEY_FS:
            return "FS";
        case TUI::KEY_GS:
            return "GS";
        case TUI::KEY_RS:
            return "RS";
        case TUI::KEY_US:
            return "US";
        case TUI::KEY_SPACE:
            return "SPACE";
        case TUI::KEY_DEL:
            return "DEL";
        default:
            return "";
        }
    }

    const char* TUI::getKeyName(const uint8_t &KEY, const uint8_t &SP) {
        if (!SP && KEY > KEY_SPACE && KEY < KEY_DEL) {
            static char key[2]{};
            key[0] = static_cast<char>(KEY);
            return key;
        }
        if (KEY == KEY_SPECIAL) {
            switch (SP) {
                case SP_KEY_F1:
                    return "F1";
                case SP_KEY_F2:
                    return "F2";
                case SP_KEY_F3:
                    return "F3";
                case SP_KEY_F4:
                    return "F4";
                case SP_KEY_F5:
                    return "F5";
                case SP_KEY_F6:
                    return "F6";
                case SP_KEY_F7:
                    return "F7";
                case SP_KEY_F8:
                    return "F8";
                case SP_KEY_F9:
                    return "F9";
                case SP_KEY_F10:
                    return "F10";
                case SP_KEY_F11:
                    return "F11";
                case SP_KEY_F12:
                    return "F12";
                case SP_KEY_INSERT:
                    return "Insert";
                case SP_KEY_DELETE:
                    return "Delete";
                case SP_KEY_HOME:
                    return "Home";
                case SP_KEY_END:
                    return "End";
                case SP_KEY_PAGE_UP:
                    return "PgUp";
                case SP_KEY_PAGE_DOWN:
                    return "PgDn";
                case SP_KEY_CENTER:
                    return "Center";
                case SP_KEY_UP:
                    return "Up";
                case SP_KEY_LEFT:
                    return "Left";
                case SP_KEY_DOWN:
                    return "Down";
                case SP_KEY_RIGHT:
                    return "Right";
                case SP_KEY_PRINTSCR:
                    return "PrintScreen";
                case SP_KEY_CTRL:
                    return "Control";
                case SP_KEY_ALT:
                    return "Alter";
                case SP_KEY_SHIFT:
                    return "Shift";
                case SP_KEY_CAPSLOCK:
                    return "CapsLock";
                case SP_KEY_NUMLOCK:
                    return "NumLock";
                case SP_KEY_SCROLL_LOCK:
                    return "ScrollLock";
                case SP_KEY_SHIFT_TAB:
                    return "Shift + Tab";
                default:
                    break;
            }
        } else if (KEY <= KEY_SPACE || KEY == KEY_DEL) {
            return printControlName(KEY);
        } else if (KEY == KEY_ALT_BACKSPACE) {
            return "Alt + Backspace";
        } else if (KEY == KEY_ALT_ENTER) {
            return "Alt + Enter";
        } else if (KEY == KEY_ALT_SPACE) {
            return "Alt + Space";
        } else if (KEY >= KEY_MODIFIER_ALTER) {
            static std::string alter_key;
            char c = static_cast<char>(KEY - KEY_MODIFIER_ALTER);
            if (c > ' ') {
                alter_key = "Alt + ";
                alter_key += c;
            } else {
                alter_key = Terminal::formatString("Alt + {}", printControlName(static_cast<uint8_t>(c)));
            }
            return alter_key.data();
        }
        return "Unknown";
    }

    const char *TUI::getMouseName(const SP_Mouse &SP) {
        switch (SP) {
            case SP_MOUSE_LEFT_BUTTON:
                return "Left Button";
            case SP_MOUSE_MIDDLE_BUTTON:
                return "Middle Button";
            case SP_MOUSE_RIGHT_BUTTON:
                return "Right Button";
            case SP_MOUSE_WHEEL_UP:
                return "Mouse Wheel Up";
            case SP_MOUSE_WHEEL_DOWN:
                return "Mouse Wheel Down";
            case SP_MOUSE_MOVED:
                return "Mouse Moved";
            case SP_MOUSE_RELEASE:
                return "Mouse Release";
            default:
                return "Unknown";
        }
    }

    bool TUI::isPointInRect(const Position &point, const Position &start_pos, const Position &end_pos) {
        Position st{start_pos}, ed{end_pos};
        if (start_pos.compare(end_pos) == -1) {
            st.swap(ed);
        }
        return (point.row >= st.row && point.row <= ed.row) &&
               (point.column >= st.column && point.column <= ed.column);
    }

    bool TUI::isPointInRect(const Position &point, const Position &start_pos, const Size &size) {
        return isPointInRect(point, start_pos, start_pos.calcEndPos(size));
    }

#ifdef TINY_CPP_MY_OS_UNIX
    termios TUI::Terminal::_old_terminal{};
    TUI::Position TUI::Terminal::_last_cur_pos{0, 0};
    std::string TUI::Terminal::_temp_buffers{};
#ifdef TINY_CPP_USE_GPM
    Gpm_Connect TUI::Terminal::_gpm_connector{};
    int TUI::Terminal::_gpm_fd{};
#endif
#elif defined(TINY_CPP_MY_OS_WINDOWS)
    void* TUI::Terminal::_old_console{};
    unsigned long TUI::Terminal::_old_console_handle{0};
#endif
    TUI::Terminal      TUI::Terminal::_terms{};
    bool               TUI::Terminal::_print_mode{};
    bool               TUI::Terminal::_is_in_raw_mode{};

    bool TUI::Terminal::enterRawMode() {
#ifdef TINY_CPP_MY_OS_UNIX
        struct termios raw;
        tcgetattr(STDIN_FILENO, &raw);
        struct termios new_raw{};
        _old_terminal = raw;
        cfmakeraw(&new_raw);
        if (tcsetattr(STDIN_FILENO, TCIFLUSH, &new_raw) == -1) {
            _is_in_raw_mode = false;
            return false;
        }
        auto cmd = "\x1b[?1049h\x1b[2J\x1b[H";
        write(STDOUT_FILENO, cmd, strlen(cmd));
#elif defined(TINY_CPP_MY_OS_WINDOWS)
        auto console = GetStdHandle(STD_OUTPUT_HANDLE);
        if (console == INVALID_HANDLE_VALUE) return false;
        _old_console = console;
        auto new_console = CreateConsoleScreenBuffer(
            GENERIC_READ | GENERIC_WRITE,
            FILE_SHARE_READ | FILE_SHARE_WRITE,
            nullptr,
            CONSOLE_TEXTMODE_BUFFER,
            nullptr
        );
        if (new_console == INVALID_HANDLE_VALUE || !SetConsoleActiveScreenBuffer(new_console)) return false;
        DWORD mode;
        if (!GetConsoleMode(console, &mode)) return false;
        _old_console_handle = mode;
        mode &= ~(ENABLE_LINE_INPUT | ENABLE_ECHO_INPUT | ENABLE_QUICK_EDIT_MODE);
#ifdef ENABLE_VIRTUAL_TERMINAL_PROCESSING
        mode |= ENABLE_VIRTUAL_TERMINAL_PROCESSING;
#endif
        // SetConsoleCtrlHandler(nullptr, TRUE);
        if (!SetConsoleMode(new_console, mode)) return false;
        SetStdHandle(STD_OUTPUT_HANDLE, new_console);
        SetStdHandle(STD_ERROR_HANDLE, new_console);
#endif
        _is_in_raw_mode = true;
        return true;
    }

    bool TUI::Terminal::leaveRawMode() {
#ifdef TINY_CPP_MY_OS_UNIX
        if (_is_in_raw_mode && tcsetattr(STDIN_FILENO, TCSAFLUSH, &_old_terminal) == -1) {
            return false;
        }
        _is_in_raw_mode = false;
#ifdef TINY_CPP_USE_GPM
        if (NEED_USE_GPM()) {
            auto cmd = "\x1b[?1049l\x1b[127E";
            write(STDOUT_FILENO, cmd, strlen(cmd));
            return true;
        }
#endif
        auto cmd = "\x1b[?1049l";
        write(STDOUT_FILENO, cmd, strlen(cmd));
#elif defined(TINY_CPP_MY_OS_WINDOWS)
        if (_old_console != nullptr) {
            auto console = GetStdHandle(STD_OUTPUT_HANDLE);
            if (console == INVALID_HANDLE_VALUE) return false;
            if (!SetConsoleActiveScreenBuffer(_old_console)) return false;
            SetStdHandle(STD_OUTPUT_HANDLE, _old_console);
            SetStdHandle(STD_ERROR_HANDLE, _old_console);
            // SetConsoleCtrlHandler(nullptr, FALSE);
            CloseHandle(console);
            SetConsoleMode(_old_console, _old_console_handle);
            _old_console = nullptr;
            _is_in_raw_mode = false;
        }
#endif
        return true;
    }

    bool TUI::Terminal::isInRawMode() {
#ifdef TINY_CPP_MY_OS_UNIX
        struct termios raw;
        tcgetattr(STDIN_FILENO, &raw);
        _is_in_raw_mode = (raw.c_lflag & (ICANON | ECHO | ISIG | IEXTEN)) == 0;
        return _is_in_raw_mode;
#elif defined(TINY_CPP_MY_OS_WINDOWS)
        HANDLE console = GetStdHandle(STD_INPUT_HANDLE);
        if (console == INVALID_HANDLE_VALUE) return false;
        DWORD mode = 0;
        if (!GetConsoleMode(console, &mode)) return false;
        _is_in_raw_mode = !(mode & (ENABLE_LINE_INPUT | ENABLE_ECHO_INPUT | ENABLE_PROCESSED_INPUT));
        return _is_in_raw_mode;
#endif
    }

    TUI::Size TUI::Terminal::screenSize() {
        Size size{};
#ifdef TINY_CPP_MY_OS_UNIX
        struct winsize w;
        if (ioctl(STDOUT_FILENO, TIOCGWINSZ, &w) == -1) return size;
        size.width = w.ws_col;
        size.height = w.ws_row;
#elif defined(TINY_CPP_MY_OS_WINDOWS)
        auto console = GetStdHandle(STD_OUTPUT_HANDLE);
        if (console == INVALID_HANDLE_VALUE) return size;
        CONSOLE_SCREEN_BUFFER_INFO info;
        if (!GetConsoleScreenBufferInfo(console, &info)) return size;
        size.width = info.dwSize.X;
        size.height = info.dwSize.Y;
#endif
        return size;
    }

    TUI::Position TUI::Terminal::cursorPosition() {
        Position position{};
#ifdef TINY_CPP_MY_OS_UNIX
        struct termios raw, original;

        if (tcgetattr(STDIN_FILENO, &original) == -1) return position;
        raw = original;
        raw.c_lflag &= ~(ECHO | ICANON);
        if (tcsetattr(STDIN_FILENO, TCSAFLUSH, &raw) == -1) return position;
        if (write(STDOUT_FILENO, "\x1b[6n", 4) == -1) {
            tcsetattr(STDIN_FILENO, TCSAFLUSH, &original);
            return position;
        }
        char buf[32] = {};
        size_t read_bytes = readAfterDelay(STDIN_FILENO, &buf, 32);
        if (read_bytes == -1) return _last_cur_pos;
        tcsetattr(STDIN_FILENO, TCSAFLUSH, &original);

        if (sscanf(buf, "\x1b[%d;%dR", &position.row, &position.column) != 2) {
            return _last_cur_pos;
        }
        position.row -= 1;
        position.column -= 1;
        _last_cur_pos = position;
#elif defined(TINY_CPP_MY_OS_WINDOWS)
        auto console = GetStdHandle(STD_OUTPUT_HANDLE);
        if (console == INVALID_HANDLE_VALUE) return position;
        CONSOLE_SCREEN_BUFFER_INFO info{};
        if (!GetConsoleScreenBufferInfo(console, &info)) return position;
        position.row = info.dwCursorPosition.Y;
        position.column = info.dwCursorPosition.X;
#endif
        return position;
    }

    bool TUI::Terminal::print(char ch) {
        char text[] = {ch, '\0'};
#ifdef TINY_CPP_MY_OS_UNIX
        write(STDOUT_FILENO, text, 1);
#elif defined(TINY_CPP_MY_OS_WINDOWS)
        auto console = GetStdHandle(STD_OUTPUT_HANDLE);
        if (console == INVALID_HANDLE_VALUE) return false;

        if (!WriteConsoleA(console, text, 1, nullptr, nullptr)) {
            return false;
        }
#endif
        return true;
    }

    bool TUI::Terminal::printW(wchar_t ch) {
        wchar_t w_text[] = {ch, L'\0'};
#ifdef TINY_CPP_MY_OS_UNIX
        auto text = U8Code::wide2String(w_text);
        write(STDOUT_FILENO, text.data(), 1);
#elif defined(TINY_CPP_MY_OS_WINDOWS)
        auto console = GetStdHandle(STD_OUTPUT_HANDLE);
        if (console == INVALID_HANDLE_VALUE) return false;

        if (!WriteConsoleW(console, w_text, 1, nullptr, nullptr)) {
            return false;
        }
#endif
        return true;
    }

    bool TUI::Terminal::print(const std::string &text) {
#ifdef TINY_CPP_MY_OS_UNIX
        write(STDOUT_FILENO, text.c_str(), text.length());
#elif defined(TINY_CPP_MY_OS_WINDOWS)
        auto console = GetStdHandle(STD_OUTPUT_HANDLE);
        if (console == INVALID_HANDLE_VALUE) return false;
        if (!WriteConsoleA(console, text.c_str(), text.length(), nullptr, nullptr)) {
            return false;
        }
#endif
        return true;
    }

    bool TUI::Terminal::print(const char *text, size_t size) {
#ifdef TINY_CPP_MY_OS_UNIX
        write(STDOUT_FILENO, text, size);
#elif defined(TINY_CPP_MY_OS_WINDOWS)
        auto console = GetStdHandle(STD_OUTPUT_HANDLE);
        if (console == INVALID_HANDLE_VALUE) return false;
        if (!WriteConsoleA(console, text, size, nullptr, nullptr)) {
            return false;
        }
#endif
        return true;
    }

    bool TUI::Terminal::printW(const std::wstring &text) {
#ifdef TINY_CPP_MY_OS_UNIX
        auto data = U8Code::wide2String(text);
        write(STDOUT_FILENO, data.c_str(), data.length());
#elif defined(TINY_CPP_MY_OS_WINDOWS)
        auto console = GetStdHandle(STD_OUTPUT_HANDLE);
        if (console == INVALID_HANDLE_VALUE) return false;
        if (!WriteConsoleW(console, text.c_str(), text.length(), nullptr, nullptr)) {
            return false;
        }
#endif
        return true;
    }

    bool TUI::Terminal::printW(const wchar_t *text, size_t size) {
#ifdef TINY_CPP_MY_OS_UNIX
        std::wstring w_text(text, size);
        auto data = U8Code::wide2String(w_text);
        write(STDOUT_FILENO, data.c_str(), data.length());
#elif defined(TINY_CPP_MY_OS_WINDOWS)
        auto console = GetStdHandle(STD_OUTPUT_HANDLE);
        if (console == INVALID_HANDLE_VALUE) return false;
        if (!WriteConsoleW(console, text, size, nullptr, nullptr)) {
            return false;
        }
#endif
        return true;
    }

    bool TUI::Terminal::printLine(const std::string &text) {
#ifdef TINY_CPP_MY_OS_UNIX
        auto cmd = text + "\r\n";
        write(STDOUT_FILENO, cmd.c_str(), cmd.length());
#elif defined(TINY_CPP_MY_OS_WINDOWS)
        auto console = GetStdHandle(STD_OUTPUT_HANDLE);
        if (console == INVALID_HANDLE_VALUE) return false;
        auto cmd = text + "\r\n";
        if (!WriteConsoleA(console, cmd.c_str(), cmd.size(), nullptr, nullptr)) {
            return false;
        }
#endif
        return true;
    }

    bool TUI::Terminal::printLineW(const std::wstring &text) {
#ifdef TINY_CPP_MY_OS_UNIX
        auto w_text = text + L"\r\n";
        auto cmd = U8Code::wide2String(w_text);
        write(STDOUT_FILENO, cmd.c_str(), cmd.length());
#elif defined(TINY_CPP_MY_OS_WINDOWS)
        auto console = GetStdHandle(STD_OUTPUT_HANDLE);
        if (console == INVALID_HANDLE_VALUE) return false;
        auto w_str = text + L"\r\n";
        if (!WriteConsoleW(console, w_str.c_str(), w_str.size(), nullptr, nullptr)) {
            return false;
        }
#endif
        return true;
    }

    bool TUI::Terminal::printError(const std::string &text) {
#ifdef TINY_CPP_MY_OS_UNIX
        write(STDERR_FILENO, text.c_str(), text.length());
#elif defined(TINY_CPP_MY_OS_WINDOWS)
        auto console = GetStdHandle(STD_ERROR_HANDLE);
        if (console == INVALID_HANDLE_VALUE) return false;
        if (!WriteConsoleA(console, text.c_str(), text.length(), nullptr, nullptr)) {
            return false;
        }
#endif
        return true;
    }

    bool TUI::Terminal::printErrorW(const std::wstring &text) {
#ifdef TINY_CPP_MY_OS_UNIX
        auto data = U8Code::wide2String(text);
        write(STDERR_FILENO, data.c_str(), data.length());
#elif defined(TINY_CPP_MY_OS_WINDOWS)
        auto console = GetStdHandle(STD_ERROR_HANDLE);
        if (console == INVALID_HANDLE_VALUE) return false;
        if (!WriteConsoleW(console, text.c_str(), text.length(), nullptr, nullptr)) {
            return false;
        }
#endif
        return true;
    }

    bool TUI::Terminal::ringBell() {
        return print("\a\n", 2);
    }

    bool TUI::Terminal::clearScreen() {
#ifdef TINY_CPP_MY_OS_UNIX
        write(STDOUT_FILENO, "\x1b[2J", 5);
#elif defined(TINY_CPP_MY_OS_WINDOWS)
        auto console = GetStdHandle(STD_OUTPUT_HANDLE);
        if (console == INVALID_HANDLE_VALUE) return false;
        CONSOLE_SCREEN_BUFFER_INFO info{};
        if (!GetConsoleScreenBufferInfo(console, &info)) return false;
        auto size = info.dwSize.X * info.dwSize.Y;
        DWORD written{};
        if (!FillConsoleOutputCharacterW(console, L' ', size, {0, 0}, &written))
            return false;
#endif
        return true;
    }

    bool TUI::Terminal::clearInRow(uint8_t row) {
#ifdef TINY_CPP_MY_OS_UNIX
        auto old_row = cursorPosition().row;
        auto cmd = "\x1b[" + std::to_string(row + 1) + ";0H\x1b[2K\x1b[" + std::to_string(old_row + 1) + ";0H";
        write(STDOUT_FILENO, cmd.data(), cmd.size());
#elif defined(TINY_CPP_MY_OS_WINDOWS)
        auto console = GetStdHandle(STD_OUTPUT_HANDLE);
        if (console == INVALID_HANDLE_VALUE) return false;
        CONSOLE_SCREEN_BUFFER_INFO info{};
        if (!GetConsoleScreenBufferInfo(console, &info)) return false;
        auto size = info.dwSize.X;
        DWORD written{};
        if (!FillConsoleOutputCharacterA(console, ' ', size, {0, row}, &written))
            return false;
        if (!SetConsoleCursorPosition(console, {0, row})) return false;
#endif
        return true;
    }

    bool TUI::Terminal::moveCursor(Position position) {
#ifdef TINY_CPP_MY_OS_UNIX
        std::string cmd = "\x1b[" + std::to_string(position.row + 1) + ";" + std::to_string(position.column + 1) + "H";
        write(STDOUT_FILENO, cmd.c_str(), cmd.length());
#elif defined(TINY_CPP_MY_OS_WINDOWS)
        auto console = GetStdHandle(STD_OUTPUT_HANDLE);
        if (console == INVALID_HANDLE_VALUE) return false;
        auto scr = screenSize();
        if (position.column >= scr.width) position.column = scr.width - 1;
        if (position.row >= scr.height) position.row = scr.height - 1;
        if (!SetConsoleCursorPosition(console, {static_cast<short>(position.column), static_cast<short>(position.row)})) return false;
#endif
        return true;
    }

    bool TUI::Terminal::moveCursor(uint32_t row, uint32_t column) {
#ifdef TINY_CPP_MY_OS_UNIX
        std::string cmd = "\x1b[" + std::to_string(row + 1) + ";" + std::to_string(column + 1) + "H";
        write(STDOUT_FILENO, cmd.c_str(), cmd.length());
#elif defined(TINY_CPP_MY_OS_WINDOWS)
        auto console = GetStdHandle(STD_OUTPUT_HANDLE);
        if (console == INVALID_HANDLE_VALUE) return false;
        if (!SetConsoleCursorPosition(console, {static_cast<short>(column), static_cast<short>(row)})) return false;
#endif
        return true;
    }

    bool TUI::Terminal::moveUpCursor(uint32_t rows) {
#ifdef TINY_CPP_MY_OS_UNIX
        std::string cmd = "\x1b[" + std::to_string(rows) + "A";
        write(STDOUT_FILENO, cmd.c_str(), cmd.length());
#elif defined(TINY_CPP_MY_OS_WINDOWS)
        auto console = GetStdHandle(STD_OUTPUT_HANDLE);
        if (console == INVALID_HANDLE_VALUE) return false;
        auto scr = screenSize();
        auto cur = cursorPosition();
        if (cur.row - rows >= scr.height) cur.row = 0;
        else cur.row -= rows;
        if (!SetConsoleCursorPosition(console, {static_cast<short>(cur.column), static_cast<short>(cur.row)})) return false;
#endif
        return true;
    }

    bool TUI::Terminal::moveDownCursor(uint32_t rows) {
#ifdef TINY_CPP_MY_OS_UNIX
        std::string cmd = "\x1b[" + std::to_string(rows) + "B";
        write(STDOUT_FILENO, cmd.c_str(), cmd.length());
#elif defined(TINY_CPP_MY_OS_WINDOWS)
        auto console = GetStdHandle(STD_OUTPUT_HANDLE);
        if (console == INVALID_HANDLE_VALUE) return false;
        auto scr = screenSize();
        auto cur = cursorPosition();
        if (cur.row + rows >= scr.height) cur.row = scr.height - 1;
        else cur.row += rows;
        if (!SetConsoleCursorPosition(console, {static_cast<short>(cur.column), static_cast<short>(cur.row)})) return false;
#endif
        return true;
    }

    bool TUI::Terminal::moveLeftCursor(uint32_t cols) {
#ifdef TINY_CPP_MY_OS_UNIX
        std::string cmd = "\x1b[" + std::to_string(cols) + "D";
        write(STDOUT_FILENO, cmd.c_str(), cmd.length());
#elif defined(TINY_CPP_MY_OS_WINDOWS)
        auto console = GetStdHandle(STD_OUTPUT_HANDLE);
        if (console == INVALID_HANDLE_VALUE) return false;
        auto scr = screenSize();
        auto cur = cursorPosition();
        if (cur.column - cols >= scr.width) cur.column = 0;
        else cur.column -= cols;
        if (!SetConsoleCursorPosition(console, {static_cast<short>(cur.column), static_cast<short>(cur.row)})) return false;
#endif
        return true;
    }

    bool TUI::Terminal::moveRightCursor(uint32_t cols) {
#ifdef TINY_CPP_MY_OS_UNIX
        std::string cmd = "\x1b[" + std::to_string(cols) + "C";
        write(STDOUT_FILENO, cmd.c_str(), cmd.length());
#elif defined(TINY_CPP_MY_OS_WINDOWS)
        auto console = GetStdHandle(STD_OUTPUT_HANDLE);
        if (console == INVALID_HANDLE_VALUE) return false;
        auto scr = screenSize();
        auto cur = cursorPosition();
        if (cur.column + cols >= scr.width) cur.column = scr.width - 1;
        else cur.column += cols;
        if (!SetConsoleCursorPosition(console, {static_cast<short>(cur.column), static_cast<short>(cur.row)})) return false;
#endif
        return true;
    }

    bool TUI::Terminal::setScrollRegion(uint32_t row_start, uint32_t row_end) {
        std::string cmd = "\x1b[" + std::to_string(row_start + 1) + ";" + std::to_string(row_end + 1) + "r";
#ifdef TINY_CPP_MY_OS_UNIX
        write(STDOUT_FILENO, cmd.c_str(), cmd.length());
#elif defined(TINY_CPP_MY_OS_WINDOWS) && defined(ENABLE_VIRTUAL_TERMINAL_PROCESSING)
        HANDLE console = GetStdHandle(STD_OUTPUT_HANDLE);
        if (console == INVALID_HANDLE_VALUE) return false;
        DWORD mode;
        if (!GetConsoleMode(console, &mode)) return false;
        if (mode & ENABLE_VIRTUAL_TERMINAL_PROCESSING) {
            WriteConsole(console, cmd.c_str(), cmd.length(), nullptr, nullptr);
        }
#endif
        return true;
    }

    bool TUI::Terminal::resetScrollRegion() {
        std::string cmd = "\x1b[r";
#ifdef TINY_CPP_MY_OS_UNIX
        write(STDOUT_FILENO, cmd.c_str(), cmd.length());
#elif defined(TINY_CPP_MY_OS_WINDOWS) && defined(ENABLE_VIRTUAL_TERMINAL_PROCESSING)
        HANDLE console = GetStdHandle(STD_OUTPUT_HANDLE);
        if (console == INVALID_HANDLE_VALUE) return false;
        DWORD mode;
        if (!GetConsoleMode(console, &mode)) return false;
        if (mode & ENABLE_VIRTUAL_TERMINAL_PROCESSING) {
            WriteConsole(console, cmd.c_str(), cmd.length(), nullptr, nullptr);
        }
#endif
        return true;
    }

    bool TUI::Terminal::flushScreen() {
#ifdef TINY_CPP_MY_OS_UNIX
        return fsync(STDOUT_FILENO) != -1;
#elif defined(TINY_CPP_MY_OS_WINDOWS)
        auto handler = GetStdHandle(STD_OUTPUT_HANDLE);
        if (handler == INVALID_HANDLE_VALUE) return false;
        return FlushFileBuffers(handler);
#endif
    }

    std::string TUI::Terminal::readLine() {
        std::string out;
#ifdef TINY_CPP_MY_OS_UNIX
        if (_is_in_raw_mode) {
            out = readLineOnRawEX();
        } else {
            char buffer[1024] = {};
            while (true) {
                ssize_t read_count = readAfterDelay(STDIN_FILENO, buffer, 1024);
                if (read_count <= 0) continue;
                write(STDOUT_FILENO, buffer, read_count);
                if (buffer[read_count - 1] == '\n') read_count -= 1;
                out.resize(read_count);
                strncpy(&out[0], buffer, read_count);
                break;
            }
        }
#elif defined(TINY_CPP_MY_OS_WINDOWS)
        if (_is_in_raw_mode) {
            return readLineOnRaw();
        }
        char buffer[2048] = {};
        DWORD read_count = 0;
        HANDLE console = GetStdHandle(STD_INPUT_HANDLE);
        if (console == INVALID_HANDLE_VALUE) return out;
        if (!ReadConsole(console, buffer, 2048, &read_count, nullptr)) return out;
        if (read_count >= 2) read_count -= 2;
        out.resize(read_count);
        strncpy(&out[0], buffer, read_count);
#endif
        return out;
    }

    std::wstring TUI::Terminal::readLineW() {
        std::wstring out;
#ifdef TINY_CPP_MY_OS_UNIX
        if (_is_in_raw_mode) {
            out = U8Code::string2Wide(readLineOnRawEX());
        } else {
            char buffer[2048] = {};
            size_t read_count = readAfterDelay(STDIN_FILENO, buffer, 2048);
            if (buffer[read_count - 1] == '\n') read_count -= 1;
            out = U8Code::string2Wide(buffer);
            if (out.back() == L'\n') out.pop_back();
        }
#elif defined(TINY_CPP_MY_OS_WINDOWS)
        wchar_t buffer[2048] = {};
        DWORD read_count = 0;
        HANDLE console = GetStdHandle(STD_INPUT_HANDLE);
        if (console == INVALID_HANDLE_VALUE) return out;
        if (!ReadConsoleW(console, buffer, 2048, &read_count, nullptr)) return out;
        if (read_count >= 2) read_count -= 2;
        out.resize(read_count);
        wcsncpy(&out[0], buffer, read_count);
#endif
        return out;
    }

    uint8_t TUI::Terminal::getKey(uint8_t *sp_key) {
#ifdef TINY_CPP_MY_OS_UNIX
        InputEvent ev{};
        std::string buf;
        
        while (true) {
            if (!pushBuffers(STDIN_FILENO, 10) && !nextBuffers(buf)) {
                continue;
            }
            ev = parseInputEvent(buf.c_str());
            if (ev.type == InputEvent::Keyboard) {
                if (ev.input.keyboard.key == KEY_SPECIAL && sp_key) {
                    *sp_key = ev.input.keyboard.sp_key;
                }
                _temp_buffers.clear();
                break;
            }
        }
        return ev.input.keyboard.key;
#elif defined(TINY_CPP_MY_OS_WINDOWS)
        DWORD read_count = 0;
        HANDLE console = GetStdHandle(STD_INPUT_HANDLE);
        if (console == INVALID_HANDLE_VALUE) return KEY_NONE;
        INPUT_RECORD input;
        while (ReadConsoleInputA(console, &input, 1, &read_count)) {
            auto input_handle = parseInputRecord(&input);
            if (input_handle.type != InputEvent::Keyboard || !input_handle.input.keyboard.is_pressed) continue;
            if (sp_key) *sp_key = input_handle.input.keyboard.sp_key;
            return input_handle.input.keyboard.key;
        }
#endif
        return 0;
    }

    bool TUI::Terminal::setMouseEnabled(bool enabled) {
#ifdef TINY_CPP_MY_OS_UNIX
#ifdef HAS_GPM
        if (NEED_USE_GPM()) {
            int ret;
            if (enabled) {
                _gpm_connector.defaultMask = 0;
                _gpm_connector.eventMask = ~GPM_HARD;
                _gpm_connector.minMod = 0;
                _gpm_connector.maxMod = 0;
                ret = Gpm_Open(&_gpm_connector, 0);
                _gpm_fd = ret;
            } else {
                ret = (Gpm_Close() == 0);
                _gpm_fd = 0;
            }
            return ret > 0;
        }
#endif
        std::string cmd = enabled ? "\x1b[?1000;1003;1006h" : "\x1b[?1000;1003;1006l";
        write(STDIN_FILENO, cmd.data(), cmd.size());
#elif defined(TINY_CPP_MY_OS_WINDOWS)
        HANDLE console = GetStdHandle(STD_INPUT_HANDLE);
        if (console == INVALID_HANDLE_VALUE) return false;
        DWORD mode = 0;
        if (!GetConsoleMode(console, &mode)) return false;
        if (enabled) {
            _old_console_handle = mode;
            mode = ENABLE_EXTENDED_FLAGS | ENABLE_MOUSE_INPUT | ENABLE_WINDOW_INPUT;
        } else {
            mode = _old_console_handle;
        }
        if (!SetConsoleMode(console, mode)) return false;
#endif
        return true;
    }

    uint8_t TUI::Terminal::getMouseButton(Position* mouse_pos, bool* is_pressed) {
#ifdef TINY_CPP_MY_OS_UNIX
        InputEvent ev{};
        std::string buf;
        bool ok = false;
        while (true) {
#ifdef TINY_CPP_USE_GPM
            if (NEED_USE_GPM()) {
                while (true) {
                    auto mouse = parseMouseEvent(buf, ok);
                    if (ok) {
                        if (mouse_pos) *mouse_pos = mouse.position;
                        if (is_pressed) *is_pressed = mouse.is_pressed;
                        return mouse.button;
                    }
                    usleep(10000);
                }
            }
#endif
            if (!pushBuffers(STDIN_FILENO, 10) || !nextBuffers(buf)) {
                continue;
            }
            ev = parseInputEvent(buf.c_str());
            if (ev.type == InputEvent::Mouse) break;
        }
        if (mouse_pos) *mouse_pos = ev.input.mouse.position;
        if (is_pressed) *is_pressed = ev.input.mouse.is_pressed;
        return ev.input.mouse.button;
#elif defined(TINY_CPP_MY_OS_WINDOWS)
        HANDLE console = GetStdHandle(STD_INPUT_HANDLE);
        if (console == INVALID_HANDLE_VALUE) return '\0';
        INPUT_RECORD input;
        DWORD read_count = 0;
        while (ReadConsoleInput(console, &input, 1, &read_count)) {
            auto input_handle = parseInputRecord(&input);
            if (input_handle.type != InputEvent::Mouse) continue;
            if (mouse_pos) *mouse_pos = input_handle.input.mouse.position;
            if (is_pressed) *is_pressed = input_handle.input.mouse.is_pressed;
            return input_handle.input.mouse.button;
        }
#endif
        return SP_MOUSE_UNKNOWN;
    }

    TUI::InputEvent TUI::Terminal::getInput(size_t wait_ms) {
        InputEvent ev{};
#ifdef TINY_CPP_MY_OS_UNIX
        std::string buf;
#ifdef TINY_CPP_USE_GPM
        if (NEED_USE_GPM()) {
            bool ok = false;
            auto mouse = parseMouseEvent(buf, ok);
            if (ok) {
                ev.type = InputEvent::Mouse;
                ev.input.mouse = mouse;
                return ev;
            }
            _temp_buffers.clear();
            if (!pushBuffers(STDIN_FILENO, wait_ms ? wait_ms : 0xffffffff) || !nextBuffers(buf)) return ev;
            auto keyboard = parseKeyboardEvent(buf, ok);
            if (ok) {
                ev.type = InputEvent::Keyboard;
                ev.input.keyboard = keyboard;
            } 
            return ev;
        }
#endif
        if (_temp_buffers.empty()) {
            if (!pushBuffers(STDIN_FILENO, wait_ms ? wait_ms : 0xffffffff)) return ev;
        }
        if (!nextBuffers(buf)) return ev;
        ev = parseInputEvent(buf.c_str());
#elif defined(TINY_CPP_MY_OS_WINDOWS)
        HANDLE console = GetStdHandle(STD_INPUT_HANDLE);
        if (console == INVALID_HANDLE_VALUE) {
            return ev;
        }
        if (WaitForSingleObject(console, wait_ms ? wait_ms : INFINITE) != WAIT_OBJECT_0) {
            return ev;
        }
        INPUT_RECORD input;
        DWORD get_length = 0;
        DWORD length = 0;
        GetNumberOfConsoleInputEvents(console, &get_length);
        if (get_length > 0) {
            ReadConsoleInput(console, &input, 1, &length);
            ev = parseInputRecord(&input);
        }
#endif
        return ev;
    }

    void TUI::Terminal::setBackgroundColor(Color color, bool intensity) {
#ifdef TINY_CPP_MY_OS_UNIX
        std::string cmd;
        if (intensity) {
            cmd = "\x1b[10" + std::to_string(static_cast<uint8_t>(color)) + "m";
        } else {
            cmd = "\x1b[22m\x1b[4" + std::to_string(static_cast<uint8_t>(color)) + "m";
        }
        write(STDOUT_FILENO, cmd.c_str(), cmd.length());
#elif defined(TINY_CPP_MY_OS_WINDOWS)
        auto console = GetStdHandle(STD_OUTPUT_HANDLE);
        if (console == INVALID_HANDLE_VALUE) return;
        CONSOLE_SCREEN_BUFFER_INFO info{};
        if (!GetConsoleScreenBufferInfo(console, &info)) return;
        auto real_color = info.wAttributes;
        real_color &= ~(BACKGROUND_RED | BACKGROUND_GREEN | BACKGROUND_BLUE | BACKGROUND_INTENSITY);
        switch (color) {
            case Color::Red:
                real_color |= BACKGROUND_RED;
                break;
            case Color::Green:
                real_color |= BACKGROUND_GREEN;
                break;
            case Color::Yellow:
                real_color |= BACKGROUND_RED | BACKGROUND_GREEN;
                break;
            case Color::Blue:
                real_color |= BACKGROUND_BLUE;
                break;
            case Color::Magenta:
                real_color |= BACKGROUND_RED | BACKGROUND_BLUE;
                break;
            case Color::Cyan:
                real_color |= BACKGROUND_GREEN | BACKGROUND_BLUE;
                break;
            case Color::White:
                real_color |= BACKGROUND_RED | BACKGROUND_GREEN | BACKGROUND_BLUE;
                break;
            default:
                break;
        }
        if (intensity) real_color |= BACKGROUND_INTENSITY;
        SetConsoleTextAttribute(console, real_color);
#endif
    }

    void TUI::Terminal::setBackgroundColor(uint8_t r, uint8_t g, uint8_t b) {
        std::string cmd = "\x1b[48;2;" + std::to_string(r) + ";" + std::to_string(g) + ";" + std::to_string(b) + "m";
#ifdef TINY_CPP_MY_OS_UNIX
        write(STDOUT_FILENO, cmd.c_str(), cmd.length());
#elif defined(TINY_CPP_MY_OS_WINDOWS) && defined(ENABLE_VIRTUAL_TERMINAL_PROCESSING)
        auto console = GetStdHandle(STD_OUTPUT_HANDLE);
        if (console == INVALID_HANDLE_VALUE) return;
        DWORD mode;
        if (!GetConsoleMode(console, &mode)) return;
        if (mode & ENABLE_VIRTUAL_TERMINAL_PROCESSING) {
            WriteConsole(console, cmd.c_str(), cmd.length(), nullptr, nullptr);
        }
#endif
    }

    void TUI::Terminal::setForegroundColor(Color color, bool intensity) {
#ifdef TINY_CPP_MY_OS_UNIX
        std::string cmd;
        if (intensity) {
            cmd = "\x1b[9" + std::to_string(static_cast<uint8_t>(color)) + "m";
        } else {
            cmd = "\x1b[3" + std::to_string(static_cast<uint8_t>(color)) + "m";
        }
        write(STDOUT_FILENO, cmd.c_str(), cmd.length());
#elif defined(TINY_CPP_MY_OS_WINDOWS)
        auto console = GetStdHandle(STD_OUTPUT_HANDLE);
        if (console == INVALID_HANDLE_VALUE) return;
        CONSOLE_SCREEN_BUFFER_INFO info{};
        if (!GetConsoleScreenBufferInfo(console, &info)) return;
        auto real_color = info.wAttributes;
        real_color &= ~(FOREGROUND_RED | FOREGROUND_GREEN | FOREGROUND_BLUE | FOREGROUND_INTENSITY);
        switch (color) {
            case Color::Red:
                real_color |= FOREGROUND_RED;
                break;
            case Color::Green:
                real_color |= FOREGROUND_GREEN;
                break;
            case Color::Yellow:
                real_color |= FOREGROUND_RED | FOREGROUND_GREEN;
                break;
            case Color::Blue:
                real_color |= FOREGROUND_BLUE;
                break;
            case Color::Magenta:
                real_color |= FOREGROUND_RED | FOREGROUND_BLUE;
                break;
            case Color::Cyan:
                real_color |= FOREGROUND_BLUE | FOREGROUND_GREEN;
                break;
            case Color::White:
                real_color |= FOREGROUND_RED | FOREGROUND_GREEN | FOREGROUND_BLUE;
                break;
            default:
                break;
        }
        if (intensity) real_color |= FOREGROUND_INTENSITY;
        SetConsoleTextAttribute(console, real_color);
#endif
    }

    void TUI::Terminal::setForegroundColor(uint8_t r, uint8_t g, uint8_t b) {
        std::string cmd = "\x1b[38;2;" + std::to_string(r) + ";" + std::to_string(g) + ";" + std::to_string(b) + "m";
#ifdef TINY_CPP_MY_OS_UNIX
        write(STDOUT_FILENO, cmd.c_str(), cmd.length());
#elif defined(TINY_CPP_MY_OS_WINDOWS) && defined(ENABLE_VIRTUAL_TERMINAL_PROCESSING)
        auto console = GetStdHandle(STD_OUTPUT_HANDLE);
        if (console == INVALID_HANDLE_VALUE) return;
        DWORD mode;
        if (!GetConsoleMode(console, &mode)) return;
        if (mode & ENABLE_VIRTUAL_TERMINAL_PROCESSING) {
            WriteConsole(console, cmd.c_str(), cmd.length(), nullptr, nullptr);
        }
#endif

    }

    void TUI::Terminal::setBolder(bool enable) {
#ifdef TINY_CPP_MY_OS_UNIX
        const char* cmd = enable ? "\x1b[1m" : "\x1b[22m";
        write(STDOUT_FILENO, cmd, strlen(cmd));
#elif defined(TINY_CPP_MY_OS_WINDOWS) && defined(ENABLE_VIRTUAL_TERMINAL_PROCESSING)
        auto console = GetStdHandle(STD_OUTPUT_HANDLE);
        if (console == INVALID_HANDLE_VALUE) return;
        DWORD mode;
        if (!GetConsoleMode(console, &mode)) return;
        if (!(mode & ENABLE_VIRTUAL_TERMINAL_PROCESSING)) {
            mode |= ENABLE_VIRTUAL_TERMINAL_PROCESSING;
            SetConsoleMode(console, mode);
        }
        CONSOLE_SCREEN_BUFFER_INFO info{};
        if (!GetConsoleScreenBufferInfo(console, &info)) return;
        std::wstring cmd = enable ? L"\x1b[1m" : L"\x1b[22m";
        WriteConsoleW(console, cmd.c_str(), cmd.size(), nullptr, nullptr);
#endif
    }

    void TUI::Terminal::setDark(bool enable) {
#ifdef TINY_CPP_MY_OS_UNIX
        const char* cmd = enable ? "\x1b[2m" : "\x1b[22m";
        write(STDOUT_FILENO, cmd, strlen(cmd));
#elif defined(TINY_CPP_MY_OS_WINDOWS) && defined(ENABLE_VIRTUAL_TERMINAL_PROCESSING)
        auto console = GetStdHandle(STD_OUTPUT_HANDLE);
        if (console == INVALID_HANDLE_VALUE) return;
        DWORD mode;
        if (!GetConsoleMode(console, &mode)) return;
        if (!(mode & ENABLE_VIRTUAL_TERMINAL_PROCESSING)) {
            mode |= ENABLE_VIRTUAL_TERMINAL_PROCESSING;
            SetConsoleMode(console, mode);
        }
        CONSOLE_SCREEN_BUFFER_INFO info{};
        if (!GetConsoleScreenBufferInfo(console, &info)) return;
        std::wstring cmd = enable ? L"\x1b[2m" : L"\x1b[22m";
        WriteConsoleW(console, cmd.c_str(), cmd.size(), nullptr, nullptr);
#endif
    }

    void TUI::Terminal::setItalic(bool enable) {
#ifdef TINY_CPP_MY_OS_UNIX
        const char* cmd = enable ? "\x1b[3m" : "\x1b[23m";
        write(STDOUT_FILENO, cmd, strlen(cmd));
#elif defined(TINY_CPP_MY_OS_WINDOWS) && defined(ENABLE_VIRTUAL_TERMINAL_PROCESSING)
        auto console = GetStdHandle(STD_OUTPUT_HANDLE);
        if (console == INVALID_HANDLE_VALUE) return;
        DWORD mode;
        if (!GetConsoleMode(console, &mode)) return;
        if (!(mode & ENABLE_VIRTUAL_TERMINAL_PROCESSING)) {
            mode |= ENABLE_VIRTUAL_TERMINAL_PROCESSING;
            SetConsoleMode(console, mode);
        }
        CONSOLE_SCREEN_BUFFER_INFO info{};
        if (!GetConsoleScreenBufferInfo(console, &info)) return;
        std::wstring cmd = enable ? L"\x1b[3m" : L"\x1b[23m";
        WriteConsoleW(console, cmd.c_str(), cmd.size(), nullptr, nullptr);
#endif
    }

    void TUI::Terminal::setUnderline(bool enable) {
#ifdef TINY_CPP_MY_OS_UNIX
        const char* cmd = enable ? "\x1b[4m" : "\x1b[24m";
        write(STDOUT_FILENO, cmd, strlen(cmd));
#elif defined(TINY_CPP_MY_OS_WINDOWS) && defined(ENABLE_VIRTUAL_TERMINAL_PROCESSING)
        auto console = GetStdHandle(STD_OUTPUT_HANDLE);
        if (console == INVALID_HANDLE_VALUE) return;
        DWORD mode;
        if (!GetConsoleMode(console, &mode)) return;
        if (!(mode & ENABLE_VIRTUAL_TERMINAL_PROCESSING)) {
            mode |= ENABLE_VIRTUAL_TERMINAL_PROCESSING;
            SetConsoleMode(console, mode);
        }
        CONSOLE_SCREEN_BUFFER_INFO info{};
        if (!GetConsoleScreenBufferInfo(console, &info)) return;
        std::wstring cmd = enable ? L"\x1b[4m" : L"\x1b[24m";
        WriteConsoleW(console, cmd.c_str(), cmd.size(), nullptr, nullptr);
#endif
    }

    void TUI::Terminal::setBlinking(bool enable) {
#ifdef TINY_CPP_MY_OS_UNIX
        const char* cmd = enable ? "\x1b[5m" : "\x1b[25m";
        write(STDOUT_FILENO, cmd, strlen(cmd));
#elif defined(TINY_CPP_MY_OS_WINDOWS) && defined(ENABLE_VIRTUAL_TERMINAL_PROCESSING)
        auto console = GetStdHandle(STD_OUTPUT_HANDLE);
        if (console == INVALID_HANDLE_VALUE) return;
        DWORD mode;
        if (!GetConsoleMode(console, &mode)) return;
        if (!(mode & ENABLE_VIRTUAL_TERMINAL_PROCESSING)) {
            mode |= ENABLE_VIRTUAL_TERMINAL_PROCESSING;
            SetConsoleMode(console, mode);
        }
        CONSOLE_SCREEN_BUFFER_INFO info{};
        if (!GetConsoleScreenBufferInfo(console, &info)) return;
        std::wstring cmd = enable ? L"\x1b[5m" : L"\x1b[25m";
        WriteConsoleW(console, cmd.c_str(), cmd.size(), nullptr, nullptr);
#endif
    }

    void TUI::Terminal::setReverseColor(bool enable) {
#ifdef TINY_CPP_MY_OS_UNIX
        const char* cmd = enable ? "\x1b[7m" : "\x1b[27m";
        write(STDOUT_FILENO, cmd, strlen(cmd));
#elif defined(TINY_CPP_MY_OS_WINDOWS) && defined(ENABLE_VIRTUAL_TERMINAL_PROCESSING)
        auto console = GetStdHandle(STD_OUTPUT_HANDLE);
        if (console == INVALID_HANDLE_VALUE) return;
        DWORD mode;
        if (!GetConsoleMode(console, &mode)) return;
        if (!(mode & ENABLE_VIRTUAL_TERMINAL_PROCESSING)) {
            mode |= ENABLE_VIRTUAL_TERMINAL_PROCESSING;
            SetConsoleMode(console, mode);
        }
        CONSOLE_SCREEN_BUFFER_INFO info{};
        if (!GetConsoleScreenBufferInfo(console, &info)) return;
        std::wstring cmd = enable ? L"\x1b[7m" : L"\x1b[27m";
        WriteConsoleW(console, cmd.c_str(), cmd.size(), nullptr, nullptr);
#endif
    }

    void TUI::Terminal::setCursorVisible(bool enable) {
#ifdef TINY_CPP_MY_OS_UNIX
        const char* cmd = enable ? "\x1b[?25h" : "\x1b[?25l";
        write(STDOUT_FILENO, cmd, strlen(cmd));
#elif defined(TINY_CPP_MY_OS_WINDOWS)
        auto console = GetStdHandle(STD_OUTPUT_HANDLE);
        if (console == INVALID_HANDLE_VALUE) return;
        CONSOLE_CURSOR_INFO cur_info;
        if (!GetConsoleCursorInfo(console, &cur_info)) return;
        cur_info.bVisible = enable;
        SetConsoleCursorInfo(console, &cur_info);
#endif
    }

    void TUI::Terminal::setStrikethrough(bool enable) {
#ifdef TINY_CPP_MY_OS_UNIX
        const char* cmd = enable ? "\x1b[9m" : "\x1b[29m";
        write(STDOUT_FILENO, cmd, strlen(cmd));
#elif defined(TINY_CPP_MY_OS_WINDOWS) && defined(ENABLE_VIRTUAL_TERMINAL_PROCESSING)
        auto console = GetStdHandle(STD_OUTPUT_HANDLE);
        if (console == INVALID_HANDLE_VALUE) return;
        DWORD mode;
        if (!GetConsoleMode(console, &mode)) return;
        if (!(mode & ENABLE_VIRTUAL_TERMINAL_PROCESSING)) {
            mode |= ENABLE_VIRTUAL_TERMINAL_PROCESSING;
            SetConsoleMode(console, mode);
        }
        CONSOLE_SCREEN_BUFFER_INFO info{};
        if (!GetConsoleScreenBufferInfo(console, &info)) return;
        std::wstring cmd = enable ? L"\x1b[9m" : L"\x1b[29m";
        WriteConsoleW(console, cmd.c_str(), cmd.size(), nullptr, nullptr);
#endif
    }

    void TUI::Terminal::reset() {
#ifdef TINY_CPP_MY_OS_UNIX
        std::string cmd = "\x1b[0m";
        write(STDOUT_FILENO, cmd.c_str(), cmd.length());
#elif defined(TINY_CPP_MY_OS_WINDOWS)
        auto console = GetStdHandle(STD_OUTPUT_HANDLE);
        if (console == INVALID_HANDLE_VALUE) return;
        SetConsoleTextAttribute(console, FOREGROUND_RED | FOREGROUND_BLUE | FOREGROUND_GREEN);
#ifdef ENABLE_VIRTUAL_TERMINAL_PROCESSING
        std::wstring cmd = L"\x1b[0m";
        WriteConsoleW(console, cmd.c_str(), cmd.size(), nullptr, nullptr);
#endif
#endif
    }

    TUI::Terminal & TUI::Terminal::self() {
        return _terms;
    }

    TUI::Terminal & TUI::Terminal::print() {
        _print_mode = true;
        return _terms;
    }

    TUI::Terminal & TUI::Terminal::perror() {
        _print_mode = false;
        return _terms;
    }

    TUI::Terminal &TUI::Terminal::operator<<(bool expr) {
        if (_print_mode) print(expr ? "true" : "false");
        else             printError(expr ? "true" : "false");
        return *this;
    }

    TUI::Terminal &TUI::Terminal::operator<<(const wchar_t *expr) {
        std::wstringstream wss;
        wss << expr;
        if (_print_mode) printW(wss.str());
        else             printErrorW(wss.str());
        return *this;
    }

    TUI::Terminal & TUI::Terminal::operator<<(Terminal &) {
        return _terms;
    }

    std::string TUI::Terminal::endl() {
        return "\r\n";
    }

    bool TUI::Terminal::printFormattedText(const std::string &str, bool use_output_term) {
#ifdef TINY_CPP_MY_OS_UNIX
        write(use_output_term ? STDOUT_FILENO : STDERR_FILENO, str.data(), str.size());
        return true;
#elif defined(TINY_CPP_MY_OS_WINDOWS)
        auto console = GetStdHandle(use_output_term ? STD_OUTPUT_HANDLE : STD_ERROR_HANDLE);
        if (console == INVALID_HANDLE_VALUE) return false;
        if (!WriteConsoleA(console, str.c_str(), str.size(), nullptr, nullptr)) return false;
        return true;
#endif
    }

#ifdef TINY_CPP_MY_OS_WINDOWS
    TUI::InputEvent TUI::Terminal::parseInputRecord(void *input_record) {
        auto input = static_cast<PINPUT_RECORD>(input_record);
        InputEvent result{};
        if (input->EventType == KEY_EVENT) {
            result.type = InputEvent::Keyboard;
            result.input.keyboard.is_pressed = input->Event.KeyEvent.bKeyDown;
            SP_Keys sp_key{};
            auto& ev = input->Event.KeyEvent;
            bool is_alter_down = ev.dwControlKeyState & (LEFT_ALT_PRESSED | RIGHT_ALT_PRESSED);
            bool is_shift_down = ev.dwControlKeyState & SHIFT_PRESSED;
            // bool is_ctrl_down  = ev.dwControlKeyState & (LEFT_CTRL_PRESSED | RIGHT_CTRL_PRESSED);
            auto v_keycode = ev.wVirtualKeyCode;
            uint8_t ch = ev.uChar.AsciiChar;
            result.input.keyboard.key = KEY_SPECIAL;
            switch (v_keycode) {
                case VK_F1:
                    sp_key = SP_KEY_F1;
                    break;
                case VK_F2:
                    sp_key = SP_KEY_F2;
                    break;
                case VK_F3:
                    sp_key = SP_KEY_F3;
                    break;
                case VK_F4:
                    sp_key = SP_KEY_F4;
                    break;
                case VK_F5:
                    sp_key = SP_KEY_F5;
                    break;
                case VK_F6:
                    sp_key = SP_KEY_F6;
                    break;
                case VK_F7:
                    sp_key = SP_KEY_F7;
                    break;
                case VK_F8:
                    sp_key = SP_KEY_F8;
                    break;
                case VK_F9:
                    sp_key = SP_KEY_F9;
                    break;
                case VK_F10:
                    sp_key = SP_KEY_F10;
                    break;
                case VK_F11:
                    sp_key = SP_KEY_F11;
                    break;
                case VK_F12:
                    sp_key = SP_KEY_F12;
                    break;
                case VK_INSERT:
                    sp_key = SP_KEY_INSERT;
                    break;
                case VK_DELETE:
                    sp_key = SP_KEY_DELETE;
                    break;
                case VK_HOME:
                    sp_key = SP_KEY_HOME;
                    break;
                case VK_END:
                    sp_key = SP_KEY_END;
                    break;
                case VK_PRIOR:
                    sp_key = SP_KEY_PAGE_UP;
                    break;
                case VK_NEXT:
                    sp_key = SP_KEY_PAGE_DOWN;
                    break;
                case VK_CLEAR:
                    sp_key = SP_KEY_CENTER;
                    break;
                case VK_UP:
                    sp_key = SP_KEY_UP;
                    break;
                case VK_LEFT:
                    sp_key = SP_KEY_LEFT;
                    break;
                case VK_DOWN:
                    sp_key = SP_KEY_DOWN;
                    break;
                case VK_RIGHT:
                    sp_key = SP_KEY_RIGHT;
                    break;
                case VK_SNAPSHOT:
                    sp_key = SP_KEY_PRINTSCR;
                    break;
                case VK_CONTROL:
                    sp_key = SP_KEY_CTRL;
                    break;
                case VK_SHIFT:
                    sp_key = SP_KEY_SHIFT;
                    break;
                case VK_MENU:
                    sp_key = SP_KEY_ALT;
                    break;
                case VK_CAPITAL:
                    sp_key = SP_KEY_CAPSLOCK;
                    break;
                case VK_NUMLOCK:
                    sp_key = SP_KEY_NUMLOCK;
                    break;
                case VK_SCROLL:
                    sp_key = SP_KEY_SCROLL_LOCK;
                    break;
                default:
                    result.input.keyboard.key = ch > 0 ? ch : KEY_NONE;
                    break;
            }
            if (is_alter_down) {
                result.input.keyboard.key = KEY_SPECIAL;
                if (ch >= KEY_SPACE && ch < KEY_DEL) {
                    result.input.keyboard.key = ch + KEY_MODIFIER_ALTER;
                }
                else if (ch == KEY_BK) result.input.keyboard.key = KEY_ALT_BACKSPACE;
                else sp_key = SP_KEY_ALT;
            } else if (is_shift_down) {
                if (ch == KEY_TAB) {
                    result.input.keyboard.key = KEY_SPECIAL;
                    sp_key = SP_KEY_SHIFT_TAB;
                }
            // } else if (is_ctrl_down) {
            //     result.input.keyboard.key = KEY_SPECIAL;
            //     if (ch >= SP_KEY_CTRL_A && ch <= SP_KEY_CTRL_Z) {
            //         result.input.keyboard.sp_key = ch;
            //         return result;
            //     }
            }
            result.input.keyboard.sp_key = sp_key;
        } else if (input->EventType == MOUSE_EVENT) {
            result.type = InputEvent::Mouse;
            auto mouse_event = input->Event.MouseEvent;
            result.input.mouse.position.row = mouse_event.dwMousePosition.Y;
            result.input.mouse.position.column = mouse_event.dwMousePosition.X;
            result.input.mouse.is_pressed = false;
            if (mouse_event.dwEventFlags == MOUSE_WHEELED) {
                auto high = mouse_event.dwButtonState >> 24;
                if (high == 0) {
                    result.input.mouse.button = SP_MOUSE_WHEEL_UP;
                } else {
                    result.input.mouse.button = SP_MOUSE_WHEEL_DOWN;
                }
            } else if (mouse_event.dwEventFlags == MOUSE_MOVED) {
                result.input.mouse.button = SP_MOUSE_MOVED;
                result.input.mouse.is_pressed = mouse_event.dwButtonState > 0;
            } else {
                result.input.mouse.is_pressed = true;
                if (mouse_event.dwButtonState & FROM_LEFT_1ST_BUTTON_PRESSED) {
                    result.input.mouse.button = SP_MOUSE_LEFT_BUTTON;
                } else if (mouse_event.dwButtonState & RIGHTMOST_BUTTON_PRESSED) {
                    result.input.mouse.button = SP_MOUSE_RIGHT_BUTTON;
                } else if (mouse_event.dwButtonState & FROM_LEFT_2ND_BUTTON_PRESSED) {
                    result.input.mouse.button = SP_MOUSE_MIDDLE_BUTTON;
                } else {
                    result.input.mouse.button = SP_MOUSE_RELEASE;
                    result.input.mouse.is_pressed = false;
                }
            }
        }
        return result;
    }

    std::string TUI::Terminal::readLineOnRaw() {
        std::string result;
        size_t read_bytes = 0, dis_sum = 0;
        size_t cur_pos = 0, cur_text_pos = 0;
        auto start_pos = cursorPosition();

        HANDLE input_handle = GetStdHandle(STD_INPUT_HANDLE);
        HANDLE output_handle = GetStdHandle(STD_OUTPUT_HANDLE);

        if (input_handle == INVALID_HANDLE_VALUE ||
            output_handle == INVALID_HANDLE_VALUE) {
            return result;
        }

        auto writeConsole = [&](const std::wstring &text) {
            DWORD written = 0;
            WriteConsoleW(
                output_handle,
                text.data(),
                static_cast<DWORD>(text.size()),
                &written,
                nullptr
            );
        };

        auto writeConsoleUtf8 = [&](const std::string &text) {
            writeConsole(U8Code::string2Wide(text));
        };

        do {
            std::string temp;
            INPUT_RECORD input_record{};
            DWORD r_bytes = 0;

            if (!ReadConsoleInputW(input_handle, &input_record, 1, &r_bytes) || r_bytes == 0) break;
            read_bytes = 0;
            if (input_record.EventType != KEY_EVENT) continue;
            const auto &key_event = input_record.Event.KeyEvent;
            if (!key_event.bKeyDown) continue;
            const auto v_keycode = key_event.wVirtualKeyCode;
            if (v_keycode == VK_CONTROL || v_keycode == VK_SHIFT || v_keycode == VK_MENU) {
                continue;
            }

            const bool ctrl_down = (GetKeyState(VK_CONTROL) & 0x8000) != 0;
            const bool alt_down = (GetKeyState(VK_MENU) & 0x8000) != 0;

            if (!ctrl_down && !alt_down) {
                switch (v_keycode) {
                    case VK_RETURN:
                        temp = "\n";
                        break;
                    case VK_BACK:
                        temp = "\b";
                        break;
                    case VK_HOME:
                        temp = "\x1b[H";
                        break;
                    case VK_END:
                        temp = "\x1b[F";
                        break;
                    case VK_LEFT:
                        temp = "\x1b[D";
                        break;
                    case VK_RIGHT:
                        temp = "\x1b[C";
                        break;
                    default:
                        break;
                }
            }
            if (temp.empty()) {
                wchar_t wc[2] = {key_event.uChar.UnicodeChar, 0};
                if (wc[0] == L'\0') continue;
                std::wstring wide(wc, 1);
                temp = U8Code::wide2String(wide);
            }

            read_bytes = temp.size();
            if (KEY_ENTER(temp[0])) {
                writeConsole(L"\r\n");
                break;
            } else if (KEY_BACKSPACE(temp[0])) {
                if (!result.empty()) {
                    size_t ori_length = result.size();
                    size_t del_length = removeLastCharCount(result.substr(0, cur_text_pos));
                    if (del_length == 0 || cur_text_pos < del_length) {
                        continue;
                    }
                    char t[8]{};
                    size_t d = 0;
                    size_t s = cur_text_pos - del_length;
                    do {
                        t[d] = result[s + d];
                    } while (++d < del_length);
                    auto dis_len = wcwidth(*U8Code::string2Wide(t).c_str());
                    dis_sum -= dis_len;
                    if (cur_text_pos >= ori_length) {
                        result = result.substr(0, ori_length - del_length);
                    } else {
                        result = result.substr(0, cur_text_pos - del_length) + result.substr(cur_text_pos);
                    }
                    cur_text_pos -= del_length;
                    size_t ret = (cur_pos >= dis_len) ? cur_pos - dis_len : 0;
                    cur_pos = ret;
                    moveCursor(start_pos);
                    auto cover = std::string(ori_length, ' ');
                    writeConsoleUtf8(cover);
                    moveCursor(start_pos);
                    writeConsoleUtf8(result);
                    moveCursor(start_pos.row, start_pos.column + static_cast<uint32_t>(cur_pos));
                }
            } else if (temp[0] != '\x1b') {
                bool insert_mode = (cur_text_pos < result.size());

                if (!insert_mode) {
                    result += temp;
                    writeConsoleUtf8(temp);
                } else {
                    result.insert(cur_text_pos, temp);
                    auto insert_data = result.substr(cur_text_pos);
                    writeConsoleUtf8(insert_data);
                }

                cur_text_pos += read_bytes;

                if (read_bytes > 1) {
                    size_t dis_size{};
                    U8Code::splitUTF8(temp.data(), &dis_size);
                    cur_pos += dis_size;
                    dis_sum += dis_size;
                } else {
                    cur_pos += 1;
                    dis_sum += 1;
                }

                if (insert_mode) {
                    moveCursor(start_pos.row, start_pos.column + static_cast<uint32_t>(cur_pos));
                }
            } else if (strcmp(temp.c_str(), "\x1b[D") == 0) {
                // Left
                if (cur_text_pos == 0) continue;
                size_t mov_length = removeLastCharCount(result.substr(0, cur_text_pos));
                if (mov_length == 0 || cur_text_pos < mov_length) continue;

                char t[8]{};
                size_t d = 0;
                size_t s = cur_text_pos - mov_length;
                do {
                    t[d] = result[s + d];
                } while (++d < mov_length);

                auto dis_len = wcwidth(*U8Code::string2Wide(t).c_str());

                cur_text_pos -= mov_length;
                cur_pos = (cur_pos >= dis_len) ? cur_pos - dis_len : 0;
                moveLeftCursor(dis_len);
            } else if (strcmp(temp.c_str(), "\x1b[C") == 0) {
                // Right
                if (cur_text_pos == result.size()) continue;
                size_t mov_length = U8Code::splitFront(result.substr(cur_text_pos).c_str()).size();
                if (mov_length == 0) continue;
                char t[8]{};
                size_t d = 0;
                do {
                    t[d] = result[cur_text_pos + d];
                } while (++d < mov_length);
                auto dis_len = wcwidth(*U8Code::string2Wide(t).c_str());
                cur_text_pos += mov_length;
                cur_pos += dis_len;
                moveRightCursor(dis_len);
            } else if (strcmp(temp.c_str(), "\x1b[H") == 0 || strcmp(temp.c_str(), "\x1b[1~") == 0) {
                // Home
                cur_text_pos = 0;
                cur_pos = 0;
                moveCursor(start_pos);
            } else if (strcmp(temp.c_str(), "\x1b[F") == 0 || strcmp(temp.c_str(), "\x1b[4~") == 0) {
                // End
                cur_text_pos = result.size();
                cur_pos = dis_sum;
                moveCursor(start_pos.row, start_pos.column + static_cast<uint32_t>(cur_pos));
            }
        } while (true);

        return result;
    }


    size_t TUI::Terminal::removeLastCharCount(const std::string &buf) {
        if (buf.empty()) return 0;
        auto esc_pos = buf.rfind('\x1b');
        static auto is_csi = [](char c) -> bool {
            const auto& U = static_cast<uint8_t>(c);
            return U >= 0x40 && U <= 0x7e;
        };
        if (esc_pos != std::string::npos) {
            size_t dis = buf.size() - esc_pos;
            if (dis >= 3 && buf[esc_pos + 1] == '[') {
                size_t i = 3;   // find end of csi char.
                size_t t = 0;
                do {
                    t = esc_pos + i;
                    if (is_csi(buf[t])) break;
                } while (++i < dis && t < buf.size());
                if (esc_pos + i == buf.size() - 1) return i;
            }
        }
        size_t cnt = 0;
        for (size_t i = buf.size() - 1; ; --i) {
            cnt++;
            if ((static_cast<uint8_t>(buf[i]) & 0xc0) != 0x80) {
                break;
            }
            if (i == 0) break;
        }
        return cnt;
    }
#endif

#ifdef TINY_CPP_MY_OS_UNIX
    std::string TUI::Terminal::readLineOnRawEX() {
        std::string result;
        std::vector<std::string> text_buffer;
        size_t read_bytes = 0, dis_sum = 0;
        size_t cur_pos = 0, cur_text_pos = 0;
        auto start_pos = cursorPosition();
        do {
            char temp[64] = {};
            read_bytes = readAfterDelay(STDIN_FILENO, temp, 64);
            if (read_bytes < 0) break;
            if (KEY_ENTER(temp[0])) {
                auto enter = "\r\n";
                write(STDOUT_FILENO, enter, 2);
                break;
            } else if (KEY_BACKSPACE(temp[0])) {
                if (!result.empty()) {
                    size_t ori_length = result.size();
                    size_t del_length = removeLastCharCount(result.substr(0, cur_text_pos));
                    char t[8]{};
                    size_t d = 0, s = cur_text_pos - del_length;
                    do {
                        t[d] = result[s + d];
                    } while (++d < del_length);
                    auto dis_len = wcwidth(*U8Code::string2Wide(t).c_str());
                    dis_sum -= dis_len;
                    if (cur_text_pos >= ori_length) {
                        result = result.substr(0, ori_length - del_length);
                    } else {
                        result = result.substr(0, cur_text_pos - del_length) + result.substr(cur_text_pos);
                    }
                    cur_text_pos -= del_length;
                    size_t ret = cur_pos - dis_len;
                    cur_pos = (cur_pos < ret) ? cur_pos : ret;
                    moveCursor(start_pos);
                    auto cover = std::string(ori_length, ' ');
                    write(STDOUT_FILENO, cover.c_str(), cover.size());
                    moveCursor(start_pos);
                    write(STDOUT_FILENO, result.data(), result.size());
                    moveCursor({start_pos.row, start_pos.column + static_cast<uint32_t>(cur_pos)});
                }
            } else if (temp[0] != '\x1b') {
                bool insert_mode = (cur_text_pos < result.size());
                if (!insert_mode) {
                    result += temp;
                    write(STDOUT_FILENO, temp, read_bytes);
                } else {
                    result.insert(cur_text_pos, temp);
                    auto insert_data = result.substr(cur_text_pos);
                    write(STDOUT_FILENO, insert_data.data(), insert_data.size());
                }
                cur_text_pos += read_bytes;
                if (read_bytes > 1) {
                    size_t dis_size{};
                    U8Code::splitUTF8(temp, &dis_size);
                    cur_pos += dis_size;
                    dis_sum += dis_size;
                } else {
                    cur_pos += 1;
                    dis_sum += 1;
                }
                if (insert_mode) {
                    moveCursor({start_pos.row, start_pos.column + static_cast<uint32_t>(cur_pos)});
                }
            } else if (strcmp(temp, "\x1b[D") == 0) {  // Press Left key
                if (cur_text_pos == 0) continue;
                size_t mov_length = removeLastCharCount(result.substr(0, cur_text_pos));
                char t[8]{};
                size_t d = 0, s = cur_text_pos - mov_length;
                do {
                    t[d] = result[s + d];
                } while (++d < mov_length);
                auto dis_len = wcwidth(*U8Code::string2Wide(t).c_str());
                cur_text_pos -= mov_length;
                cur_pos -= dis_len;
                moveLeftCursor(dis_len);
            } else if (strcmp(temp, "\x1b[C") == 0) {  // Press Right key
                if (cur_text_pos == result.size()) continue;
                size_t mov_length = U8Code::splitFront(result.substr(cur_text_pos).c_str()).size();
                char t[8]{};
                size_t d = 0;
                do {
                    t[d] = result[cur_text_pos + d];
                } while (++d < mov_length);
                auto dis_len = wcwidth(*U8Code::string2Wide(t).c_str());
                cur_text_pos += mov_length;
                cur_pos += dis_len;
                moveRightCursor(dis_len);
            } else if (strcmp(temp, "\x1b[H") == 0 || strcmp(temp, "\x1b[1~") == 0) {  // Press Home key
                cur_text_pos = 0;
                cur_pos = 0;
                moveCursor(start_pos);
            } else if (strcmp(temp, "\x1b[F") == 0 || strcmp(temp, "\x1b[4~") == 0) {  // Press End key
                cur_text_pos = result.size();
                cur_pos = dis_sum;
                moveCursor({start_pos.row, start_pos.column + static_cast<uint32_t>(cur_pos)});
            }
        } while (read_bytes > 0);
        return result;
    }

    bool TUI::Terminal::isReady(int fd) {
        fd_set sets;
        FD_ZERO(&sets);
        FD_SET(fd, &sets);

        timeval internal = {0, 0};
        auto ret = select(fd + 1, &sets, nullptr, nullptr, &internal);
        if (ret < 0) return false;
        return FD_ISSET(fd, &sets);
    }

    bool TUI::Terminal::pushBuffers(int fd, size_t msecs) {
        fd_set sets;
        FD_ZERO(&sets);
        FD_SET(fd, &sets);

        timeval internal;
        internal.tv_sec = msecs / 1000;
        internal.tv_usec = (msecs % 1000) * 1000;
        auto ret = select(fd + 1, &sets, nullptr, nullptr, &internal);
        if (ret < 0 || !FD_ISSET(fd, &sets)) {
            return false;
        }
        size_t preread_cnt = 0;
        ioctl(STDIN_FILENO, FIONREAD, &preread_cnt);
        std::string buf(preread_cnt, '\0');
        ssize_t read_cnt = 0;
        
        read_cnt = ::read(fd, &buf[0], preread_cnt);
        _temp_buffers.insert(_temp_buffers.end(), buf.begin(), buf.begin() + read_cnt);
        
        return true;
    }

    bool TUI::Terminal::nextBuffers(std::string& buffer) {
        if (_temp_buffers.empty()) return false;
        buffer.clear();
        const size_t BUF_SIZE = _temp_buffers.size();
        // If the first char is `ESC`, start parsing.
        if (_temp_buffers[0] == '\x1b') {
            // If getting the current cursor position, discard it.
            int a = 0, b = 0;
            if (sscanf(_temp_buffers.c_str(), "\x1b[%d;%dR", &a, &b) == 2) {
                size_t del_cnt = 4 + std::to_string(a).size() + std::to_string(b).size();
                _temp_buffers.erase(_temp_buffers.begin(), _temp_buffers.begin() + del_cnt);

                return true;
            }
            // Check is only press Esc key.
            if (BUF_SIZE == 1) {
                buffer += _temp_buffers[0];
                _temp_buffers.erase(_temp_buffers.begin());
                return true;
            }
            // Meta key binding
            if (BUF_SIZE == 2) {
                buffer += _temp_buffers;
                _temp_buffers.erase(_temp_buffers.begin(), _temp_buffers.begin() + 2);
                return true;
            }
            // Parsing mouse
            // For Old X10
            if (_temp_buffers[2] == 'M') {
                buffer += _temp_buffers;
                _temp_buffers.clear();
                return true;
            }

            // For SGR
            if (_temp_buffers[2] == '<') {
                size_t dis = 1;
                while (true) {
                    if (_temp_buffers[2 + dis] == 'M' || _temp_buffers[2 + dis] == 'm') break;
                    dis++;
                }
                buffer += _temp_buffers.substr(0, dis + 3);
                _temp_buffers.erase(_temp_buffers.begin(), _temp_buffers.begin() + (dis + 3));
                return true;
            }
            // Parsing Special Keys
            if (_temp_buffers[1] == 'O') {
                buffer += _temp_buffers.substr(0, 3);
                _temp_buffers.erase(_temp_buffers.begin(), _temp_buffers.begin() + 3);
                return true;
            }
            if (BUF_SIZE > 3 && _temp_buffers[3] == '~') {
                buffer += _temp_buffers.substr(0, 4);
                _temp_buffers.erase(_temp_buffers.begin(), _temp_buffers.begin() + 4);
                return true;
            }
            if (BUF_SIZE > 3 && _temp_buffers[2] == '[') {
                buffer += _temp_buffers.substr(0, 4);
                _temp_buffers.erase(_temp_buffers.begin(), _temp_buffers.begin() + 4);
                return true;
            }
            if (BUF_SIZE > 4 && _temp_buffers[4] == '~') {
                buffer += _temp_buffers.substr(0, 5);
                _temp_buffers.erase(_temp_buffers.begin(), _temp_buffers.begin() + 5);
                return true;
            }
            if (_temp_buffers[2] >= 'A' && _temp_buffers[2] <= 'H') {
                buffer += _temp_buffers.substr(0, 3);
                _temp_buffers.erase(_temp_buffers.begin(), _temp_buffers.begin() + 3);
                return true;
            }
            if (_temp_buffers[1] == '[' && _temp_buffers[2] == 'Z') {
                buffer += _temp_buffers.substr(0, 3);
                _temp_buffers.erase(_temp_buffers.begin(), _temp_buffers.begin() + 3);
                return true;
            }
        }
        // Only single char
        buffer += *_temp_buffers.begin();
        _temp_buffers.erase(_temp_buffers.begin());
        return true;
    }

    ssize_t TUI::Terminal::readAfterDelay(int fd, void* buffer, size_t size, size_t delay) {
        fd_set sets;
        FD_ZERO(&sets);
        FD_SET(fd, &sets);

        timeval internal;
        internal.tv_sec = delay / 1000;
        internal.tv_usec = (delay % 1000) * 1000;
        auto ret = select(fd + 1, &sets, nullptr, nullptr, &internal);
        if (ret == -1) return -1;
        return ::read(fd, buffer, size);
    }

    ssize_t TUI::Terminal::writeAfterDelay(int fd, void* buffer, size_t size, size_t delay) {
        fd_set sets;
        FD_ZERO(&sets);
        FD_SET(fd, &sets);

        timeval internal;
        internal.tv_sec = delay / 1000;
        internal.tv_usec = (delay % 1000) * 1000;
        auto ret = select(fd + 1, &sets, nullptr, nullptr, &internal);
        if (ret == -1) return -1;
        return write(fd, buffer, size);
    }

    size_t TUI::Terminal::removeLastCharCount(const std::string& buf) {
        if (buf.empty()) return 0;
        auto esc_pos = buf.rfind('\x1b');
        static auto is_csi = [](char c) -> bool {
            const auto& U = static_cast<uint8_t>(c);
            return U >= 0x40 && U <= 0x7e;
        };
        if (esc_pos != std::string::npos) {
            size_t dis = buf.size() - esc_pos;
            if (dis >= 3 && buf[esc_pos + 1] == '[') {
                size_t i = 3;   // find end of csi char.
                size_t t = 0;
                do {
                    t = esc_pos + i;
                    if (is_csi(buf[t])) break;
                } while (++i < dis && t < buf.size());
                if (esc_pos + i == buf.size() - 1) return i;
            }
        }
        size_t cnt = 0;
        for (size_t i = buf.size() - 1; ; --i) {
            cnt++;
            if ((static_cast<uint8_t>(buf[i]) & 0xc0) != 0x80) {
                break;
            }
            if (i == 0) break;
        }
        return cnt;
    }

    TUI::InputEvent TUI::Terminal::parseInputEvent(const char *signal) {
        InputEvent result{};
        std::string temp_cmd = signal;
        bool sp_flag = false;
        
#ifdef TINY_CPP_USE_GPM
        sp_flag = NEED_USE_GPM();
#endif
        if (!sp_flag && temp_cmd.empty()) return result;
        bool ok = false;
        auto mouse = parseMouseEvent(temp_cmd, ok);
        if (ok) {
            result.type = InputEvent::Mouse;
            result.input.mouse = mouse;
            return result;
        }
        auto keyboard = parseKeyboardEvent(temp_cmd, ok);
        if (ok) {
            result.type = InputEvent::Keyboard;
            result.input.keyboard = keyboard;
        }
        return result;
    }

    TUI::KeyEvent TUI::Terminal::parseKeyboardEvent(const std::string& buf, bool& ok) {
        InputEvent::Input::Keyboard keyboard{};
        keyboard.is_pressed = true;
        if (buf.size() > 1) {
            if (buf.front() == '\x1b') {
                if (buf == "\x1bOP" || buf == "\x1b[[A") {
                    keyboard.sp_key = SP_KEY_F1;
                } else if (buf == "\x1bOQ" || buf == "\x1b[[B") {
                    keyboard.sp_key = SP_KEY_F2;
                } else if (buf == "\x1bOR" || buf == "\x1b[[C") {
                    keyboard.sp_key = SP_KEY_F3;
                } else if (buf == "\x1bOS" || buf == "\x1b[[D") {
                    keyboard.sp_key = SP_KEY_F4;
                } else if (buf == "\x1b[15~" || buf == "\x1b[[E") {
                    keyboard.sp_key = SP_KEY_F5;
                } else if (buf == "\x1b[17~") {
                    keyboard.sp_key = SP_KEY_F6;
                } else if (buf == "\x1b[18~") {
                    keyboard.sp_key = SP_KEY_F7;
                } else if (buf == "\x1b[19~") {
                    keyboard.sp_key = SP_KEY_F8;
                } else if (buf == "\x1b[20~") {
                    keyboard.sp_key = SP_KEY_F9;
                } else if (buf == "\x1b[21~") {
                    keyboard.sp_key = SP_KEY_F10;
                } else if (buf == "\x1b[23~") {
                    keyboard.sp_key = SP_KEY_F11;
                } else if (buf == "\x1b[24~") {
                    keyboard.sp_key = SP_KEY_F12;
                } else if (buf == "\x1b[2~") {
                    keyboard.sp_key = SP_KEY_INSERT;
                } else if (buf == "\x1b[3~") {
                    keyboard.sp_key = SP_KEY_DELETE;
                } else if (buf == "\x1b[H" || buf == "\x1b[1~") {
                    keyboard.sp_key = SP_KEY_HOME;
                } else if (buf == "\x1b[F" || buf == "\x1b[4~") {
                    keyboard.sp_key = SP_KEY_END;
                } else if (buf == "\x1b[5~") {
                    keyboard.sp_key = SP_KEY_PAGE_UP;
                } else if (buf == "\x1b[6~") {
                    keyboard.sp_key = SP_KEY_PAGE_DOWN;
                } else if (buf == "\x1b[A") {
                    keyboard.sp_key = SP_KEY_UP;
                } else if (buf == "\x1b[D") {
                    keyboard.sp_key = SP_KEY_LEFT;
                } else if (buf == "\x1b[B") {
                    keyboard.sp_key = SP_KEY_DOWN;
                } else if (buf == "\x1b[C") {
                    keyboard.sp_key = SP_KEY_RIGHT;
                } else if (buf == "\x1b[E" || buf == "\x1b[G") {
                    keyboard.sp_key = SP_KEY_CENTER;
                } else if (buf == "\x1b[Z") {
                    keyboard.sp_key = SP_KEY_SHIFT_TAB;
                } else if (buf.size() == 2) {
                    if (buf[1] > KEY_NULL && buf[1] <= KEY_DEL) {
                        if (buf[1] == KEY_DEL) keyboard.key = KEY_ALT_BACKSPACE;
                        else keyboard.key = static_cast<uint8_t>(buf[1]) + KEY_MODIFIER_ALTER;
                    }
                    keyboard.sp_key = SP_KEY_NONE;
                    ok = true;
                    return keyboard;
                }
            }
            if (keyboard.sp_key != SP_KEY_UNKNOWN) {
                keyboard.key = KEY_SPECIAL;
                ok = true;
                return keyboard;
            }
        } else if (buf.size() == 1) {
            keyboard.key = buf.front();
            keyboard.sp_key = SP_KEY_UNKNOWN;
            ok = true;
            return keyboard;
        }
        ok = false;
        return keyboard;
    }

    TUI::MouseEvent TUI::Terminal::parseMouseEvent(const std::string& buf, bool& ok) {
        MouseEvent mouse{};
#ifdef TINY_CPP_USE_GPM
        if (NEED_USE_GPM()) {
            if (_gpm_fd == 0 || _gpm_connector.pid == 0) return mouse;
            Gpm_Event event{};
            fd_set read_set;
            FD_ZERO(&read_set);
            FD_SET(_gpm_fd, &read_set);
            timeval internal;
            internal.tv_sec = 0;
            internal.tv_usec = 50000;
            select(_gpm_fd + 1, &read_set, nullptr, nullptr, &internal);
            if (FD_ISSET(gpm_fd, &read_set) && Gpm_GetEvent(&event) > 0) {
                mouse.position.row = event.y;
                mouse.position.column = event.x;
                if (event.type & GPM_MOVE || event.type & GPM_DRAG) {
                    mouse.button = SP_MOUSE_MOVED;
                } else if (event.type & GPM_DOWN) {
                    // Do nothing, and continue...
                } else if (event.type & GPM_UP) {
                    mouse.button = SP_MOUSE_RELEASE;
                    ok = true;
                    return mouse;
                } else {
                    ok = false;
                    return mouse;
                }
                mouse.is_pressed = (event.buttons > 0);
                if (mouse.is_pressed) {
                    if (event.buttons & GPM_B_LEFT) {
                        mouse.button = SP_MOUSE_LEFT_BUTTON;
                    } else if (event.buttons & GPM_B_RIGHT) {
                        mouse.button = SP_MOUSE_RIGHT_BUTTON;
                    } else if (event.buttons & GPM_B_MIDDLE) {
                        mouse.button = SP_MOUSE_MIDDLE_BUTTON;
                    }
                }
                if (event.wdy > 0) mouse.button = SP_MOUSE_WHEEL_UP;
                else if (event.wdy < 0) mouse.button = SP_MOUSE_WHEEL_DOWN;
                ok = true;
                return mouse;
            }
            ok = false;
            return mouse;
        }
#endif
        uint32_t ev_type, row, col;
        bool is_invalid = false;
        // X10 Mode
        if (buf.size() > 2 && buf[2] == 'M') {
            ev_type = buf[3] - 32;
            col = buf[4] - 32;
            row = buf[5] - 32;
            mouse.is_pressed = (ev_type != 3);
        } else {
            // SGR Mode
            bool is_big_M = (buf[buf.size() - 1] == 'M');
            if (sscanf(buf.c_str(), "\x1b[<%d;%d;%d", &ev_type, &col, &row) != 3) {
                mouse.button = SP_MOUSE_UNKNOWN;
                is_invalid = true;
            } else {
                if (is_big_M) {
                    mouse.is_pressed = (ev_type != 35) && (ev_type != 64) && (ev_type != 65);
                } else {
                    mouse.is_pressed = false;
                }
            }
        }

        if (is_invalid) {
            ok = false;
            return mouse;
        }

        mouse.position.row = row - 1;
        mouse.position.column = col - 1;

        switch (ev_type) {
            case 0:
                mouse.button = SP_MOUSE_LEFT_BUTTON;
                break;
            case 1:
                mouse.button = SP_MOUSE_MIDDLE_BUTTON;
                break;
            case 2:
                mouse.button = SP_MOUSE_RIGHT_BUTTON;
                break;
            case 3:
                mouse.button = SP_MOUSE_RELEASE;
                break;
            case 32:
            case 33:
            case 34:
            case 35:
                mouse.button = SP_MOUSE_MOVED;
                break;
            case 64:
                mouse.button = SP_MOUSE_WHEEL_UP;
                break;
            case 65:
                mouse.button = SP_MOUSE_WHEEL_DOWN;
                break;
        }
        if (!mouse.is_pressed && mouse.button >= SP_MOUSE_LEFT_BUTTON && mouse.button <= SP_MOUSE_RIGHT_BUTTON) {
            mouse.button = SP_MOUSE_RELEASE;
        }

        ok = true;
        return mouse;
    }
#endif

    TUI::Terminal& TUI::TStyle::bg(Color color, bool intense) {
        Terminal::setBackgroundColor(color, intense);
        return Terminal::self();
    }

    TUI::Terminal& TUI::TStyle::bg(uint8_t r, uint8_t g, uint8_t b) {
        Terminal::setBackgroundColor(r, g, b);
        return TUI::Terminal::self();
    }

    TUI::Terminal& TUI::TStyle::fg(Color color, bool intense) {
        Terminal::setForegroundColor(color, intense);
        return TUI::Terminal::self();
    }

    TUI::Terminal& TUI::TStyle::fg(uint8_t r, uint8_t g, uint8_t b) {
        Terminal::setForegroundColor(r, g, b);
        return TUI::Terminal::self();
    }

    TUI::Terminal& TUI::TStyle::bold(bool enabled) {
        Terminal::setBolder(enabled);
        return TUI::Terminal::self();
    }

    TUI::Terminal& TUI::TStyle::italic(bool enabled) {
        Terminal::setItalic(enabled);
        return TUI::Terminal::self();
    }

    TUI::Terminal& TUI::TStyle::underline(bool enabled) {
        Terminal::setUnderline(enabled);
        return TUI::Terminal::self();
    }

    TUI::Terminal& TUI::TStyle::blink(bool enabled) {
        Terminal::setBlinking(enabled);
        return TUI::Terminal::self();
    }

    TUI::Terminal& TUI::TStyle::reverse(bool enabled) {
        Terminal::setReverseColor(enabled);
        return TUI::Terminal::self();
    }

    TUI::Terminal& TUI::TStyle::showcur() {
        Terminal::setCursorVisible(true);
        return TUI::Terminal::self();
    }

    TUI::Terminal& TUI::TStyle::hidecur() {
        Terminal::setCursorVisible(false);
        return TUI::Terminal::self();
    }

    TUI::Terminal &TUI::TStyle::striketh(bool enabled) {
        Terminal::setStrikethrough(enabled);
        return TUI::Terminal::self();
    }

    TUI::Terminal& TUI::TStyle::reset() {
        Terminal::reset();
        return TUI::Terminal::self();
    }
}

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
