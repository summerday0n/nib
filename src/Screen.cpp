#include "Screen.hpp"

#include <algorithm>
#include <string>
#include <string_view>

#include <ncurses.h>

namespace nib {

namespace {

std::string spaces(int count)
{
    return std::string(static_cast<std::size_t>(std::max(count, 0)), ' ');
}

std::string rightAligned(const std::string& text, int width)
{
    return spaces(width - static_cast<int>(text.size())) + text;
}


void overlay(std::string& target, int at, std::string_view text)
{
    const int width = static_cast<int>(target.size());
    for (int i = 0; i < static_cast<int>(text.size()); ++i) {
        if (const int x = at + i; x >= 0 && x < width) {
            target[static_cast<std::size_t>(x)] = text[static_cast<std::size_t>(i)];
        }
    }
}


void scrollIntoView(std::size_t& first, std::size_t position, int extent)
{
    const auto span = static_cast<std::size_t>(std::max(extent, 1) - 1);
    if (position < first) {
        first = position;
    }
    else if (position > first + span) {
        first = position - span;
    }
}

std::string statusMessage(const Editor& editor, const KeyInterpreter& input)
{
    switch (input.mode()) {
    case Mode::CommandLine: return ':' + input.commandLine();
    case Mode::Insert: return editor.status().empty() ? "-- INSERT --" : editor.status();
    case Mode::Normal: break;
    }
    return editor.status();
}

void drawRow(int y, std::string row, int width)
{
    row.resize(static_cast<std::size_t>(std::max(width, 0)), ' ');
    mvaddnstr(y, 0, row.c_str(), width);
}

} 

void Screen::render(const Editor& editor, const KeyInterpreter& input)
{
    const TextBuffer& buffer = editor.buffer();
    const Position cursor = buffer.cursor();

    int height = 0;
    int width = 0;
    getmaxyx(stdscr, height, width);

    const int numberWidth = static_cast<int>(std::to_string(buffer.lineCount()).size()) + 1;
    const int gutterWidth = numberWidth + 2;
    const int textHeight = height - 2;
    const int textWidth = width - gutterWidth;

    scrollIntoView(topRow_, cursor.row, textHeight);
    scrollIntoView(leftCol_, cursor.col, textWidth);

    for (int y = 0; y < textHeight; ++y) {
        const std::size_t row = topRow_ + static_cast<std::size_t>(y);
        const bool hasLine = row < buffer.lineCount();

        std::string text = rightAligned(hasLine ? std::to_string(row + 1) : "", numberWidth) + " |";
        if (hasLine && leftCol_ < buffer.line(row).size()) {
            text += buffer.line(row).substr(leftCol_, static_cast<std::size_t>(std::max(textWidth, 0)));
        }
        drawRow(y, std::move(text), width);
    }

    drawRow(height - 2, spaces(gutterWidth) + std::string(static_cast<std::size_t>(std::max(textWidth, 0)), '-'), width);

    const std::string position =
        "Ln " + std::to_string(cursor.row + 1) + " Col " + std::to_string(cursor.col + 1);
    const int positionWidth = static_cast<int>(position.size());
    const auto messageRoom = static_cast<std::size_t>(std::max(textWidth - positionWidth - 4, 0));
    const bool typingCommand = input.mode() == Mode::CommandLine;

    const std::string fullMessage = statusMessage(editor, input);
    std::string_view message = fullMessage;
    if (message.size() > messageRoom) {
        message = typingCommand ? message.substr(message.size() - messageRoom) : message.substr(0, messageRoom);
    }

    std::string status = spaces(textWidth);
    overlay(status, 0, message);
    overlay(status, textWidth - 1 - positionWidth, position);

    const std::string scrollMarker(static_cast<std::size_t>(numberWidth + 1), leftCol_ > 0 ? '<' : ' ');
    drawRow(height - 1, scrollMarker + ' ' + status, width);

    if (typingCommand) {
        move(height - 1, gutterWidth + static_cast<int>(message.size()));
    }
    else {
        move(static_cast<int>(cursor.row - topRow_), gutterWidth + static_cast<int>(cursor.col - leftCol_));
    }
    refresh();
}

}
