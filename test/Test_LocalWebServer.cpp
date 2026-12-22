
#include "../src/Tiny.hpp"
#include <csignal>
using namespace Tiny;
using namespace Net;

class Server {
    enum class Method : uint8_t {
        None, Get, Post, Put, Delete, Head
    };

    static std::string mapContentType(const std::string& ext) {
        static const std::unordered_map<std::string, std::string> table = {
            {"001", "application/x-001"},
            {"301", "application/x-301"},
            {"323", "text/h323"},
            {"906", "application/x-906"},
            {"907", "drawing/907"},
            {"a11", "application/x-a11"},
            {"acp", "audio/x-mei-aac"},
            {"ai", "application/postscript"},
            {"aif", "audio/aiff"},
            {"aifc", "audio/aiff"},
            {"aiff", "audio/aiff"},
            {"anv", "application/x-anv"},
            {"asa", "text/asa"},
            {"asf", "video/x-ms-asf"},
            {"asp", "text/asp"},
            {"asx", "video/x-ms-asf"},
            {"au", "audio/basic"},
            {"avi", "video/avi"},
            {"awf", "application/vnd.adobe.workflow"},
            {"biz", "text/xml"},
            {"bmp", "image/bmp"},
            {"bot", "application/x-bot"},
            {"c4t", "application/x-c4t"},
            {"c90", "application/x-c90"},
            {"cal", "application/x-cals"},
            {"cat", "application/vnd.ms-pki.seccat"},
            {"cdf", "application/x-netcdf"},
            {"cdr", "application/x-cdr"},
            {"cel", "application/x-cel"},
            {"cer", "application/pkix-cert"},
            {"cg4", "application/x-g4"},
            {"cgm", "application/x-cgm"},
            {"cit", "application/x-cit"},
            {"class", "application/java-archive"},
            {"cml", "text/xml"},
            {"cmp", "application/x-cmp"},
            {"cmx", "application/x-cmx"},
            {"cot", "application/x-cot"},
            {"crl", "application/pkix-crl"},
            {"crt", "application/x-x509-ca-cert"},
            {"csi", "application/x-csi"},
            {"css", "text/css"},
            {"cut", "application/x-cut"},
            {"dbf", "application/x-dbf"},
            {"dbm", "application/x-dbm"},
            {"dbx", "application/x-dbx"},
            {"dcd", "text/xml"},
            {"dcx", "application/x-dcx"},
            {"der", "application/x-x509-ca-cert"},
            {"dgn", "application/x-dgn"},
            {"dib", "image/bmp"},
            {"dll", "application/x-msdownload"},
            {"doc", "application/msword"},
            {"dot", "application/msword"},
            {"drw", "application/x-drw"},
            {"dtd", "text/xml"},
            {"dwf", "model/vnd.dwf"},
            {"dwg", "application/x-dwg"},
            {"dxb", "application/x-dxb"},
            {"dxf", "application/x-dxf"},
            {"edn", "application/vnd.adobe.edn"},
            {"emf", "application/x-emf"},
            {"eml", "message/rfc822"},
            {"ent", "text/xml"},
            {"epi", "application/x-epi"},
            {"eps", "application/postscript"},
            {"etd", "application/x-ebx"},
            {"exe", "application/x-msdownload"},
            {"fax", "image/fax"},
            {"fdf", "application/vnd.fdf"},
            {"fif", "application/fractals"},
            {"fo", "text/xml"},
            {"frm", "application/x-frm"},
            {"g4", "image/g4"},
            {"gbr", "application/x-gbr"},
            {"gif", "image/gif"},
            {"gl2", "application/x-gl2"},
            {"gp4", "application/x-gp4"},
            {"hgl", "application/x-hgl"},
            {"hmr", "application/x-hmr"},
            {"hpg", "application/x-hpgl"},
            {"hpl", "application/x-hpl"},
            {"hqx", "application/mac-binhex40"},
            {"hrf", "application/x-hrf"},
            {"hta", "application/hta"},
            {"htc", "text/x-component"},
            {"htm", "text/html"},
            {"html", "text/html"},
            {"htt", "text/webviewhtml"},
            {"htx", "text/html"},
            {"icb", "image/x-icb"},
            {"ico", "image/x-icon"},
            {"iff", "application/x-iff"},
            {"ig4", "application/x-g4"},
            {"igs", "application/x-igs"},
            {"iii", "application/x-iphone"},
            {"img", "application/x-img"},
            {"ins", "application/x-internet-signup"},
            {"isp", "application/x-internet-signup"},
            {"ivf", "video/x-ivf"},
            {"java", "application/java-archive"},
            {"jfif", "image/jpeg"},
            {"jpe", "image/jpeg"},
            {"jpeg", "image/jpeg"},
            {"jpg", "image/jpeg"},
            {"js", "application/javascript"},
            {"jsp", "text/html"},
            {"la1", "audio/x-liquid-file"},
            {"lar", "application/x-laplayer-reg"},
            {"latex", "application/x-latex"},
            {"lavs", "audio/x-liquid-secure"},
            {"lbm", "application/x-lbm"},
            {"lmsff", "audio/x-la-lms"},
            {"ls", "application/javascript"},
            {"ltr", "application/x-ltr"},
            {"m1v", "video/mpeg"},
            {"m2v", "video/mpeg"},
            {"m3u", "audio/x-mpegurl"},
            {"m4e", "video/mp4"},
            {"mac", "application/x-mac"},
            {"man", "application/x-troff-man"},
            {"math", "text/xml"},
            {"mdb", "application/msaccess"},
            {"mfp", "application/x-shockwave-flash"},
            {"mht", "message/rfc822"},
            {"mhtml", "message/rfc822"},
            {"mi", "application/x-mi"},
            {"mid", "audio/midi"},
            {"midi", "audio/midi"},
            {"mil", "application/x-mil"},
            {"mml", "text/xml"},
            {"mnd", "audio/x-musicnet-download"},
            {"mns", "audio/x-musicnet-stream"},
            {"mocha", "application/x-javascript"},
            {"movie", "video/x-sgi-movie"},
            {"mp1", "audio/mpeg"},
            {"mp2", "audio/mpeg"},
            {"mp2v", "video/mpeg"},
            {"mp3", "audio/mpeg"},
            {"mp4", "video/mp4"},
            {"mpa", "video/x-mpg"},
            {"mpd", "application/vnd.ms-project"},
            {"mpe", "video/mpeg"},
            {"mpeg", "video/mpeg"},
            {"mpg", "video/mpeg"},
            {"mpga", "audio/mpeg"},
            {"mpp", "application/vnd.ms-project"},
            {"mps", "video/x-mpeg"},
            {"mpt", "application/vnd.ms-project"},
            {"mpv", "video/mpeg"},
            {"mpv2", "video/mpeg"},
            {"mpw", "application/vnd.ms-project"},
            {"mpx", "application/vnd.ms-project"},
            {"mtx", "text/xml"},
            {"mxp", "application/x-mmxp"},
            {"net", "image/pnetvue"},
            {"nrf", "application/x-nrf"},
            {"nws", "message/rfc822"},
            {"odc", "text/x-ms-odc"},
            {"out", "application/x-out"},
            {"p10", "application/pkcs10"},
            {"p12", "application/x-pkcs12"},
            {"p7b", "application/x-pkcs7-certificates"},
            {"p7c", "application/pkcs7-mime"},
            {"p7m", "application/pkcs7-mime"},
            {"p7r", "application/x-pkcs7-certreqresp"},
            {"p7s", "application/pkcs7-signature"},
            {"pc5", "application/x-pc5"},
            {"pci", "application/x-pci"},
            {"pcl", "application/x-pcl"},
            {"pcx", "image/x-pcx"},
            {"pdf", "application/pdf"},
            {"pdx", "application/vnd.adobe.pdx"},
            {"pfx", "application/x-pkcs12"},
            {"pgl", "application/x-pgl"},
            {"pic", "image/x-pic"},
            {"pko", "application/vnd.ms-pki.pko"},
            {"pl", "text/x-perl"},
            {"plg", "text/html"},
            {"pls", "audio/scpls"},
            {"plt", "application/x-plt"},
            {"png", "image/png"},
            {"pot", "application/vnd.ms-powerpoint"},
            {"ppa", "application/vnd.ms-powerpoint"},
            {"ppm", "application/x-ppm"},
            {"pps", "application/vnd.ms-powerpoint"},
            {"ppt", "application/vnd.ms-powerpoint"},
            {"pr", "application/x-pr"},
            {"prf", "application/pics-rules"},
            {"prn", "application/x-prn"},
            {"prt", "application/x-prt"},
            {"ps", "application/postscript"},
            {"ptn", "application/x-ptn"},
            {"pwz", "application/vnd.ms-powerpoint"},
            {"r3t", "text/vnd.rn-realtext3d"},
            {"ra", "audio/vnd.rn-realaudio"},
            {"ram", "audio/x-pn-realaudio"},
            {"ras", "image/x-cmu-raster"},
            {"rat", "application/rat-file"},
            {"rdf", "text/xml"},
            {"rec", "application/vnd.rn-recording"},
            {"red", "application/x-red"},
            {"rgb", "application/x-rgb"},
            {"rjs", "application/vnd.rn-realsystem-rjs"},
            {"rjt", "application/vnd.rn-realsystem-rjt"},
            {"rlc", "application/x-rlc"},
            {"rle", "application/x-rle"},
            {"rm", "application/vnd.rn-realmedia"},
            {"rmf", "application/vnd.adobe.rmf"},
            {"rmi", "audio/mid"},
            {"rmj", "application/vnd.rn-realsystem-rmj"},
            {"rmm", "audio/x-pn-realaudio"},
            {"rmp", "application/vnd.rn-rn_music_package"},
            {"rms", "application/vnd.rn-realmedia-secure"},
            {"rmvb", "application/vnd.rn-realmedia-vbr"},
            {"rmx", "application/vnd.rn-realsystem-rmx"},
            {"rnx", "application/vnd.rn-realplayer"},
            {"rp", "image/vnd.rn-realpix"},
            {"rpm", "audio/x-pn-realaudio-plugin"},
            {"rsml", "application/vnd.rn-rsml"},
            {"rt", "text/vnd.rn-realtext"},
            {"rtf", "application/rtf"},
            {"rv", "video/vnd.rn-realvideo"},
            {"sam", "application/x-sam"},
            {"sat", "application/x-sat"},
            {"sdp", "application/sdp"},
            {"sdw", "application/x-sdw"},
            {"sit", "application/x-stuffit"},
            {"slb", "application/x-slb"},
            {"sld", "application/x-sld"},
            {"slk", "drawing/x-slk"},
            {"smi", "application/smil"},
            {"smil", "application/smil"},
            {"smk", "application/x-smk"},
            {"snd", "audio/basic"},
            {"sol", "text/plain"},
            {"sor", "text/plain"},
            {"spc", "application/x-pkcs7-certificates"},
            {"spl", "application/futuresplash"},
            {"spp", "text/xml"},
            {"ssm", "application/streamingmedia"},
            {"sst", "application/vnd.ms-pki.certstore"},
            {"stl", "application/vnd.ms-pki.stl"},
            {"stm", "text/html"},
            {"sty", "application/x-sty"},
            {"svg", "image/svg+xml"},
            {"swf", "application/x-shockwave-flash"},
            {"tdf", "application/x-tdf"},
            {"tg4", "application/x-tg4"},
            {"tga", "image/x-tga"},
            {"tif", "image/tiff"},
            {"tiff", "image/tiff"},
            {"tld", "text/xml"},
            {"top", "drawing/x-top"},
            {"torrent", "application/x-bittorrent"},
            {"tsd", "text/xml"},
            {"txt", "text/plain"},
            {"uin", "application/x-icq"},
            {"uls", "text/iuls"},
            {"vcf", "text/vcard"},
            {"vda", "application/x-vda"},
            {"vdx", "application/vnd.visio"},
            {"vml", "text/xml"},
            {"vpg", "application/x-vpeg005"},
            {"vsd", "application/vnd.visio"},
            {"vss", "application/vnd.visio"},
            {"vst", "application/vnd.visio"},
            {"vsw", "application/vnd.visio"},
            {"vsx", "application/vnd.visio"},
            {"vtx", "application/vnd.visio"},
            {"vxml", "text/xml"},
            {"wav", "audio/wav"},
            {"wax", "audio/x-ms-wax"},
            {"wb1", "application/x-wb1"},
            {"wb2", "application/x-wb2"},
            {"wb3", "application/x-wb3"},
            {"wbmp", "image/vnd.wap.wbmp"},
            {"wiz", "application/msword"},
            {"wk3", "application/x-wk3"},
            {"wk4", "application/x-wk4"},
            {"wkq", "application/x-wkq"},
            {"wks", "application/x-wks"},
            {"wm", "video/x-ms-wm"},
            {"wma", "audio/x-ms-wma"},
            {"wmd", "application/x-ms-wmd"},
            {"wmf", "application/x-wmf"},
            {"wml", "text/vnd.wap.wml"},
            {"wmv", "video/x-ms-wmv"},
            {"wmx", "video/x-ms-wmx"},
            {"wmz", "application/x-ms-wmz"},
            {"wp6", "application/x-wp6"},
            {"wpd", "application/x-wpd"},
            {"wpg", "application/x-wpg"},
            {"wpl", "application/vnd.ms-wpl"},
            {"wq1", "application/x-wq1"},
            {"wr1", "application/x-wr1"},
            {"wri", "application/x-wri"},
            {"wrk", "application/x-wrk"},
            {"ws", "application/x-ws"},
            {"ws2", "application/x-ws"},
            {"wsc", "text/scriptlet"},
            {"wsdl", "text/xml"},
            {"wvx", "video/x-ms-wvx"},
            {"xdp", "application/vnd.adobe.xdp"},
            {"xdr", "text/xml"},
            {"xfd", "application/vnd.adobe.xfd"},
            {"xfdf", "application/vnd.adobe.xfdf"},
            {"xhtml", "text/html"},
            {"xls", "application/vnd.ms-excel"},
            {"xlw", "application/x-xlw"},
            {"xml", "text/xml"},
            {"xpl", "audio/scpls"},
            {"xq", "text/xml"},
            {"xql", "text/xml"},
            {"xquery", "text/xml"},
            {"xsd", "text/xml"},
            {"xsl", "text/xml"},
            {"xslt", "text/xml"},
            {"xwd", "application/x-xwd"},
            {"x_b", "application/x-x_b"},
            {"sis", "application/vnd.symbian.install"},
            {"sisx", "application/vnd.symbian.install"},
            {"x_t", "application/x-x_t"},
            {"ipa", "application/octet-stream"},
            {"apk", "application/vnd.android.package-archive"},
            {"xap", "application/x-silverlight-app"},
        };

        std::string key = ext;
        std::transform(key.begin(), key.end(), key.begin(),
                       [](unsigned char c) {
                           return static_cast<char>(std::tolower(c));
                       });

        auto it = table.find(key);
        if (it != table.end()) {
            return it->second;
        }

        return "application/octet-stream";
    }

    static bool readFile(std::vector<std::string>& dest, const OS::Path& path) {
        if (!dest.empty()) dest.clear();
        OS::File file(path, OS::ReadOnly);
        if (file.isOpen()) {
            while (!file.isEOF()) {
                dest.push_back(file.readText(8192));
            }
            file.close();
            return true;
        }
        return false;
    }

public:
    Server(uint16_t port, std::unordered_map<std::string, std::string>&& map) : _pages(std::move(map)), _path(".") {
        _svr_socket.setLocalAddress("0.0.0.0", port);
    }

    bool serve() {
        _svr_socket.setSocketType(SocketType::TCP);
        _svr_socket.setOption(SocketOption::KeepAlive, true);
        // svr_socket.setOption(SocketOption::MulticastLoopback, true);
        _svr_socket.setOption(SocketOption::NonBlocking, true);
#ifdef TINY_CPP_MY_OS_UNIX
        timeval ts;
        ts.tv_sec = 15;
        ts.tv_usec = 0;
        _svr_socket.setOption(SocketOption::SendBufTimeout, OptionValue(&ts, sizeof(ts)));
        _svr_socket.setOption(SocketOption::RecvBufTimeout, OptionValue(&ts, sizeof(ts)));
#else
        _svr_socket.setOption(SocketOption::SendBufTimeout, 15000);
        _svr_socket.setOption(SocketOption::RecvBufTimeout, 15000);
#endif
        return _svr_socket.listen(65535);
    }

    void setCurrentDirectory(const std::string& path) {
        _path.setPath(path);
    }

    const std::string& currentDirectory() const {
        return _path.path();
    }

    bool isServing() const {
        return _svr_socket.state() == SocketState::Listening;
    }

    void close() {
        _svr_socket.shutdown();
        _svr_socket.close();
    }

    SocketError getError() const {
        return _svr_socket.lastError();
    }

    uint16_t port() const {
        return _svr_socket.localAddress().port();
    }

    void present() {
        bool ok{};
        Socket new_sock;
        while (_svr_socket.accept(new_sock)) {
            _client_sockets.emplace_back(std::move(new_sock));
            auto& sock = _client_sockets.back();
            setOptions(sock);
            TUI::Terminal::printFormat("[{:#12d}] New connection from {}:{}\n", DT::currentTimestamps(),
                sock.localAddress().toString(), sock.localAddress().port());
        }
        std::deque<size_t> rm_deque;
        size_t idx = 0;
        for (auto & socket: _client_sockets) {
            std::string context;
            bool init{};
            while (socket.recv(context, 8192)) {
                serve(socket, context);
            }
            if (socket.state() != SocketState::Connected) {
                rm_deque.emplace_back(idx);
            }
            idx++;
        }
        if (!rm_deque.empty()) {
            while (!rm_deque.empty()) {
                _client_sockets.erase(_client_sockets.begin() + rm_deque.back());
                rm_deque.pop_back();
            }
        }
    }
private:
    void setOptions(Socket& socket) {
#ifdef TINY_CPP_MY_OS_UNIX
        timeval ts;
        ts.tv_sec = 15;
        socket.setOption(SocketOption::SendBufTimeout, OptionValue(&ts, sizeof(ts)));
        socket.setOption(SocketOption::RecvBufTimeout, OptionValue(&ts, sizeof(ts)));
#else
        socket.setOption(SocketOption::SendBufTimeout, 15000);
        socket.setOption(SocketOption::RecvBufTimeout, 15000);
#endif
    }

    bool serve(Socket& socket, const std::string& context) {
        auto data = context.data();
        std::string temp;
        bool header{true};
        bool ok{};
        Method method{};
        while (header && *data) {
            if (*data == '\n' || *data == '\r') {
                break;
            }
            if (*data == ' ') {
                if (ok) {
                    TUI::Terminal::printFormat("[{:#12d}] Connection {}:{} is trying to access \"{}\"...\n",
                        DT::currentTimestamps(), socket.localAddress().toString(), socket.localAddress().port(), temp);
                    if (response(method, temp, socket)) {
                        TUI::Terminal::printFormat("[{:#12d}] Response \"{}\" to connection {}:{}...\n",
                            DT::currentTimestamps(), temp, socket.localAddress().toString(), socket.localAddress().port());
                    }
                }
                if (temp.find("GET") != std::string::npos) {
                    method = Method::Get;
                } else if (temp.find("POST") != std::string::npos) {
                    method = Method::Post;
                } else if (temp.find("PUT") != std::string::npos) {
                    method = Method::Put;
                } else if (temp.find("DELETE") != std::string::npos) {
                    method = Method::Delete;
                } else if (temp.find("HEAD") != std::string::npos) {
                    method = Method::Head;
                }
                ok = !ok;
                temp.clear();
            } else {
                temp += *data;
            }

            data++;
        }
        return false;
    }

    bool response(Method method, const std::string& key, Socket& socket) {
        std::string header;
        std::vector<std::string> contents;
        constructResponse(method, key, header, contents);
        if (!socket.send(header)) return false;
        for (auto & data: contents) {
            if (!socket.send(data)) return false;
        }
        socket.close();
        return true;
    }

    void constructResponse(Method method, const std::string& key, std::string& header, std::vector<std::string>& contents) {
        static std::string sample = R"(
<!DOCTYPE html>
<html lang="en">
<head>
    <meta charset="UTF-8">
    <title>{}</title>
</head>
<body>
    <h1 align="center">{}</h1>
    <hr />
    <p align="center">Developed by Tiny.cpp.</p>
</body>
</html>
)";
        static size_t sample_length = sample.length();
        std::string temp_content_type = "text/html";
        size_t temp_content_length = 0;
        uint16_t response_code = 404;
        if (!contents.empty()) contents.clear();
        if (_pages.find(key) != _pages.end()) {
            OS::Path path(_pages[key]);
            if (!path.isFile()) {
                temp_content_type = "text/html";
                auto T = TUI::Terminal::formatString(sample.data(), "404 not found",
                    TUI::Terminal::formatString("The Page \"{}\" is not a file!", key));
                contents.push_back(T);
                temp_content_length = T.size();
            } else {
                temp_content_type = mapContentType(path.extensionName());
                temp_content_length = path.fileSize();
                readFile(contents, path);
                response_code = 200;
            }
        } else {
            bool has_404 = false;
            if (_pages.find("/404") != _pages.end()) {
                OS::Path err_path(_pages["/404"]);
                if (err_path.isFile()) {
                    temp_content_type = mapContentType(err_path.extensionName());
                    temp_content_length = err_path.fileSize();
                    readFile(contents, err_path);
                    response_code = 404;
                    has_404 = true;
                }
            }
            if (!has_404) {
                temp_content_type = "text/html";
                auto T = TUI::Terminal::formatString(sample.data(), "404 Not Found", "Page is not found!");
                contents.push_back(T);
                temp_content_length = T.size();
            }
        }
        std::unordered_map<std::string, std::string> headers;
        auto now = DT::DateTime::now(false);
        headers["Server"] = "Tiny-Server";
        headers["Connection"] = "close";
        headers["Content-Length"] = std::to_string(temp_content_length);
        headers["Content-Type"] = temp_content_type;
        headers["Date"] = now.formatString("ccc, dd MMM yyyy HH:mm:ss \\G\\M\\T");
        if (!header.empty()) header.clear();
        header += TUI::Terminal::formatString("HTTP/1.1 {} OK\n", response_code);
        for (auto & head: headers) {
            header += TUI::Terminal::formatString("{}: {}\n", head.first, head.second);
        }
        header += '\n';
    }

    Socket _svr_socket;
    std::vector<Socket> _client_sockets;
    OS::Path _path;
    std::unordered_map<std::string, std::string> _pages;
};

static std::unique_ptr<Server> server;

void exitSig(int) {
    if (!server) {
        exit(255);
        return;
    }
    TUI::Terminal::printFormat("[{:#12d}] Cancelling serving...\n", DT::currentTimestamps());
    server->close();
    TUI::Terminal::printError("[Error] Server is stopped now.\n");
    exit(255);
}


int main(int argc, char *argv[]) {
    // CommandParser parser(argc, argv);
    std::unordered_map<std::string, std::string> map;
    map["/"] = "./assets/web/index.html";
    map["/page1"] = "./assets/web/assets/page1.html";
    map["/page2"] = "./assets/web/assets/page2.html";
    map["/page3"] = "./assets/web/assets/page3.html";
    map["/404"] = "./assets/web/404.html";
    server.reset(new Server(8080, std::move(map)));
    signal(SIGINT, exitSig);
    if (!server->serve()) {
        TUI::Terminal::perror() << "[Error] Server is not started correctly!\n        Exception: ";
        TUI::Terminal::perror() << getSocketErrorName(server->getError()) << "\n";
        return 128;
    }
    TUI::Terminal::printFormat("[{:#12d}] Starting serving in port {}...\n", DT::currentTimestamps(), server->port());
    while (server->isServing()) {
        std::this_thread::sleep_for(std::chrono::milliseconds(500));
        server->present();
    }
    return 0;
}
