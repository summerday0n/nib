#ifndef KEYINTERPRETER_HPP
#define KEYINTERPRETER_HPP

#include <string>

#include "Editor.hpp"

namespace nib {

enum class Mode {
    Normal,
    Insert,
    CommandLine,
};


class KeyInterpreter {
public:
    explicit KeyInterpreter(Editor& editor) noexcept : editor_{editor} {}

    bool handle(int key);

    Mode mode() const noexcept { return mode_; }

    const std::string& commandLine() const noexcept { return commandLine_; }

private:
    void handleNormal(int key);
    void handleInsert(int key);
    bool handleCommandLine(int key);
    bool execute(const std::string& command);
    void enter(Mode mode);

    Editor& editor_;
    Mode mode_ = Mode::Normal;
    bool pendingG_ = false;
    std::string commandLine_;
};

}

#endif