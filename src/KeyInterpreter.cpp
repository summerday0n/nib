#include "KeyInterpreter.hpp"

#include <charconv>
#include <limits>
#include <ncurses.h>

namespace nib {

namespace {

constexpr int ctrl(char letter) noexcept { return letter & 0x1f; }

constexpr int kEscape = 27;
constexpr int kDelete = 127;

bool isPrintable(int key) noexcept { return key >= ' ' && key < kDelete; }
bool isEnter(int key) noexcept { return key == '\n' || key == '\r' || key == KEY_ENTER; }
bool isBackspace(int key) noexcept { return key == KEY_BACKSPACE || key == kDelete || key == ctrl('H'); }

void run(Editor& editor, Operation op) { editor.handle(Action{op}); }

}

bool KeyInterpreter::handle(int key)
{
    switch (mode_) {
    case Mode::Normal: handleNormal(key); return true;
    case Mode::Insert: handleInsert(key); return true;
    case Mode::CommandLine: return handleCommandLine(key);
    }
    return true;
}

void KeyInterpreter::enter(Mode mode)
{
    mode_ = mode;
    pendingG_ = false;
    commandLine_.clear();
    editor_.setStatus({});
}

void KeyInterpreter::handleNormal(int key)
{
    if (pendingG_) {
        pendingG_ = false;
        if (key == 'g') {
            run(editor_, Operation::MoveFirstLine);
        }
        return;
    }

    switch (key) {
    case 'h': run(editor_, Operation::MoveLeft); break;
    case 'j': run(editor_, Operation::MoveDown); break;
    case 'k': run(editor_, Operation::MoveUp); break;
    case 'l': run(editor_, Operation::MoveRight); break;
    case 'w': run(editor_, Operation::MoveWordForward); break;
    case 'b': run(editor_, Operation::MoveWordBackward); break;
    case '^': run(editor_, Operation::MoveLineStart); break;
    case '$': run(editor_, Operation::MoveLineEnd); break;
    case 'G': run(editor_, Operation::MoveLastLine); break;
    case 'g': pendingG_ = true; break;
    case 'D': run(editor_, Operation::DeleteToLineEnd); break;
    case 'u': run(editor_, Operation::Undo); break;
    case ctrl('R'): run(editor_, Operation::Redo); break;
    case 'i': enter(Mode::Insert); break;
    case ':': enter(Mode::CommandLine); break;
    default: break;
    }
}

void KeyInterpreter::handleInsert(int key)
{
    if (key == kEscape) {
        enter(Mode::Normal);
    }
    else if (isEnter(key)) {
        run(editor_, Operation::BreakLine);
    }
    else if (isBackspace(key)) {
        run(editor_, Operation::Backspace);
    }
    else if (isPrintable(key)) {
        editor_.handle(Action{Operation::InsertChar, static_cast<char>(key)});
    }
}

bool KeyInterpreter::handleCommandLine(int key)
{
    if (key == kEscape) {
        enter(Mode::Normal);
    }
    else if (isEnter(key)) {
        const std::string command = commandLine_;
        enter(Mode::Normal);
        return execute(command);
    }
    else if (isBackspace(key)) {
        if (commandLine_.empty()) {
            enter(Mode::Normal);
        }
        else {
            commandLine_.pop_back();
        }
    }
    else if (isPrintable(key)) {
        commandLine_ += static_cast<char>(key);
    }
    return true;
}

bool KeyInterpreter::execute(const std::string& command)
{
    if (command.empty()) {
        return true;
    }
    if (command == "q") {
        return false;
    }

    std::size_t lineNumber = 0;
    const char* const end = command.data() + command.size();
    const auto [parsedTo, error] = std::from_chars(command.data(), end, lineNumber);

    if (parsedTo == end) {
        if (error == std::errc::result_out_of_range) {
            lineNumber = std::numeric_limits<std::size_t>::max();
        }
        editor_.handle(Action{Operation::MoveToLine, '\0', lineNumber});
    }
    else {
        editor_.setStatus("Not an editor command: " + command);
    }
    return true;
}

}
