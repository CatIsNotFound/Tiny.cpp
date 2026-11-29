
#include "../src/Tiny.hpp"
#include <bitset>
#include <map>
using namespace Tiny;

#ifdef TINY_CPP_MY_OS_WINDOWS
#define SPLASH '\\'
#else
#define SPLASH '/'
#endif

#define READ_FILE_MAX_SIZE 10240
#define FLAG_MSG_ERROR     1
#define FLAG_MSG_QUEST     2
#define FLAG_MSG_INFO      3
#define FLAG_MSG_WARN      4
#define FLAG_BIG_FILE_SIZE 8

#define STYLE_DEFAULT                0
#define STYLE_BOLD_TEXT              1
#define STYLE_NORMAL_STATUS          2
#define STYLE_MSG_ERROR              3
#define STYLE_MSG_QUEST              4
#define STYLE_MSG_WARN               5
#define STYLE_MSG_ERROR_BTN          6
#define STYLE_MSG_QUEST_BTN          7
#define STYLE_MSG_WARN_BTN           8
#define STYLE_MSG_SHADOW             9

std::string               g_msg_title{};
std::string               g_msg_text{};
std::vector<std::string>  g_msg_text_splitted{};
std::string               g_msg_btn_yes{};
std::string               g_msg_btn_no{};
std::string               g_msg_btn_ok{"OK"};
std::function<void(uint8_t)> g_msg_event{};
uint8_t                   g_msg_opt{};
uint8_t                   g_con_mode{};
std::vector<std::string>  g_utf8_text;
TUI::TermStyleList        g_style_list;
OS::FileSnapShot          g_filesnap{OS::FileSnapShot::Metadata};
std::shared_ptr<OS::File> g_file{};
std::map<size_t, OS::FileData> g_file_datas{};
OS::FileData              g_datas{};
std::string               g_fname{};
std::string               g_sfname{};
std::bitset<32>           g_flags{};
uint64_t                  g_cur_row{};
size_t                    g_cur_pos{};
size_t                    g_cur_page{};
size_t                    g_file_size{};
std::atomic<bool>         g_need_update{}, g_files_changed{}, g_need_quit{}, g_need_update_file_path{};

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

bool readCurrentFile(size_t grp, int count = 1) {
    if (!g_file->isOpen()) {
        if (!g_file->open(OS::ReadOnly)) return false;
    }
    count = max(count, 4);
    while (count != 0) {
        int64_t distance = READ_FILE_MAX_SIZE * grp;
        if (distance > g_file->fileSize()) return false;
        g_file->moveTo(distance);
        g_file_datas[grp++] = g_file->read(READ_FILE_MAX_SIZE);
        if (count > 0) count -= 1;
    }
    g_file->close();
    return true;
}

uint8_t saveCurrentFile(bool update_info = false) {
    OS::File file(g_fname, OS::OpenMode::WriteOnly);
    if (!g_filesnap[0].isFile()) return false;
    size_t page = 0;
    bool is_done = false;
    while (!is_done) {
        if (g_file_datas.find(page) == g_file_datas.end()) {
            is_done = readCurrentFile(page++);
        }
    }
    if (!file.isOpen()) return 2;
    bool is_ok{true};
    for (auto& pair: g_file_datas) {
        if (!file.write(pair.second)) {
            is_ok = false;
            break;
        }
    }
    file.close();
    if (update_info) {
        g_need_update_file_path.store(true);
    }
    return is_ok ? 0 : 2;
}

bool checkAndGoto() {
    auto st = g_cur_row * 16;
    auto page = st / READ_FILE_MAX_SIZE;
    if (g_file_datas.find(page) == g_file_datas.end()) {
        return readCurrentFile(page);
    }
    return true;
}

void drawEditor(TUI::TermBuffer& renderer) {
    auto scr_size = renderer.screenSize();
    static const TUI::Size SIZE(74, 3);
    renderer.fillScreen();
    if (scr_size.width < SIZE.width || scr_size.height < SIZE.height) {
        renderer.drawString({0, 0}, "Please resize the terminal window!");
        return;
    }
    size_t i = 0;
    TUI::Position temp_pos, text_pos{0, 57};
    size_t cur_no = g_cur_row * 16;
    renderer.drawString(temp_pos, "{:*0#8X}", g_style_list[STYLE_BOLD_TEXT], cur_no);
    temp_pos.column += 9;
    bool is_done{};
    size_t cur_text_pos = cur_no % READ_FILE_MAX_SIZE;
    size_t cur_page = cur_no / READ_FILE_MAX_SIZE;
    size_t idx = cur_text_pos;
    for (size_t r = 0; r < scr_size.height - 1; ++r) {
        for (size_t c = 0; c < 16; ++c) {
            if (g_file_datas.find(cur_page) == g_file_datas.end()) {
                readCurrentFile(cur_page);
            }
            if (idx >= g_file_datas[cur_page].size()) {
                if (cur_page * READ_FILE_MAX_SIZE >= g_file_size) {
                    is_done = true;
                    break;
                }
                cur_page += 1;
                idx = 0;
            }
            if (cur_no + (idx % 16) >= g_file_size) {
                is_done = true;
                break;
            }
            auto data = g_file_datas[cur_page][idx++];
            renderer.drawString(temp_pos, "{:*0#2X}", g_style_list[STYLE_DEFAULT], data);
            bool is_char = data >= ' ' && data <= '~';
            renderer.set(text_pos, is_char ? data : '.', g_style_list[is_char ? STYLE_DEFAULT : STYLE_BOLD_TEXT]);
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
    renderer.fillRows(scr_size.height - 1, scr_size.height, ' ', g_style_list[STYLE_NORMAL_STATUS]);

    auto temp = g_sfname.size() > 16 ? g_sfname.substr(0, 13) : g_sfname;
    if (g_sfname.size() > 16) temp += "...";
    renderer.drawString({scr_size.height - 1, 0},
        "{:<16s} {:>10}(0x{:*0#8X}) / {:>10}(0x{:*0#8X})",
        g_style_list[STYLE_NORMAL_STATUS], temp, g_cur_pos, g_cur_pos, g_file_size, g_file_size);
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

    const size_t MAX_MSG_WIDTH = 40;
    uint32_t msg_height = 8;
    std::string temp_title;
    if (g_msg_title.size() > MAX_MSG_WIDTH) {
        temp_title = g_msg_title.substr(0, MAX_MSG_WIDTH - 3);
        temp_title += "...";
    } else {
        temp_title = g_msg_title;
    }
    uint32_t f_h = g_msg_text_splitted.size() + 4;
    msg_height = clamp(msg_height, f_h, scr_size.height);
    TUI::Size msg_size{MAX_MSG_WIDTH, msg_height};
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
    renderer.drawString(st_pos, "{:^{}s}", *btn_style, MAX_MSG_WIDTH, g_msg_title);
    st_pos.row += 1;
    size_t st{};
    for (auto& s : g_msg_text_splitted) {
        renderer.drawString(st_pos, "{}", *main_style, s.substr(st, MAX_MSG_WIDTH));
        st_pos.row += 1;
    }
    if (msg_type == FLAG_MSG_ERROR) {
        TUI::Position btn_pos{ed_pos.row - 2, st_pos.column + 2};
        renderer.drawString(btn_pos, g_msg_btn_yes, *btn_style);
    } else if (msg_type == FLAG_MSG_QUEST) {
        TUI::Position btn_pos_yes{ed_pos.row - 2, st_pos.column + 2};
        TUI::Position btn_pos_no{ed_pos.row - 1, st_pos.column + 2};
        renderer.drawString(btn_pos_yes, g_msg_btn_yes, g_msg_opt == 0 ? *btn_style : *main_style);
        renderer.drawString(btn_pos_no, g_msg_btn_no, g_msg_opt == 1 ? *btn_style : *main_style);
    }
}

void init(const OS::Path& path) {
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
    TUI::TermStyle def, st1, st2, msg1, msg2, msg3, btn1, btn2, btn3, shadow;
    st1.colors.color.fg = TUI::Color::Cyan;
    // st1.intensity = 2;
    st2.colors.color.fg = TUI::Color::White;
    st2.colors.color.bg = TUI::Color::Blue;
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
    g_style_list.push_back(def);
    g_style_list.push_back(st1);
    g_style_list.push_back(st2);
    g_style_list.push_back(msg1);
    g_style_list.push_back(msg2);
    g_style_list.push_back(msg3);
    g_style_list.push_back(btn1);
    g_style_list.push_back(btn2);
    g_style_list.push_back(btn3);
    g_style_list.push_back(shadow);
    drawEditor(TUI::TermBuffer::self());
}

void checkFile(const std::atomic<bool>& is_run) {
    while (is_run.load()) {
        if (!is_run.load()) break;
        std::vector<OS::FileSnapShot::CaptureResult> result;
        bool is_ok = g_filesnap.check(1, 1000, &result);
        if (!is_ok) continue;
        auto& path = g_filesnap[0];
        if (!path.isFile()) {
            g_msg_title = "File is missing";
            g_msg_text = "The current file has been moved or deleted! \n"
                         "Do you want to save this file to continue? \n"
                         "(If said 'Cancel', The file will be discard!)";
            g_msg_text_splitted = split(g_msg_text, '\n');
            g_msg_btn_yes = "Save file";
            g_msg_btn_no  = "Cancel, and quit the editor.";
            g_msg_event = [](uint8_t opt) {
                if (opt > 0) {
                    auto ok = saveCurrentFile();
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
            };
            g_utf8_text = U8Code::splitUTF8(g_msg_text.data());
            g_flags.set(FLAG_MSG_QUEST);
            g_flags.reset(FLAG_MSG_ERROR);
            g_flags.reset(FLAG_MSG_WARN);
            g_flags.reset(FLAG_MSG_INFO);
        } else {
            g_msg_title = "File changed on disk";
            g_msg_text = "The current file has been modified,\nDo you want to save the file?\n";
            g_msg_text_splitted = split(g_msg_text, '\n');
            g_msg_btn_yes = "Save file";
            g_msg_btn_no  = "No, reload the file on disk";
            g_utf8_text = U8Code::splitUTF8(g_msg_text.data());
            g_flags.set(FLAG_MSG_QUEST);
            g_flags.reset(FLAG_MSG_ERROR);
            g_flags.reset(FLAG_MSG_WARN);
            g_flags.reset(FLAG_MSG_INFO);
            g_msg_event = [](uint8_t opt) {
                if (opt == 0) {
                    auto ok = saveCurrentFile();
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
                    readCurrentFile(0, -1);
                }
            };
        }
        g_files_changed.store(true);
    }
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
    OS::Path path(".");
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
                TUI::Terminal::perror() << "HexEditor: File \"" << cur_path << SPLASH << cmd.value << "\" is not found or can not opened!\n";
                return 4;
            }
            if (!path.isFile()) {
                TUI::Terminal::perror() << "HexEditor: File \"" << path.path() << "\" is a directory!\n";
                return 4;
            }
        }
    }
    init(path);
    g_filesnap.addPath(path);
    EV::SubEvent event(1, "file watcher");
    event.setDelayMS(3000);
    event.setCondition([] { return true; });
    event.setEvent(&checkFile);
    event.run();
    g_need_update.store(true);
    TUI::TermBuffer::self().setResizeEvent([](TUI::TermBuffer& self) {
        if (g_flags.test(FLAG_MSG_ERROR) || g_flags.test(FLAG_MSG_WARN) ||
                    g_flags.test(FLAG_MSG_QUEST) || g_flags.test(FLAG_MSG_INFO)) {
            self.fillScreen();
            drawMessageBox(self);
        } else {
            drawEditor(self);
        }
        g_need_update.store(true);
    });
    OS::FileSnapShot file_snapshot;
    file_snapshot.setTrigger(OS::FileSnapShot::Metadata);
    file_snapshot.addPath(path);
    bool is_running = true;
    auto st1 = DT::currentTimestamps();
    while (is_running) {
        auto ed1 = DT::currentTimestamps();
        // std::this_thread::sleep_for(std::chrono::milliseconds(100));
        if (ed1 - st1 > 100) {
            st1 = ed1;
            // std::this_thread::sleep_for(std::chrono::milliseconds(100));
            if (g_need_update.load() || g_files_changed.load()) {
                g_need_update.store(false);
                if (g_files_changed.load()) {
                    g_files_changed.store(false);
                }
                if (g_flags.test(FLAG_MSG_ERROR) || g_flags.test(FLAG_MSG_WARN) ||
                        g_flags.test(FLAG_MSG_QUEST) || g_flags.test(FLAG_MSG_INFO)) {
                    if (event.isRunning()) event.stop();
                    drawMessageBox(TUI::TermBuffer::self());
                    g_con_mode = 1;
                } else {
                    if (!event.isRunning()) event.run();
                    drawEditor(TUI::TermBuffer::self());
                    g_con_mode = 0;
                }
                TUI::TermBuffer::self().present();
            }
        }
        auto input = TUI::Terminal::getInput();
        if (g_con_mode == 1) {
            if (input.type == TUI::InputEvent::K && input.input.keyboard.is_pressed) {
                if (TUI::KEY_ENTER(input.input.keyboard.key)) {
                    for (size_t i = FLAG_MSG_ERROR; i <= FLAG_MSG_INFO; i++) {
                        g_flags.reset(i);
                    }
                    if (g_msg_event) g_msg_event(g_msg_opt);
                    g_msg_opt = 0;
                } else if (input.input.keyboard.key == TUI::KEY_SPECIAL) {
                    if (g_flags.test(FLAG_MSG_QUEST)) {
                        if (input.input.keyboard.sp_key == TUI::SP_KEY_UP || input.input.keyboard.sp_key == TUI::SP_KEY_DOWN) {
                            g_msg_opt = g_msg_opt == 1 ? 0 : 1;
                        }
                    }
                }
                g_need_update.store(true);
            }
            continue;
        }
        if (input.type == TUI::InputEvent::K && input.input.keyboard.is_pressed) {
            switch (input.input.keyboard.key) {
                case TUI::KEY_ESC:
                case TUI::KEY_CTRL_C:
                    is_running = false;
                    break;
                case TUI::KEY_SPECIAL:
                    switch (input.input.keyboard.sp_key) {
                        case TUI::SP_KEY_UP:
                            if (g_cur_row > 0) g_cur_row -= 1;
                            break;
                        case TUI::SP_KEY_DOWN:
                            g_cur_row = std::min(g_file_size / 16, g_cur_row + 1);
                            break;
                        case TUI::SP_KEY_HOME:
                            g_cur_row = 0;
                            break;
                        case TUI::SP_KEY_END:
                            g_cur_row = g_file_size / 16;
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

        }
    }
    return 0;
}
