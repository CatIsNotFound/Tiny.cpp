#include "../src/Tiny.hpp"
#include <csignal>
using namespace Tiny;

static Net::Socket socket;

void cancel(int) {
    if (socket.state() != Net::SocketState::Closed || socket.state() != Net::SocketState::Unused) {
        socket.shutdown();
        socket.close();
        TUI::Terminal::printError("Canceled!\r\n");
    }
}

static std::string getHostName(const std::string& url, std::string& proto, std::string& page, uint16_t& port, bool& ok) {
    size_t st = url.find("://");
    if (st == std::string::npos) {
        proto = "http";
        page = "/";
        ok = true;
        return url;
    }
    if (st == 0) {
        ok = false;
        return {};
    }
    proto = url.substr(0, st);
    size_t port_pos = url.find(':', st + 3);
    size_t pos = url.find('/', st + 3);
    ok = true;
    // http://www.xxx.com:1234
    if (pos == std::string::npos) {
        page = "/";
        if (port_pos == std::string::npos) {
            port = 0;
            return url.substr(st + 3);
        }
        port = std::stoul(url.substr(port_pos + 1));
        return url.substr(st + 3, port_pos - st - 3);
    }
    page = url.substr(pos);
    if (port_pos == std::string::npos) {
        port = 0;
        return url.substr(st + 3, pos - st - 3);
    }
    port = std::stoul(url.substr(port_pos + 1));
    return url.substr(st + 3, port_pos - st - 3);
}

static Net::PortProtocol str2Protocol(std::string& protocol) {
    for (char & i : protocol) {
        if (isupper(i)) i = static_cast<char>(tolower(i));
    }
    if (protocol == "http") {
        return Net::PortProtocol::HTTP;
    }
    if (protocol == "https") {
        return Net::PortProtocol::HTTPS;
    }
    return Net::PortProtocol::ANY;
}

int main(int argc, char *argv[]) {
    signal(SIGINT, cancel);
    CommandParser parser(argc, argv);
    parser.addCommand("url", "u", "URL string", true, {}, true, true, "URL");
    parser.addLastCommand("help", "h", "Print this help");
    parser.addLastCommand("version", "v", "Print version number");
    int n{-1};
    std::vector<std::string> m;
    auto err = parser.exec(nullptr, &n, &m);
    switch (err) {
        case CommandParser::ParseError::NoError:
            break;
        case CommandParser::ParseError::UnknownOption:
        case CommandParser::ParseError::FullOptionOnly:
        case CommandParser::ParseError::InvalidValue:
        case CommandParser::ParseError::MissingArgument:
        case CommandParser::ParseError::FormatError:
            TUI::Terminal::printError("curl: {}: `{}`\n", CommandParser::getParseErrorName(err), argv[n]);
            return 1;
        case CommandParser::ParseError::MissingDefaultCommand:
            TUI::Terminal::printError("curl: Missing option: 'url'\n");
            return 1;
    }
    std::vector<Net::Address> address_list;
    auto exec_list = parser.execCommandList();
    std::string host_name, proto, page;
    uint16_t my_port{};
    for (auto& i : exec_list) {
        if (i.option_name == "url") {
            bool ok{};
            host_name = getHostName(i.value, proto, page, my_port, ok);
            address_list = std::move(Net::Address::parseFromHostname(host_name.data(), &ok));
            if (!ok) {
                TUI::Terminal::printError("curl: Invalid address: {}\n", i.value);
                return 4;
            }
        }
        if (i.option_name == "help") {
            TUI::Terminal::printLine(parser.generateHelpInfo(TUI::Terminal::screenSize().width));
            return 0;
        }
        if (i.option_name == "version") {
            TUI::Terminal::printLine("curl version 1.0");
            return 0;
        }
    }
    auto proto_num = str2Protocol(proto);
    if (proto_num == Net::PortProtocol::ANY) {
        TUI::Terminal::printError("curl: Invalid protocol: {}! We only support http or https.\n", proto);
        return 8;
    }

    socket.setLocalAddress(std::move(Net::Address::makeAddress()));
    std::string context = TUI::Terminal::formatString(
                                        "GET {} HTTP/1.1\r\n"
                                        "Host: {}\r\n"
                                        "Connection: close\r\n"
                                        "\r\n", page, host_name);
    for (size_t i = 0; i < address_list.size(); ++i) {
        socket.setPeerAddress(std::move(address_list[i]));
        if (my_port != 0) {
            socket.setPeerPort(my_port);
        } else {
            socket.setPeerPort(proto_num);
        }
        TUI::Terminal::printFormat("Connecting: {} / {}...", i + 1, address_list.size());
        if (!socket.connect(5000)) {
            TUI::Terminal::printLine("Timeout!");
            continue;
        }
        socket.send(context);
        std::string response;
        size_t success_cnt{};
        while (socket.recv(response, 4095)) {
            if (!success_cnt) {
                TUI::Terminal::printLine("OK\n");
            }
            TUI::Terminal::print(response);
            success_cnt += 1;
        }
        if (!success_cnt) {
            TUI::Terminal::printLine("Failed");
            continue;
        }
        TUI::Terminal::printLine();
        socket.close();
        return 0;
    }
    TUI::Terminal::printError("curl: All connections failed!\n");
    return 16;
}
