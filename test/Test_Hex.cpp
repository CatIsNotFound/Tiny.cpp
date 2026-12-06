
#include <any>

#include "../src/Tiny.hpp"
#include <bitset>
#include <map>
#include <tuple>
using namespace Tiny;
using namespace OS;

#ifdef TINY_CPP_MY_OS_WINDOWS
#define SPLASH '\\'
#else
#define SPLASH '/'
#endif
/// Macro define
#define READ_FILE_MAX_SIZE  8_KB
#define READ_FILE_SIZE_WARN 32_KB
#define MAX_HISTORY_SIZE    2_KB
#define FLAG_MSG_ERROR      1
#define FLAG_MSG_QUEST      2
#define FLAG_MSG_INFO       3
#define FLAG_MSG_WARN       4
#define FLAG_BIG_FILE_SIZE  8

#define STYLE_DEFAULT                0
#define STYLE_BOLD_TEXT              1
#define STYLE_SELECTED_TEXT          2
#define STYLE_EDIT_TEXT              3
#define STYLE_VIEW_STATUS            4
#define STYLE_EDIT_STATUS            5
#define STYLE_VISUAL_STATUS          6
#define STYLE_MSG_ERROR              7
#define STYLE_MSG_QUEST              8
#define STYLE_MSG_WARN               9
#define STYLE_MSG_ERROR_BTN          10
#define STYLE_MSG_QUEST_BTN          11
#define STYLE_MSG_WARN_BTN           12
#define STYLE_MSG_SHADOW             13
#define STYLE_STATUS                 14
#define STYLE_SUB_TITLE              15
#define STYLE_HIST_1                 16
#define STYLE_HIST_2                 17

#define CON_VIEW_MODE           1
#define CON_EDIT_MODE           2
#define CON_VISUAL_MODE         4
#define CON_UNSET_MODE          7
#define CON_HISTORY_SUB         8
#define CON_MSG_BOX             128

#define EDIT_INS_MODE           1
#define EDIT_CHAR_MODE          2
#define EDIT_IS_USER_TYPED      128

enum class EditMode : uint8_t {
    Single, Multiple
};

struct SingleData {
    uint8_t old_data{};
    uint8_t new_data{};
};

struct MultipleData {
    std::vector<uint8_t> old_data;
    std::vector<uint8_t> new_data;
};

struct EditRecord {
    size_t file_pos{};
    size_t start_rows{};
    size_t page{};
    size_t index{};
    EditMode edit_mode{};
    std::tuple<SingleData, MultipleData> data{};
};

struct MappedPosition {
    size_t file_pos{};
    size_t page{};
    size_t index{};
};

/// Global Variables
static std::string               g_msg_title{};
static std::string               g_msg_text{};
static std::vector<std::string>  g_msg_text_splitted{};
static std::string               g_msg_btn_yes{};
static std::string               g_msg_btn_no{};
static std::string               g_msg_btn_ok{"OK"};
static std::function<void(uint8_t)> g_msg_event{};
static uint8_t                   g_msg_opt{};
static std::atomic<uint8_t>      g_con_mode{CON_VIEW_MODE};
static std::vector<std::string>  g_utf8_text;
static TUI::TermStyleList        g_style_list;
static FileSnapShot              g_filesnap{FileSnapShot::Metadata};
static std::shared_ptr<File>     g_file{};
static std::map<size_t,FileData> g_file_datas{};
static std::string               g_fname{};
static std::string               g_sfname{};
static std::bitset<32>           g_flags{};
static uint64_t                  g_cur_row{};
static size_t                    g_cur_pos{};
static TUI::Position             g_edit_cur_position{}, g_editing_cursor{};
static size_t                    g_file_size{};
static size_t                    g_hist_st{};
static std::vector<EditRecord>   g_edit_history{}, g_undo_history{};
static std::atomic<bool>         g_need_update{}, g_files_changed{}, g_need_quit{}, g_is_editing{}, g_ignore{};
static std::atomic<uint8_t>      g_edit_flag{};
static uint16_t                  g_user_input{};
// static std::mutex                g_mutex{};
// static std::condition_variable   g_con_var{};

template <typename T>
T clamp(const T& value, const T& min, const T& max) {
    T m{min}, n{max};
    if (min > max) {
        m = max;
        n = min;
    }
    return value < m ? m : (value > n ? n : value);
}

template <typename T>
T min(const T& v1, const T& v2) {
    return v1 < v2 ? v1 : v2;
}

template <typename T>
T max(const T& v1, const T& v2) {
    return v1 < v2 ? v2 : v1;
}

bool isHexDigit(uint8_t c) {
    return (c >= '0' && c <= '9') || (c >= 'a' && c <= 'f') || (c >= 'A' && c <= 'F');
}

std::vector<std::string> split(const std::string &s, char delimiter) {
    std::vector<std::string> elems;
    std::string temp;
    for (auto& c : s) {
        if (c == delimiter) {
            elems.push_back(temp);
            temp.clear();
            continue;
        }
        temp += c;
    }
    if (!temp.empty()) elems.push_back(temp);
    return elems;
}

void setMessageBox(uint8_t type, const std::string& title, const std::string& context,
                   std::function<void(uint8_t)>&& event, const std::string& btn1 = {},
                   const std::string& btn2 = {}) {
    g_flags.reset(FLAG_MSG_ERROR);
    g_flags.reset(FLAG_MSG_QUEST);
    g_flags.reset(FLAG_MSG_WARN);
    g_flags.set(type);
    g_msg_title = title;
    g_msg_text = context;
    g_msg_text_splitted = split(context, '\n');
    g_msg_event = std::move(event);
    g_utf8_text = U8Code::splitUTF8(g_msg_text.data());
    if (type == FLAG_MSG_QUEST) {
        g_msg_btn_yes = btn1;
        g_msg_btn_no  = btn2;
    } else {
        g_msg_btn_ok  = btn1;
    }
}

bool isLoadedAll(size_t* sum_page = nullptr, std::vector<size_t>* no_load_page = nullptr);

size_t readCurrentFile(size_t page, int count = 1, bool close_file = true) {
    auto old_path = g_file->path();
    if (!g_file->isOpen()) {
        g_file->setPath(g_filesnap[0]);
        if (!g_file->open(OS::ReadOnly)) return 0;
    }
    if (count == 0) count = 2147483647;
    size_t ret = 0;
    while (count--) {
        auto distance = READ_FILE_MAX_SIZE * page;
        if (distance > g_file->fileSize()) {
            if (close_file) g_file->close();
            return ret;
        }
        g_file->moveFromBegin(distance);
        g_file_datas[page++] = g_file->read(READ_FILE_MAX_SIZE);
        ret += 1;
    }
    if (close_file) g_file->close();
    return ret;
}

bool writePagesToFile(bool write_completely, size_t* written_page = nullptr) {
    if (write_completely) {
        std::vector<size_t> no_loaded_list;
        isLoadedAll(nullptr, &no_loaded_list);
        while (!no_loaded_list.empty()) {
            if (!readCurrentFile(no_loaded_list.back(), 1, false)) {
                return false;
            }
            no_loaded_list.pop_back();
        }
    }
    File file(g_fname, WriteOnly | Truncate);
    if (!g_filesnap[0].isFile()) return false;
    if (written_page) *written_page = 0;
    size_t pages = g_file_size / READ_FILE_MAX_SIZE;
    for (size_t p = 0; p <= pages; ++p) {
        if (!file.write(g_file_datas[p])) {
            file.close();
            return false;
        }
        if (written_page) *written_page += 1;
    }
    file.close();
    return true;
}

uint8_t writeSomeToFile(bool update_info = false) {
    OS::File file(g_fname, OS::OpenMode::WriteOnly);
    if (!g_filesnap[0].isFile()) return false;
    size_t fpos = 0;
    for (auto& pair : g_file_datas) {
        auto st_pos = pair.first * READ_FILE_MAX_SIZE;
        file.moveFromBegin(st_pos);
        if (!file.write(pair.second)) {
            return false;
        }
    }
    file.close();
    if (update_info) {
        g_files_changed.store(true);
    }
    return true;
}

bool isLoadedAll(size_t* sum_page, std::vector<size_t>* no_load_page) {
    size_t page = g_file_size / READ_FILE_MAX_SIZE;
    if (sum_page) *sum_page = page;
    if (no_load_page) {
        no_load_page->clear();
        for (size_t p = 0; p <= page; ++p) {
            if (g_file_datas.find(p) == g_file_datas.end()) {
                no_load_page->emplace_back(p);
            }
        }
    }
    return g_file_datas.size() < page + 1;
}

enum class Where : uint8_t {
    Begin, NextRow, NextPage, PrevRow, PrevPage, End, FileCursor
};

void movePosition(Where where, size_t distance = 0) {
    auto& scr_size = TUI::TermBuffer::self().screenSize();
    switch (where) {
        case Where::Begin:
            g_cur_row = distance;
            break;
        case Where::NextRow:
            g_cur_row = min(static_cast<uint64_t>(g_file_size / 16), g_cur_row + 1);
            break;
        case Where::NextPage:
            g_cur_row = min(g_cur_row + scr_size.height - 2, static_cast<uint64_t>(g_file_size / 16));
            break;
        case Where::PrevRow:
            if (g_cur_row > 0) g_cur_row -= 1;
            break;
        case Where::PrevPage:
            g_cur_row = g_cur_row < scr_size.height - 2 ? 0 : g_cur_row - scr_size.height + 2;
            break;
        case Where::End:
            g_cur_row = g_file_size / 16;
            break;
        case Where::FileCursor:
            g_cur_row = distance / 16;
            break;
    }
}

void mapTextCursorToPosition(const TUI::Position& text_pos, TUI::Position* for_hex, TUI::Position* for_text) {
    if (for_hex) *for_hex = {text_pos.row, text_pos.column * 3 + 9};
    if (for_text) *for_text = {text_pos.row, text_pos.column + 57};
}

void drawEditor(TUI::TermBuffer& renderer) {
    auto scr_size = renderer.screenSize();
    static const TUI::Size SIZE(74, 3);
    renderer.fillScreen();
    if (scr_size.width < SIZE.width || scr_size.height < SIZE.height) {
        renderer.drawString({0, 0}, "Please resize the terminal window!");
        return;
    }
    TUI::Position temp_pos, text_pos{0, 57};
    size_t cur_no = g_cur_row * 16;
    // size_t old_cur_no = cur_no;
    renderer.drawString(temp_pos, "{:*0#8X}", g_style_list[STYLE_BOLD_TEXT], cur_no);
    temp_pos.column += 9;
    bool is_done{};
    size_t cur_text_pos = cur_no % READ_FILE_MAX_SIZE;
    size_t cur_page = cur_no / READ_FILE_MAX_SIZE;
    size_t idx = cur_text_pos;
    size_t i = 0;
    for (size_t r = 0; r < scr_size.height - 1; ++r) {
        for (size_t c = 0; c < 16; ++c) {
            if (g_file_datas.find(cur_page) == g_file_datas.end()) {
                readCurrentFile(cur_page);
            }
            if (idx >= READ_FILE_MAX_SIZE) {
                if (cur_page * READ_FILE_MAX_SIZE >= g_file_size) {
                    is_done = true;
                    break;
                }
                cur_page += 1;
                idx = 0;
                if (g_file_datas.find(cur_page) == g_file_datas.end()) {
                    readCurrentFile(cur_page);
                }
            }
            if (cur_no + (idx % 16) >= g_file_size) {
                is_done = true;
                break;
            }
            auto data = g_file_datas[cur_page][idx++];
            bool is_char = data >= ' ' && data <= '~';
            if (g_con_mode.load() & CON_VIEW_MODE) {
                renderer.drawString(temp_pos, "{:*0#2X}", g_style_list[STYLE_DEFAULT], data);
                renderer.set(text_pos, is_char ? data : '.', g_style_list[is_char ? STYLE_DEFAULT : STYLE_BOLD_TEXT]);
            } else if (g_con_mode.load() & CON_EDIT_MODE) {
                if (g_edit_cur_position.row == r && g_edit_cur_position.column == c) {
                    renderer.drawString(temp_pos, "{:*0#2X}",
                                g_style_list[g_edit_flag & EDIT_CHAR_MODE ? STYLE_SELECTED_TEXT : STYLE_EDIT_TEXT], data);
                    renderer.set(text_pos, is_char ? data : '.',
                                g_style_list[g_edit_flag & EDIT_CHAR_MODE ? STYLE_EDIT_TEXT : STYLE_SELECTED_TEXT]);
                } else {
                    renderer.drawString(temp_pos, "{:*0#2X}", g_style_list[STYLE_DEFAULT], data);
                    renderer.set(text_pos, is_char ? data : '.', g_style_list[is_char ? STYLE_DEFAULT : STYLE_BOLD_TEXT]);
                }
            }
            if (++i == 16) {
                temp_pos.row += 1;
                temp_pos.column = 0;
                text_pos.row += 1;
                text_pos.column = 57;
                cur_no += 16;
                if (temp_pos.row + 1 >= scr_size.height) {
                    break;
                }
                renderer.drawString(temp_pos, "{:*0#8X}", g_style_list[STYLE_BOLD_TEXT], cur_no);
                temp_pos.column = 9;
                i = 0;
            } else {
                temp_pos.column += 3;
                text_pos.column += 1;
            }
        }
        if (is_done) break;
    }
    if (g_con_mode.load() & CON_VIEW_MODE) {
        renderer.fillRows(scr_size.height - 1, scr_size.height, ' ', g_style_list[STYLE_VIEW_STATUS]);
        auto temp = g_sfname.size() > 16 ? g_sfname.substr(0, 13) : g_sfname;
        if (g_sfname.size() > 16) temp += "...";
        auto cur_sz = static_cast<float>(g_cur_row) * 16;
        auto file_sz = static_cast<float>(g_file_size);
        auto per_10 = file_sz > 0 ? static_cast<int>(cur_sz / file_sz * 10000.f) : 0;
        auto mod = per_10 % 100;
        if (mod % 100 >= 50) per_10 += 100 - mod;
        renderer.drawString({scr_size.height - 1, 0},
            "{:<16s} {:>10}(0x{:*0#8X}) ({:>3.2f}%)",
            g_style_list[STYLE_VIEW_STATUS], temp, g_file_size, g_file_size, static_cast<float>(per_10) / 100.f);
    } else if (g_con_mode.load() & CON_EDIT_MODE) {
        renderer.fillRows(scr_size.height - 1, scr_size.height, ' ', g_style_list[STYLE_STATUS]);
        renderer.drawString({scr_size.height - 1, 0},
            "<5>{}<14>{:{}c} {:#3d}:{:<#3d} {}",
            g_style_list, "[EDIT]", scr_size.width - 20, ' ',
            g_edit_cur_position.row, g_edit_cur_position.column,
            g_edit_flag & EDIT_INS_MODE ? "<5>INS" : "FILL");
        if ((g_edit_flag & EDIT_INS_MODE)) {
            TUI::Position for_hex, for_text;
            mapTextCursorToPosition(g_editing_cursor, &for_hex, &for_text);
            char c = static_cast<char>(g_user_input);
            if (g_edit_flag & EDIT_IS_USER_TYPED) {
                if (g_is_editing.load()) {
                    renderer.drawString(for_hex, "{:*0#2X}", g_style_list[g_edit_flag & EDIT_CHAR_MODE ? STYLE_SELECTED_TEXT : STYLE_EDIT_TEXT],
                        g_user_input);
                    renderer.drawString(for_text, "{:c}", g_style_list[g_edit_flag & EDIT_CHAR_MODE ? STYLE_EDIT_TEXT : STYLE_SELECTED_TEXT],
                        c >= 32 && c <= 127 ? c : '.');
                } else {
                    renderer.drawString(for_hex, "  ", g_style_list[g_edit_flag & EDIT_CHAR_MODE ? STYLE_SELECTED_TEXT : STYLE_EDIT_TEXT]);

                    renderer.drawString(for_text, " ", g_style_list[g_edit_flag & EDIT_CHAR_MODE ? STYLE_EDIT_TEXT : STYLE_SELECTED_TEXT],
                        c >= 32 && c <= 127 ? c : '.');
                }
            }
        }
    } else if (g_con_mode.load() & CON_VISUAL_MODE) {
        renderer.fillRows(scr_size.height - 1, scr_size.height, ' ', g_style_list[STYLE_VISUAL_STATUS]);
        renderer.drawString({scr_size.height - 1, 0},
            "{:<16s} {:>10}(0x{:*0#8X})",
            g_style_list[STYLE_VISUAL_STATUS], "[VISUAL MODE]", g_file_size, g_file_size);
    }
}

void drawMessageBox(TUI::TermBuffer& renderer) {
    // renderer.fillScreen();
    auto scr_size = renderer.screenSize();
    uint8_t msg_type{};
    TUI::TermStyle* main_style{}, *btn_style{};
    if (g_flags.test(FLAG_MSG_ERROR)) {
        main_style = &g_style_list[STYLE_MSG_ERROR];
        btn_style = &g_style_list[STYLE_MSG_ERROR_BTN];
        msg_type = FLAG_MSG_ERROR;
    } else if (g_flags.test(FLAG_MSG_QUEST)) {
        main_style = &g_style_list[STYLE_MSG_QUEST];
        btn_style = &g_style_list[STYLE_MSG_QUEST_BTN];
        msg_type = FLAG_MSG_QUEST;
    } else if (g_flags.test(FLAG_MSG_WARN)) {
        main_style = &g_style_list[STYLE_MSG_WARN];
        btn_style = &g_style_list[STYLE_MSG_WARN_BTN];
        msg_type = FLAG_MSG_WARN;
    } else return;

    const uint32_t MAX_MSG_WIDTH = 40;
    uint32_t msg_height = 8;
    uint32_t msg_width = 0;
    for (auto& str: g_msg_text_splitted) {
        msg_width = max(msg_width, static_cast<uint32_t>(str.size()));
    }
    msg_width = clamp(msg_width, MAX_MSG_WIDTH, scr_size.width);
    std::string temp_title;
    if (g_msg_title.size() > msg_width) {
        temp_title = g_msg_title.substr(0, msg_width - 3);
        temp_title += "...";
    } else {
        temp_title = g_msg_title;
    }
    uint32_t f_h = g_msg_text_splitted.size() + 4;
    msg_height = clamp(msg_height, f_h, scr_size.height);
    TUI::Size msg_size{msg_width, msg_height};
    if (msg_size.width > scr_size.width || msg_size.height > scr_size.height) {
        renderer.drawString({0, 0}, "Please resize the terminal size!");
        return;
    }
    TUI::Position st_pos{scr_size.height / 2 - msg_size.height / 2, scr_size.width / 2 - msg_size.width / 2};
    TUI::Position ed_pos = st_pos.calcEndPos(msg_size);
    TUI::Position ed_title_pos = {st_pos.row + 1, ed_pos.column};
    renderer.fillRect({st_pos.row + 1, st_pos.column + 1}, {ed_pos.row + 1, ed_pos.column + 1}, ' ', g_style_list[STYLE_MSG_SHADOW]);
    renderer.fillRect(st_pos, ed_pos, ' ', *main_style);
    renderer.fillRect(st_pos, ed_title_pos, ' ', *btn_style);
    renderer.drawString(st_pos, "{:^{}s}", *btn_style, msg_width, g_msg_title);
    st_pos.row += 1;
    size_t st{};
    for (auto& s : g_msg_text_splitted) {
        renderer.drawString(st_pos, "{}", *main_style, s.substr(st, msg_width));
        st_pos.row += 1;
    }
    if (msg_type == FLAG_MSG_ERROR || msg_type == FLAG_MSG_WARN) {
        uint32_t btn_ok_size = g_msg_btn_ok.size() + 2;
        TUI::Position btn_pos{
            ed_pos.row - 2, st_pos.column + msg_width / 2 - btn_ok_size / 2
        };
        renderer.drawString(btn_pos, "[{:^{}s}]", *btn_style,
            clamp(btn_ok_size, 8u, msg_width), g_msg_btn_ok);
    } else if (msg_type == FLAG_MSG_QUEST) {
        TUI::Position btn_pos_yes{ed_pos.row - 2, st_pos.column + 2};
        TUI::Position btn_pos_no{ed_pos.row - 1, st_pos.column + 2};
        renderer.drawString(btn_pos_yes, g_msg_btn_yes, g_msg_opt == 0 ? *btn_style : *main_style);
        renderer.drawString(btn_pos_no, g_msg_btn_no, g_msg_opt == 1 ? *btn_style : *main_style);
    }
}

void drawHistoryRecord(TUI::TermBuffer& renderer) {
    auto scr_size = renderer.screenSize();
    uint32_t st_row{}, st_col{};
    /// Minimsize: 20x4
    /// Display at right
    if (scr_size.width >= 94) {
        st_col = 75;
        TUI::Position st_pos{0, st_col};
        auto width = scr_size.width - st_col + 1;
        renderer.drawString(st_pos, "{:<{}s}", g_style_list[STYLE_SUB_TITLE], width, "History");
        size_t valid_hist = 0;
        for (size_t i = 0; i < scr_size.height - 1; ++i) {
            size_t hist_idx = i + g_hist_st;
            st_pos.row += 1;
            bool has_record = hist_idx < g_edit_history.size();
            if (has_record) valid_hist += 1;
            size_t undo_idx = i - valid_hist;
            bool has_redo_record = undo_idx < g_undo_history.size();
            if (has_redo_record) undo_idx = g_undo_history.size() - undo_idx - 1;
            std::string context;
            auto mem = has_record ? g_edit_history[hist_idx] : (has_redo_record ? g_undo_history[undo_idx] : EditRecord{});
            if (has_record || has_redo_record) {
                if (mem.edit_mode == EditMode::Single) {
                    auto& data = std::get<0>(mem.data);
                    bool is_ch = data.old_data >= 32 && data.old_data <= 127;
                    int style = has_record ? STYLE_DEFAULT : STYLE_HIST_2;
                    context = TUI::Terminal::formatString("0x{:*0#8X}: {:#X}(<{}>{:c}<{}>) -> {:#X}(<{}>{:#c}<{}>)",
                        mem.file_pos, data.old_data, is_ch ? STYLE_HIST_1 : STYLE_HIST_2,
                        is_ch ? static_cast<char>(data.old_data) : '.', style,
                        data.new_data, is_ch ? STYLE_HIST_1 : STYLE_HIST_2,
                        is_ch ? static_cast<char>(data.new_data) : '.', style).substr(0, width);
                } else {
                    auto& data = std::get<1>(mem.data);
                    context = TUI::Terminal::formatString("0x{:*0#8x}: {} data has changed!",
                        mem.file_pos, data.old_data.size()).substr(0, width);
                }
            }
            renderer.drawString(st_pos, "<{}>{:<{}s}",
                g_style_list, has_record ? STYLE_DEFAULT : STYLE_HIST_2, width,
                context);
        }
    } else if (scr_size.height >= 8) {
        st_row = scr_size.height / 2;

    }
}

void init(const Path& path) {
    g_fname = path.path();
    g_sfname = path.shortFileName();
    g_file.reset(new OS::File(path, OS::ReadOnly));
    g_file_size = g_file->fileSize();
    if (g_file_size > READ_FILE_MAX_SIZE) {
        g_flags.set(FLAG_BIG_FILE_SIZE);
    }
    if (g_file->isOpen()) {
        readCurrentFile(0);
        g_file->close();
    }

    g_con_mode.store(CON_VIEW_MODE);
    TUI::TermStyle def, bold, selected, edit, usr1, usr2, usr3, msg1, msg2, msg3, btn1, btn2, btn3, shadow, status,
                   sub, hist1, hist2;
    bold.colors.color.fg = TUI::Color::Green;
    bold.property = 0;
    selected.property |= TUI::TermStyle::Reverse;
    edit.colors.color.fg = TUI::Color::Black;
    edit.colors.color.bg = TUI::Color::Blue;
    edit.intensity = TUI::TermStyle::Back;
    usr1.colors.color.fg = TUI::Color::Default;
    usr1.colors.color.bg = TUI::Color::Default;
    usr2.colors.color.fg = TUI::Color::White;
    usr2.colors.color.bg = TUI::Color::Blue;
    usr3.colors.color.fg = TUI::Color::White;
    usr3.colors.color.bg = TUI::Color::Green;
    msg1.colors.color.fg = TUI::Color::White;
    msg1.colors.color.bg = TUI::Color::Red;
    msg2.colors.color.fg = TUI::Color::White;
    msg2.colors.color.bg = TUI::Color::Blue;
    msg3.colors.color.fg = TUI::Color::Black;
    msg3.colors.color.bg = TUI::Color::Yellow;
    msg3.intensity |= TUI::TermStyle::Back;
    btn1.colors.color.bg = TUI::Color::White;
    btn1.colors.color.fg = TUI::Color::Red;
    btn2.colors.color.bg = TUI::Color::White;
    btn2.colors.color.fg = TUI::Color::Blue;
    btn3.colors.color.bg = TUI::Color::Black;
    btn3.colors.color.fg = TUI::Color::Yellow;
    shadow.intensity |= TUI::TermStyle::Back;
    shadow.property |= TUI::TermStyle::Reverse;
    status.colors.color.bg = TUI::Color::Default;
    status.colors.color.fg = TUI::Color::Blue;
    sub.colors.color.fg = TUI::Color::White;
    sub.colors.color.bg = TUI::Color::Green;
    hist1.colors.color.fg = TUI::Color::Green;
    hist2.property |= TUI::TermStyle::Italic;
    g_style_list.push_back(def);
    g_style_list.push_back(bold);
    g_style_list.push_back(selected);
    g_style_list.push_back(edit);
    g_style_list.push_back(usr1);
    g_style_list.push_back(usr2);
    g_style_list.push_back(usr3);
    g_style_list.push_back(msg1);
    g_style_list.push_back(msg2);
    g_style_list.push_back(msg3);
    g_style_list.push_back(btn1);
    g_style_list.push_back(btn2);
    g_style_list.push_back(btn3);
    g_style_list.push_back(shadow);
    g_style_list.push_back(status);
    g_style_list.push_back(sub);
    g_style_list.push_back(hist1);
    g_style_list.push_back(hist2);
    drawEditor(TUI::TermBuffer::self());
}

std::string calculateTimestamp(DT::Duration duration) {
    using namespace DT;
    if (duration < 1_m) {
        return "less than a minute ago";
    }
    if (duration < 1_h) {
        return TUI::Terminal::formatString("{} minute(s) ago", duration / 1_m);
    }
    if (duration < 24_h) {
        return TUI::Terminal::formatString("{} hour(s) ago", duration / 1_h);
    }
    return TUI::Terminal::formatString("{} day(s) ago", duration / 1_d);
}
//
// void initCache() {
//     auto cache_path = FileSystem::cachePath() / "HexEditor";
//     if (!cache_path.isValid()) {
//         FileSystem::mkDir(cache_path);
//         cache_path.reset();
//     }
//     if (cache_path.isDirectory()) {
//         Path temp_file = cache_path.newPath(g_sfname + ".swap");
//         Path file_name = cache_path.newPath("file_name");
//         std::string last_file_path;
//         if (temp_file.isFile()) {
//             if (file_name.isFile()) {
//                 File file(file_name, ReadOnly);
//                 if (file.isOpen()) {
//                     last_file_path = file.readAllText();
//                     file.close();
//                 }
//             }
//             g_con_mode.store(CON_MSG_BOX);
//             auto last_time = DT::currentTimestamps() - temp_file.lastCreateTime();
//             DataUnit data_unit{};
//             auto context = TUI::Terminal::formatString("Found the file from the last edit! \n"
//                     "- Path: {} \n"
//                     "- File name: {}\n"
//                     "- File size: {}{}\n"
//                     "- Last access: {}\n"
//                     "Do you want to continue editing from where you left off?\n",
//                     last_file_path.empty() ? "<NULL>" : last_file_path.substr(0, 32),
//                     temp_file.shortFileName(), autoConvertDataSize(temp_file.fileSize(), data_unit),
//                     dataUnitName(data_unit), calculateTimestamp(last_time));
//             setMessageBox(FLAG_MSG_QUEST, "Found Last Edit File", context,
//                             [cache_path, temp_file](uint8_t opt) {
//                 if (opt == 0) {
//
//                 } else {
//
//                 }
//             }, "Continue edit.", "Discard, and open file.");
//         } else {
//             FileSystem::cpFile(g_fname, temp_file);
//             FileSystem::mkFile(file_name, g_fname);
//         }
//     }
// }

void checkFile(const std::atomic<bool>& is_run) {
    while (is_run.load()) {
        if (!is_run.load()) break;
        if (g_ignore.load()) continue;
        std::vector<FileSnapShot::CaptureResult> result;
        bool is_ok = g_filesnap.check(1, 1000, &result);
        if (!is_ok) continue;
        auto& path = g_filesnap[0];
        if (!path.isFile()) {
            setMessageBox(FLAG_MSG_QUEST, "File is missing", "The current file has been moved or deleted! \n"
                         "Do you want to save this file to continue? \n"
                         "(If said 'Cancel', The file will be discard!)", [](uint8_t opt) {
                if (opt == 0) {
                    auto ok = writeSomeToFile();
                    if (ok == 1) {
                        g_msg_title = "Save file failed";
                        g_msg_text = "Current file is invalid!\nMaybe it has been moved or deleted!";
                        g_msg_text_splitted = split(g_msg_text, '\n');
                        g_msg_event = {};
                    } else if (ok == 2) {
                        g_msg_title = "Save file failed";
                        g_msg_text = "Failed to create or write file! \n"
                                     "This could be due to the following reasons: \n"
                                     "  1. Not enough disk space.\n"
                                     "  2. Missing read/write permissions in the current directory. \n"
                                     "  3. The data being written is too long.";
                        g_msg_text_splitted = split(g_msg_text, '\n');
                        g_msg_event = {};
                    }
                } else {
                    g_need_quit.store(true);
                }
            }, "Save file", "Cancel, and quit the editor.");
        } else {
            bool is_warn = (g_file_size >= READ_FILE_SIZE_WARN);
            std::string content = "The current file has been modified,\nDo you want to save the file?\n";
            if (is_warn) {
                content += "WARN: Current file size is too big, \n"
                           "      it will takes a long time to save file!\n";
            }
            setMessageBox(FLAG_MSG_QUEST, "File changed on disk", content, [](uint8_t opt) {
                if (opt == 0) {
                    auto& ren = TUI::TermBuffer::self();
                    ren.fillScreen();
                    ren.drawString({1, 1}, "Saving file, please wait...");
                    ren.present();
                    ren.fillScreen();
                    size_t written{};
                    g_ignore.store(true);
                    auto ok = writePagesToFile(true, &written);
                    if (!ok) {
                        setMessageBox(FLAG_MSG_ERROR, "Save file failed", "Failed to create or write file! \n"
                                     "This could be due to the following reasons: \n"
                                     "  1. The file has been moved or deleted!\n"
                                     "  2. The file is being written by an external program.\n"
                                     "  3. Not enough disk space.\n"
                                     "  4. Missing read/write permissions in the current directory. \n"
                                     "  5. The data being written is too long.", {}, "OK");
                    } else {
                        auto& path = g_filesnap[0];
                        path.setPath(g_fname);
                        g_file_size = path.fileSize();
                        g_filesnap.clearSnapshot();
                    }
                    g_ignore.store(false);
                } else {
                    g_file_datas.clear();
                    if (readCurrentFile(0, 1)) {
                        g_cur_pos = 0;
                        g_cur_row = 0;
                        g_file_size = g_filesnap[0].fileSize();
                        g_edit_cur_position = {0, 0};
                        g_fname = g_filesnap[0].path();
                        g_sfname = g_filesnap[0].shortFileName();
                    } else {
                        setMessageBox(FLAG_MSG_ERROR, "Reload file failed", "Failed to reload file! \n"
                                         "This could be due to the following reasons: \n"
                                         "  1. The file is being written by an external program.\n"
                                         "  2. Not enough disk space.\n"
                                         "  3. Missing read/write permissions in the current directory. \n"
                                         "", {}, "OK");
                    }
                }
            }, "Save file", "No, reload the file on disk");
        }
        g_need_update.store(true);
    }
}

size_t mapFilePosition(size_t current_row, TUI::Position text_cursor) {
    return current_row * 16 + (text_cursor.row * 16 + text_cursor.column);
}

void fillOne(size_t f_pos, uint8_t key, bool saved_record = true, size_t start_rows = 0) {
    auto page = f_pos / READ_FILE_MAX_SIZE;
    auto index = f_pos % READ_FILE_MAX_SIZE;
    if (g_file_datas.find(page) == g_file_datas.end() || index >= g_file_datas[page].size()) return;
    bool is_pass = !g_edit_history.empty() && (f_pos == g_edit_history.back().file_pos);
    if (saved_record) {
        EditRecord edit_record;
        edit_record.file_pos = f_pos;
        edit_record.start_rows = start_rows;
        edit_record.page = page;
        edit_record.index = index;
        std::get<0>(edit_record.data).new_data = key;
        if (!is_pass) {
            std::get<0>(edit_record.data).old_data = g_file_datas[page][index];
            g_edit_history.push_back(edit_record);
        }
    }
    g_file_datas[page][index] = key;
}

bool redoRecord() {
    if (g_undo_history.empty()) return false;
    auto latest_record = g_undo_history.back();
    g_edit_history.push_back(latest_record);
    if (latest_record.edit_mode == EditMode::Single) {
        fillOne(latest_record.file_pos, std::get<0>(latest_record.data).new_data, true, latest_record.start_rows);
        movePosition(Where::FileCursor, latest_record.file_pos);
        g_edit_cur_position.row = latest_record.index / 16;
        g_edit_cur_position.column = latest_record.index % 16;
    } else {

    }
    g_undo_history.pop_back();
    return true;
}

bool undoRecord() {
    if (g_edit_history.empty()) return false;
    auto latest_history = g_edit_history.back();
    g_undo_history.push_back(std::move(latest_history));
    if (latest_history.edit_mode == EditMode::Single) {
        fillOne(latest_history.file_pos, std::get<0>(latest_history.data).old_data, false, latest_history.start_rows);
        movePosition(Where::FileCursor, latest_history.file_pos);
        g_edit_cur_position.row = latest_history.index / 16;
        g_edit_cur_position.column = latest_history.index % 16;
    } else {

    }
    g_edit_history.pop_back();
    return true;
}

void moveTextCursorTo(TUI::Position& pos, int32_t distance) {
    auto scr_size = TUI::TermBuffer::self().screenSize();
    auto index = static_cast<int>(pos.row * 16 + pos.column) + distance;
    if (index < 0) {
        pos.column = index % -16 + 16;
        pos.row = 0;
    } else if (index >= scr_size.height * 16 - 16) {
        pos.row = scr_size.height - 1;
        pos.column = index % 16;
    } else {
        pos.row = index / 16;
        pos.column = index % 16;
    }
}

void user_input(uint8_t key) {
    auto f_pos = g_cur_row * 16 + (g_edit_cur_position.row * 16 + g_edit_cur_position.column);
    auto page = f_pos / READ_FILE_MAX_SIZE;
    auto index = f_pos % READ_FILE_MAX_SIZE;
    bool ins_mode = g_edit_flag & EDIT_INS_MODE;
    bool is_first_edit{};
    uint16_t data{ static_cast<uint16_t>(ins_mode ? 0 : g_file_datas[page][index]) };
    if (ins_mode) {
        is_first_edit = !g_is_editing.load();
        if (is_first_edit) {
            g_is_editing.store(true);
            if (g_edit_flag.load() & EDIT_IS_USER_TYPED) {
                moveTextCursorTo(g_edit_cur_position, 1);
                index += 1;
            }
            g_editing_cursor = g_edit_cur_position;
            g_file_datas[page].insert(g_file_datas[page].begin() + index, 0);
            g_file_size += 1;
            g_user_input = 0;
        } else {
            data = g_user_input;
        }
    }
    if (TUI::KEY_BACKSPACE(key)) {
        data = data >> 4;
        g_user_input = data;
        return;
    }
    uint8_t new_digit{};
    if (isdigit(key)) new_digit = key - '0';
    else if (tolower(key) >= 'a' && tolower(key) <= 'f') new_digit = key - 'a' + 10;
    data = data << 4 | new_digit;
    data &= 0xff;
    g_user_input = data;
    if (ins_mode && !is_first_edit) {
        g_is_editing.store(false);
        g_file_datas[page][index] = g_user_input;
        moveTextCursorTo(g_editing_cursor, 1);
    }
}

bool isTextPositionValid(TUI::Position* new_pos) {
    size_t f_st = g_cur_row * 16;
    size_t f_pos = f_st + (g_edit_cur_position.row * 16 + g_edit_cur_position.column);
    if (f_pos >= g_file_size) {
        if (new_pos) {
            auto f_new_pos = f_st ? (g_file_size + 1) % f_st : 0;
            new_pos->row = f_new_pos / 16;
            new_pos->column = f_new_pos % 16;
        }
        return false;
    }
    return true;
}

int main(int argc, char *argv[]) {
    CommandParser command_parser(argc, argv);
    command_parser.addCommand("file", "Ff", "Specified the file path to open.", true, {}, true, true, "PATH");
    command_parser.addLastCommand("help", "h?","Display the help information.");
    command_parser.addLastCommand("version", "v", "Display the version information.");
    int n{};
    auto err = command_parser.exec(nullptr, &n);
    if (err != CommandParser::ParseError::NoError) {
        if (err == CommandParser::ParseError::MissingArgument) {
            TUI::Terminal::perror() << "HexEditor: Missing file path! Type '-h' or '--help' for help!\n";
            return 1;
        }
        TUI::Terminal::printError("HexEditor: {}: \"{}\"\n", CommandParser::getParseErrorName(err), argv[n]);
        return 2;
    }
    auto exec = command_parser.execCommandList();
    Path path(".");
    auto cur_path = path.path();
    for (auto& cmd: exec) {
        if (cmd.option_name == "help") {
            TUI::Terminal::printLine(command_parser.generateHelpInfo(TUI::Terminal::screenSize().width));
            return 0;
        }
        if (cmd.option_name == "version") {
            TUI::Terminal::printLine("HexEditor version 1.0");
            return 0;
        }
        if (cmd.option_name == "file") {
            path.setPath(cmd.value);
            if (!path.isValid()) {
                if (!FileSystem::mkFile(path)) {
                    std::string error_text;
                    lastSystemError(&error_text);
                    TUI::Terminal::perror() << "HexEditor: Could not create file \""
                        << cmd.value << "\"! Exception: " << error_text << "\n";
                    return 4;
                }
                path.reset();
            } else if (!path.isFile()) {
                TUI::Terminal::perror() << "HexEditor: File \"" << path.path() << "\" is a directory!\n";
                return 4;
            }
        }
    }
    init(path);
    g_filesnap.addPath(path);
    EV::SubEvent event(1, "file watcher");
    event.setDelayMS(1);
    event.setCondition([] { return true; });
    event.setEvent(&checkFile);
    event.run();
    g_need_update.store(true);
    TUI::TermBuffer::self().setResizeEvent([](TUI::TermBuffer& self) {
        if (g_con_mode.load() & CON_MSG_BOX) {
            self.fillScreen();
            drawMessageBox(self);
        } else {
            if (g_con_mode.load() & CON_EDIT_MODE) {
                auto h = static_cast<int>(self.screenSize().height) - 2;
                if (static_cast<int>(g_edit_cur_position.row) >= h && h > 0) {
                    g_edit_cur_position.row = h;
                }
            }
            drawEditor(self);
        }
        g_need_update.store(true);
    });
    FileSnapShot file_snapshot;
    file_snapshot.setTrigger(FileSnapShot::Metadata);
    file_snapshot.addPath(path);
    bool is_running = true;
    auto st1 = DT::currentTimestamps();
    while (is_running) {
        /// Update UI
        auto ed1 = DT::currentTimestamps();
        if (ed1 - st1 > 100) {
            st1 = ed1;
            if (g_need_update.load()) {
                g_need_update.store(false);
                if (g_flags.test(FLAG_MSG_ERROR) || g_flags.test(FLAG_MSG_WARN) ||
                        g_flags.test(FLAG_MSG_QUEST) || g_flags.test(FLAG_MSG_INFO)) {
                    if (event.isRunning()) event.stop();
                    drawMessageBox(TUI::TermBuffer::self());
                    g_con_mode.store(g_con_mode & ~(CON_EDIT_MODE | CON_VISUAL_MODE));
                    if (!(g_con_mode.load() & CON_MSG_BOX)) {
                        TUI::Terminal::ringBell();
                    }
                    g_con_mode.store(g_con_mode | CON_MSG_BOX);
                } else {
                    if (!event.isRunning()) event.run();
                    drawEditor(TUI::TermBuffer::self());
                    if (g_con_mode.load() & CON_MSG_BOX) {
                        g_con_mode.store(g_con_mode & ~CON_MSG_BOX);
                    }
                    if (g_con_mode.load() & CON_HISTORY_SUB) {
                        drawHistoryRecord(TUI::TermBuffer::self());
                    }
                }
                TUI::TermBuffer::self().present();
            }
            if (g_need_quit.load()) {
                is_running = false;
                continue;
            }
        }
        auto input = TUI::Terminal::getInput();
        /// Message box
        if (g_con_mode.load() & CON_MSG_BOX) {
            if (input.hasKeyDown()) {
                if (TUI::KEY_ENTER(input.keyboard().key)) {
                    for (size_t i = FLAG_MSG_ERROR; i <= FLAG_MSG_WARN; i++) {
                        g_flags.reset(i);
                    }
                    if (g_msg_event) g_msg_event(g_msg_opt);
                    g_msg_opt = 0;
                    g_con_mode.store(g_con_mode & ~CON_MSG_BOX);
                    g_con_mode.store(g_con_mode | CON_VIEW_MODE);
                } else if (input.keyboard().key == TUI::KEY_SPECIAL) {
                    if (g_flags.test(FLAG_MSG_QUEST)) {
                        if (input.keyboard().sp_key == TUI::SP_KEY_UP || input.keyboard().sp_key == TUI::SP_KEY_DOWN) {
                            g_msg_opt = g_msg_opt == 1 ? 0 : 1;
                        }
                    }
                } else {
                    TUI::TermBuffer::self().set(0, 0, TUI::KEY_BELL);
                    TUI::Terminal::ringBell();
                }
                g_need_update.store(true);
            }
            continue;
        }
        /// Global bindings
        if (input.hasKeyDown()) {
            switch (input.keyboard().key) {
            case TUI::KEY_CTRL_Q:
                is_running = false;
                continue;
            case TUI::KEY_CTRL_M:
                g_con_mode.store(g_con_mode ^ CON_HISTORY_SUB);
                break;
            default:
                break;
            }
        }
        /// View mode: Only view the binary file.
        if (g_con_mode.load() & CON_VIEW_MODE) {
            if (input.hasKeyDown()) {
                switch (input.keyboard().key) {
                    case TUI::KEY_ESC:
                    case TUI::KEY_CTRL_C:
                        is_running = false;
                        break;
                    case 'I':
                    case 'i':
                    case 'E':
                    case 'e':
                        if (path.userPermission() & OS::P_ReadWrite) {
                            g_con_mode.store(g_con_mode & ~CON_UNSET_MODE | CON_EDIT_MODE);
                            if (input.keyboard().key == 'i' || input.keyboard().key == 'I') {
                                g_edit_flag.store(g_edit_flag | EDIT_INS_MODE);
                            } else {
                                g_edit_flag.store(g_edit_flag & ~EDIT_INS_MODE);
                            }
                            g_edit_flag.store(g_edit_flag & ~EDIT_IS_USER_TYPED);
                        } else {
                            g_con_mode.store(CON_MSG_BOX);
                            setMessageBox(FLAG_MSG_WARN, "Warning", "The current file doesn't have read or write permissions, \n"
                                                                    "so you can't enter edit mode!", {}, "OK");
                        }
                        break;
                    case TUI::KEY_SPECIAL:
                        switch (input.keyboard().sp_key) {
                            case TUI::SP_KEY_UP:
                                movePosition(Where::PrevRow);
                                break;
                            case TUI::SP_KEY_DOWN:
                                movePosition(Where::NextRow);
                                break;
                            case TUI::SP_KEY_PAGE_DOWN:
                                movePosition(Where::NextPage);
                                break;
                            case TUI::SP_KEY_PAGE_UP:
                                movePosition(Where::PrevPage);
                                break;
                            case TUI::SP_KEY_HOME:
                                movePosition(Where::Begin);
                                break;
                            case TUI::SP_KEY_END:
                                movePosition(Where::End);
                                break;
                            default:
                                break;
                        }
                        break;
                    default:
                        break;
                }
                g_need_update.store(true);
            } else if (input.type == TUI::InputEvent::M) {
                bool update{};
                if (!input.mouse().is_pressed) {
                // } else {
                    if (input.mouse().button == TUI::MOUSE_WHEEL_DOWN) {
                        movePosition(Where::NextRow);
                        update = true;
                    } else if (input.mouse().button == TUI::MOUSE_WHEEL_UP) {
                        movePosition(Where::PrevRow);
                        update = true;
                    }
                }
                if (update) g_need_update.store(true);
            }
        }
        /// Edit Mode
        else if (g_con_mode.load() & CON_EDIT_MODE) {
            auto& scr_size = TUI::TermBuffer::self().screenSize();
            bool moved_text_cursor = false;
            bool is_user_edit = false;
            if (input.hasKeyDown()) {
                if ((g_edit_flag & EDIT_CHAR_MODE) && (input.keyboard().key > 31 && input.keyboard().key < 128)) {
                    if (g_edit_flag.load() & EDIT_INS_MODE) {
                        /// TODO:

                    } else {
                        fillOne(mapFilePosition(g_cur_row, g_edit_cur_position),
                                input.keyboard().key, true, g_cur_row);
                    }
                    is_user_edit = true;
                }
                if (!(g_edit_flag.load() & EDIT_CHAR_MODE) &&
                        (isHexDigit(input.keyboard().key) || TUI::KEY_BACKSPACE(input.keyboard().key))) {
                    user_input(input.keyboard().key);
                    if (g_edit_flag & EDIT_INS_MODE) {
                        g_edit_flag.store(g_edit_flag | EDIT_IS_USER_TYPED);
                    } else {
                        fillOne(mapFilePosition(g_cur_row, g_edit_cur_position), g_user_input, true, g_cur_row);
                    }
                    is_user_edit = true;
                }
                if (is_user_edit) {
                    g_need_update.store(true);
                    continue;
                }
                g_is_editing.store(false);
                g_edit_flag.store(g_edit_flag & ~EDIT_IS_USER_TYPED);
                switch (input.keyboard().key) {
                case TUI::KEY_ESC:
                    g_con_mode.store(g_con_mode & ~CON_UNSET_MODE | CON_VIEW_MODE);
                    g_is_editing.store(false);
                    break;
                case TUI::KEY_CTRL_R:
                    redoRecord();
                    break;
                case TUI::KEY_CTRL_Z:
                    undoRecord();
                    break;
                case TUI::KEY_SPECIAL:
                    switch (input.keyboard().sp_key) {
                    case TUI::SP_KEY_DELETE:
                        if (g_edit_flag & EDIT_INS_MODE) {
                            /// TODO:

                        } else {
                            fillOne(mapFilePosition(g_cur_row, g_edit_cur_position), 0, true, g_cur_row);
                        }
                        break;
                    case TUI::SP_KEY_UP:
                        if (g_edit_cur_position.row > 0) {
                            g_edit_cur_position.row--;
                        } else {
                            movePosition(Where::PrevRow);
                        }
                        moved_text_cursor = true;
                        break;
                    case TUI::SP_KEY_DOWN:
                        if (g_edit_cur_position.row + 1 > scr_size.height - 2) {
                            g_edit_cur_position.row = scr_size.height - 2;
                            movePosition(Where::NextRow);
                        } else {
                            g_edit_cur_position.row++;
                        }
                        moved_text_cursor = true;
                        break;
                    case TUI::SP_KEY_LEFT:
                        if (g_edit_cur_position.column > 0) g_edit_cur_position.column--;
                        moved_text_cursor = true;
                        break;
                    case TUI::SP_KEY_RIGHT:
                        g_edit_cur_position.column = min(g_edit_cur_position.column + 1, 15u);
                        moved_text_cursor = true;
                        break;
                    case TUI::SP_KEY_PAGE_DOWN:
                        movePosition(Where::NextPage);
                        moved_text_cursor = true;
                        break;
                    case TUI::SP_KEY_PAGE_UP:
                        movePosition(Where::PrevPage);
                        moved_text_cursor = true;
                        break;
                    case TUI::SP_KEY_HOME:
                        g_edit_cur_position.column = 0;
                        break;
                    case TUI::SP_KEY_END:
                        g_edit_cur_position.column = 15;
                        moved_text_cursor = true;
                        break;
                    case TUI::SP_KEY_INSERT:
                        g_edit_flag ^= EDIT_INS_MODE;
                        break;
                    default:
                        break;
                    }
                    break;
                default:
                    break;
                }
                // Alt + ...
                if (input.keyboard().sp_key == 'h') {
                    movePosition(Where::Begin);
                } else if (input.keyboard().sp_key == 'e') {
                    movePosition(Where::End);
                } else if (input.keyboard().sp_key == static_cast<TUI::SP_Keys>(TUI::KEY_TAB)) {
                    g_edit_flag ^= EDIT_CHAR_MODE;
                }

                if (moved_text_cursor) {
                    TUI::Position new_text_pos;
                    if (!isTextPositionValid(&new_text_pos)) {
                        g_edit_cur_position = new_text_pos;
                    }
                }
                g_need_update.store(true);
            } else if (input.type == TUI::InputEvent::M) {
                // if (input.mouse().button == TUI::MOUSE_WHEEL_DOWN) {
                //     movePosition(Where::NextRow);
                // } else if (input.mouse().button == TUI::MOUSE_WHEEL_UP) {
                //     movePosition(Where::PrevRow);
                // }
            }
        }
        /// TODO: Visual Mode


        /// History
        if (g_con_mode.load() & CON_HISTORY_SUB) {
            if (input.hasKeyDown()) {
                if (input.keyboard().sp_key == 'W' || input.keyboard().sp_key == 'w') {
                    if (g_hist_st > 0) g_hist_st--;
                } else if (input.keyboard().sp_key == 'S' || input.keyboard().sp_key == 's') {
                    /// TODO:
                    g_hist_st += 1;
                }
            }
        }
    }
    TUI::Terminal::clearScreen();
    TUI::Terminal::setCursorVisible(true);
    TUI::Terminal::moveCursor(0, 0);
    return 0;
}
