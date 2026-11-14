#include "Terminal.hpp"

#include <array>
#include <csignal>
#include <cstdlib>

#include <ncurses.h>

namespace nib {

namespace {

constexpr std::array kFatalSignals{SIGTERM, SIGSEGV, SIGILL, SIGINT, SIGABRT, SIGFPE};

void restoreTerminalAndReraise(int signal)
{
    endwin();
    std::signal(signal, SIG_DFL);
    std::raise(signal);
}

} 

Terminal::Terminal()
{
    setenv("ESCDELAY", "25", 0);

    initscr();
    raw();
    noecho();
    keypad(stdscr, TRUE);

    for (const int signal : kFatalSignals) {
        std::signal(signal, restoreTerminalAndReraise);
    }
}

Terminal::~Terminal()
{
    for (const int signal : kFatalSignals) {
        std::signal(signal, SIG_DFL);
    }
    echo();
    endwin();
}

int Terminal::readKey()
{
    return getch();
}

}
