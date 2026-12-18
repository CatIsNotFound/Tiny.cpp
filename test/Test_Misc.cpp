
#include "../src/Tiny.hpp"

using namespace Tiny;

int main(int argc, char *argv[]) {
    auto& render = TUI::TermBuffer::self();
    render.drawString({0, 0}, "Input your name: ");
    render.present();
    TUI::Terminal::setCursorVisible(true);
    auto name = TUI::Terminal::readLine();
    TUI::Terminal::setCursorVisible(false);
    render.drawString({1, 0}, "Your name: {}", name);
    render.present();
    TUI::Terminal::getKey();
    return 0;
}
