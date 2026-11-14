#ifndef ACTION_HPP
#define ACTION_HPP

#include <cstddef>

namespace nib {

enum class Operation {
    InsertChar,
    Backspace,
    BreakLine,
    DeleteToLineEnd,
    MoveUp,
    MoveDown,
    MoveLeft,
    MoveRight,
    MoveLineStart,
    MoveLineEnd,
    MoveWordForward,
    MoveWordBackward,
    MoveFirstLine,
    MoveLastLine,
    MoveToLine,
    Undo,
    Redo,
};

struct Action {
    Operation op;
    char ch = '\0';
    std::size_t lineNumber = 0;
};

}

#endif