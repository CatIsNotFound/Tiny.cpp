
#include "../src/Tiny.hpp"

using namespace Tiny;

int main(int argc, char *argv[]) {
    EV::SubEvent s_ev(1, "asd", [] (const std::atomic<bool>&) {
        TUI::Terminal::print("Waiting...");
        std::this_thread::sleep_for(std::chrono::milliseconds(3000));
        TUI::Terminal::print("OK\n");
    });
    EV::SubEvent e_ev(2, "qwe", [] (const std::atomic<bool>&) {
        std::this_thread::sleep_for(std::chrono::milliseconds(5000));
        TUI::Terminal::print("OK\n");
    });
    EV::SubEventsMap s_ev_map;
    s_ev_map.addEvent(s_ev);
    s_ev_map.addEvent(e_ev);
    s_ev_map.execEvent(1);
    s_ev_map.execEvent(2);
    TUI::Terminal::print("S ");
    s_ev_map.waitAllEvents();
    return 0;
}
