快速了解 Tiny.cpp
==================================

恭喜！你已经完成了 :doc:`快速安装 <../../md/quickstart/1_installation>` 与 :doc:`导入模块指南 <../../md/quickstart/2_importGuide>` 所描述的步骤，库已经被正确地安装或导入到你的项目之中。

在这一节中，你将了解 Tiny.cpp 的核心设计约定，并通过 6 个短小的可独立运行的代码示例快速掌握各个模块最常用的 API。



核心设计约定
----------------

在开始阅读示例之前，请先了解 Tiny.cpp 的三条核心设计约定——这将帮助你在浏览各模块头文件时快速建立起整体认知。


命名空间规则
~~~~~~~~~~~~

Tiny.cpp 的所有代码都包裹在 ``Tiny`` 命名空间之下，并按功能划分为 6 个二级命名空间，每个命名空间名都很短：

.. list-table::
   :header-rows: 1
   :widths: 12 12 76

   * - 模块
     - 命名空间
     - 对应的头文件
   * - OS
     - ``Tiny::OS``
     - ``<Tiny/OS/File.hpp>`` ``<Tiny/OS/System.hpp>``
   * - Net
     - ``Tiny::Net``
     - ``<Tiny/Net/Socket.hpp>``
   * - TUI
     - ``Tiny::TUI``
     - ``<Tiny/TUI/Terminal.hpp>``
   * - DateTime
     - ``Tiny::DT``
     - ``<Tiny/DateTime/DateTime.hpp>``
   * - Events
     - ``Tiny::EV``
     - ``<Tiny/Events/Events.hpp>``
   * - Parser
     - (根命名空间)
     - ``<Tiny/Parser/CommandParser.hpp>``

.. note::

    其中 ``DateTime`` 模块的命名空间名是 ``DT``，而不是 ``DateTime``，请特别注意。
    ``Parser`` 模块下的 ``CommandParser`` 和 ``IniParser`` 两个类直接位于 ``Tiny`` 根命名空间下。


平台自动检测
~~~~~~~~~~~~

Tiny.cpp 内部通过预处理宏自动判断当前操作系统：

.. code-block:: cpp

    #if defined(_WIN32) || defined(_WIN64)
        #define TINY_CPP_MY_OS_WINDOWS
    #elif defined(__APPLE__) || defined(__linux__) || defined(__unix__)
        #define TINY_CPP_MY_OS_UNIX
    #endif

你**不需要**手动定义这些宏——只要包含了 Tiny.cpp 的头文件，宏就会被自动设置好，后续的跨平台代码将由库内部自行处理。


两种包含方式
~~~~~~~~~~~~

根据你导入库的方式不同，包含头文件的方式也略有差异：

**方式一：使用 CMake / XMake 静态库链接**

一行引入全部模块：

.. code-block:: cpp

    #include <Tiny/Tiny.hpp>

**方式二：手动复制模块目录到项目中**

按需引入需要的头文件：

.. code-block:: cpp

    #include "Tiny.hpp"                        // 聚合全部模块
    #include "OS/File.hpp"                     // 仅引入 OS 模块
    #include "TUI/Terminal.hpp"                // 仅引入 TUI 模块



模块速用示例
----------------

以下 6 个示例展示了 Tiny.cpp 中最常用的 API 套路。每个示例都简短、可独立运行，你可以把它们直接粘到 ``main.cpp`` 里编译执行来验证环境。

.. note::

    下列示例默认你使用 CMake / XMake 方式链接库，因此 ``#include`` 语法采用 ``<Tiny/...>`` 形式。
    如果你手动复制源码到项目中，请改为相应的相对路径写法。


OS - 文件与路径
~~~~~~~~~~~~~~~

``OS`` 模块提供两个核心类：

- ``OS::Path``：封装路径字符串，提供文件元数据（大小、权限、修改时间、类型等）
- ``OS::File``：RAII 风格的文件读写类，自动管理文件句柄

读取一个文件的内容并打印它的元数据：

.. code-block:: cpp

    #include <Tiny/OS/File.hpp>
    #include <Tiny/TUI/Terminal.hpp>

    int main() {
        using namespace Tiny;

        // 构造一个 Path 对象
        OS::Path path("README.md");

        // 查看文件是否存在、类型、大小
        if (path.isValid()) {
            auto size = path.fileSize();
            TUI::Terminal::printFormat(
                "文件 [{}] 大小为 {} 字节\r\n",
                path.shortFileName(), size
            );
        }

        // 读取整个文件内容
        OS::File file(path, OS::ReadOnly);
        if (file.isOpen()) {
            std::string content = file.readAllText();
            TUI::Terminal::print(content);
        }
        // File 析构时自动关闭文件句柄
        return 0;
    }

``OS::Path`` 还支持路径拼接与遍历：

.. code-block:: cpp

    // 路径拼接（返回新 Path 对象）
    OS::Path p = OS::Path("/home/user") / "documents" / "report.md";

    // 列出目录下所有条目（第一层）
    auto items = OS::FileSystem::listPath("/home/user");
    for (const auto& item : items) {
        if (item.isDirectory()) {
            TUI::Terminal::printFormat("[DIR ] {}\r\n", item.shortFileName());
        } else {
            TUI::Terminal::printFormat("[FILE] {}\r\n", item.shortFileName());
        }
    }

.. tip::

    目录遍历的进阶用法（递归列出多层目录、回调过滤）见 :doc:`/rst/demos/assets/list` 示例文档。


DateTime - 时间戳与格式化
~~~~~~~~~~~~~~~~~~~~~~~~~

``DateTime`` 模块命名空间为 ``Tiny::DT``，核心类是 ``DT::DateTime``。

.. code-block:: cpp

    #include <Tiny/DateTime/DateTime.hpp>
    #include <Tiny/TUI/Terminal.hpp>

    int main() {
        using namespace Tiny;

        // 取当前时间
        DT::DateTime now = DT::DateTime::now();

        // 格式化为字符串（自定义格式）
        TUI::Terminal::printFormat("当前时间: {}\r\n", now.formatString("%Y-%m-%d %H:%M:%S"));

        // 取毫秒级时间戳
        int64_t ts = DT::currentTimestamps();
        TUI::Terminal::printFormat("时间戳: {}\r\n", ts);

        // 时间戳相减（返回毫秒差值）
        auto later = DT::DateTime::now();
        auto diff  = later - now;   // Duration = int64_t 毫秒
        TUI::Terminal::printFormat("执行耗时: {} ms\r\n", diff);

        return 0;
    }


TUI - 终端输出
~~~~~~~~~~~~~~~

``TUI`` 模块提供 ``Terminal`` 类作为控制台输出的统一接口，支持：

- 彩色文字（前景/背景色）
- 格式化输出（自定义 ``{:width.precision}`` 风格）
- 链式 ``<<`` 运算符

.. code-block:: cpp

    #include <Tiny/TUI/Terminal.hpp>

    int main() {
        using namespace Tiny;
        using namespace TUI;

        // 1. 基础输出
        Terminal::printLine("Hello, Tiny.cpp!");
        Terminal::print("你好, ");
        Terminal::printLine("世界!");

        // 2. 格式化输出（类似 std::format 风格）
        int   count  = 42;
        float ratio  = 3.14159f;
        Terminal::printFormat(
            "数量 = {:>6d}, 比率 = {:.2f}\r\n",
            count, ratio
        );

        // 3. 彩色文字
        Terminal::setForegroundColor(Color::Green, true);  // 绿色高亮
        Terminal::printLine("成功 ✓");
        Terminal::reset();                                  // 恢复默认颜色

        Terminal::setForegroundColor(Color::Red);
        Terminal::printError("发生错误 ✗\r\n");             // 输出到 stderr
        Terminal::reset();

        // 4. 链式输出
        Terminal::print() << "你好" << ' ' << "Tiny.cpp" << '!' << "\r\n";
        Terminal::perror() << "这是一条错误信息\r\n";

        return 0;
    }

.. note::

    ``Terminal`` 类提供了两套静态方法：

    - ``Terminal::print()`` / ``Terminal::printLine()`` → 输出到 **stdout**
    - ``Terminal::perror()`` 方法返回的对象使用 ``<<`` 链式调用时 → 输出到 **stderr**


Events - 事件总线
~~~~~~~~~~~~~~~~~~

``Events`` 模块提供两套事件机制：

- ``EV::EventBus``：发布-订阅模式（单例，线程安全）
- ``EV::SubEvent``：定时器 / 条件触发的周期事件

下面演示一个简单的发布-订阅流程：

.. code-block:: cpp

    #include <Tiny/Events/Events.hpp>
    #include <Tiny/TUI/Terminal.hpp>

    // 1. 定义一个事件类型（继承 AbstractEvent）
    struct LogEvent : Tiny::EV::AbstractEvent {
        std::string message;
        LogEvent(std::string msg)
            : AbstractEvent(typeid(LogEvent)), message(std::move(msg)) {}
    };

    int main() {
        using namespace Tiny::EV;

        // 2. 订阅：当 LogEvent 被 publish 时执行回调
        auto& bus = EventBus::self();
        bus.subscribe<LogEvent>([](const AbstractEvent& ev) {
            const auto& log = static_cast<const LogEvent&>(ev);
            Tiny::TUI::Terminal::printFormat("[LOG] {}\r\n", log.message);
        });

        // 3. 发布事件
        bus.publish<LogEvent>(new LogEvent("程序启动了!"));
        bus.publish<LogEvent>(new LogEvent("执行完毕!"));

        // 4. 轮询事件队列（在主线程中处理）
        bus.pollEvents();

        return 0;
    }


Net - 网络通信
~~~~~~~~~~~~~~~

``Net`` 模块提供 ``Socket`` 和 ``Address`` 两个核心类，封装了平台相关的 Socket 操作。

下面演示一个 TCP Client，向 `example.com:80` 发送简单的 HTTP 请求并读取响应：

.. code-block:: cpp

    #include <Tiny/Net/Socket.hpp>
    #include <Tiny/TUI/Terminal.hpp>
    #include <string>

    int main() {
        using namespace Tiny;

        // 1. 创建一个 TCP Socket
        Net::Socket sock(Net::SocketType::TCP);

        // 2. 连接到 example.com:80
        if (!sock.connect("example.com", 80)) {
            TUI::Terminal::printError(
                "连接失败: {}\r\n", Net::getSocketErrorName(sock.lastError())
            );
            return 1;
        }

        // 3. 发送 HTTP 请求
        std::string request =
            "GET / HTTP/1.1\r\n"
            "Host: example.com\r\n"
            "Connection: close\r\n\r\n";
        sock.send(request);

        // 4. 接收响应
        Net::NetDatas data;
        int recv_len = 0;
        while (sock.recv(data, 4096, &recv_len)) {
            TUI::Terminal::print(
                std::string(data.begin(), data.begin() + recv_len)
            );
        }

        // 5. 关闭 Socket（析构时也会自动关闭）
        sock.close();
        return 0;
    }

.. note::

    ``Socket`` 类**不可拷贝**，只支持移动语义。析构时会自动关闭底层句柄，无需手动管理资源。


CommandParser - 命令行参数解析
~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~

``CommandParser`` 类让你在几十行内写出一个结构清晰的命令行工具。下面以一个简化版的 ``ping`` 命令为例：

.. code-block:: cpp

    #include <Tiny/Parser/CommandParser.hpp>
    #include <Tiny/TUI/Terminal.hpp>

    int main(int argc, char** argv) {
        Tiny::CommandParser parser(argc, argv);

        // 定义命令行参数
        parser.addCommand("host",   "i", "要测试连通性的目标主机",
                          true, {},  true,  true);   // 必填，带值
        parser.addCommand("count",  "c", "发送的数据包数量",
                          true, "4");                // 可选，默认 4
        parser.addCommand("verbose","v", "显示详细输出"); // 可选开关，无值
        parser.addLastCommand("help","h?", "显示帮助信息"); // 特殊命令

        // 解析命令行
        int err_index = 0;
        std::vector<std::string> missing;
        auto err_code = parser.exec(nullptr, &err_index, &missing);

        if (err_code != Tiny::CommandParser::NoError) {
            Tiny::TUI::Terminal::printError(
                "解析失败: {}\r\n",
                Tiny::CommandParser::getParseErrorName(err_code)
            );
            return 1;
        }

        // 遍历解析结果
        std::string host;
        int count = 4;
        bool verbose = false;

        for (const auto& cmd : parser.execCommandList()) {
            if (cmd.option_name == "host")    host    = cmd.value;
            if (cmd.option_name == "count")   count   = std::atoi(cmd.value.c_str());
            if (cmd.option_name == "verbose") verbose = true;
            if (cmd.option_name == "help") {
                Tiny::TUI::Terminal::print(
                    parser.generateHelpInfo(
                        Tiny::TUI::Terminal::screenSize().width
                    )
                );
                return 0;
            }
        }

        Tiny::TUI::Terminal::printFormat(
            "正在 ping {}，发送 {} 个包{}...\r\n",
            host, count, verbose ? " (verbose)" : ""
        );
        // TODO: 在这里实现真正的 ping 逻辑
        return 0;
    }

运行效果：

.. code-block:: text

    $ ./mytool --host example.com -c 10 -v
    正在 ping example.com，发送 10 个包 (verbose)...

    $ ./mytool -h
    Usage: ./mytool [OPTIONS]

    OPTIONS:
        --host,      -i <VAL>      要测试连通性的目标主机
        --count,     -c <VAL>      发送的数据包数量
        --verbose,   -v            显示详细输出
        --help,      -h            显示帮助信息



运行 Demos 验证环境
---------------------

如果你是通过源码编译 Tiny.cpp 的（参考 :doc:`快速安装 <../../md/quickstart/1_installation>`），编译脚本已经把源码仓库里自带的 8 个示例程序也一起构建了。这些 Demos 是理解 Tiny.cpp API 最直观的方式——它们几乎覆盖了所有模块的常见用法。

所有示例程序的说明见 :doc:`/rst/demos/1_intro`。

**使用 CMake 构建 Demos**

.. code-block:: bash

    # 在 build/ 目录下
    cmake .. -DTINY_BUILD_DEMO=ON
    cmake --build . --target Tree       # 构建 Tree 示例
    cmake --build . --target ping       # 构建 ping 示例

构建产物会放在 ``build/bin/demos/`` 目录下。

**使用 XMake 构建 Demos**

.. code-block:: bash

    xmake f --build_demo=y
    xmake                               # 默认会构建所有 target，包括 Demos
    xmake run Tree                      # 运行 Tree 示例
    xmake run ping -i example.com -c 4  # 运行 ping 示例并传参



下一步：深入各模块文档
-----------------------

在熟悉了基础用法之后，你可能想进一步了解各模块的完整 API。

本项目源码仓库（`https://github.com/CatIsNotFound/Tiny.cpp`）中已包含各模块的 Markdown 文档，位于仓库内 ``docs/zh/`` 目录下：

- **OS 模块** → ``docs/zh/OS/File.md`` 与 ``docs/zh/OS/System.md``
- **Net 模块** → ``docs/zh/Net/Net.md``
- **Events 模块** → ``docs/zh/Events/Event.md``
- **Parser 模块** → ``docs/zh/Parser/CommandParser.md`` 与 ``docs/zh/Parser/IniParser.md``
- **TUI 模块** → ``docs/zh/TUI/TUI.md``
- **DateTime 模块** → ``docs/zh/DateTime/DateTime.md``

完整的 API 参考文档正在持续建设中，敬请关注本仓库后续更新。
