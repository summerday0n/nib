#include "Editor.hpp"

#include <algorithm>
#include <stdexcept>
#include <string_view>
#include <utility>
#include <variant>

#include "Motion.hpp"

namespace nib {

namespace {

struct Move {
    Position to;
};

struct Rejected {
    std::string_view reason;
};

using Plan = std::variant<Change, Move, Rejected>;

Plan plan(const TextBuffer& buffer, const Action& action)
{
    const Position cursor = buffer.cursor();
    const std::size_t row = cursor.row;
    const std::size_t col = cursor.col;
    const std::string& line = buffer.line(row);
    const std::size_t lastRow = buffer.lastRow();

    const auto lengthOf = [&](std::size_t r) { return buffer.line(r).size(); };
    const auto moveToRow = [&](std::size_t r) { return Move{{r, std::min(col, lengthOf(r))}}; };

    switch (action.op) {
    case Operation::InsertChar: {
        std::string edited = line;
        edited.insert(col, 1, action.ch);
        return Change{row, {line}, {std::move(edited)}, cursor, {row, col + 1}};
    }
    case Operation::BreakLine:
        return Change{row, {line}, {line.substr(0, col), line.substr(col)}, cursor, {row + 1, 0}};

    case Operation::Backspace: {
        if (col > 0) {
            std::string edited = line;
            edited.erase(col - 1, 1);
            return Change{row, {line}, {std::move(edited)}, cursor, {row, col - 1}};
        }
        if (row == 0) {
            return Rejected{"Already at beginning"};
        }
        const std::string& previous = buffer.line(row - 1);
        return Change{row - 1, {previous, line}, {previous + line}, cursor, {row - 1, previous.size()}};
    }
    case Operation::DeleteToLineEnd:
        if (col >= line.size()) {
            return Rejected{"Nothing to delete"};
        }
        return Change{row, {line}, {line.substr(0, col)}, cursor, cursor};

    case Operation::MoveUp:
        if (row == 0) {
            return Rejected{"Already at top"};
        }
        return moveToRow(row - 1);

    case Operation::MoveDown:
        if (row == lastRow) {
            return Rejected{"Already at bottom"};
        }
        return moveToRow(row + 1);

    case Operation::MoveLeft:
        if (col > 0) {
            return Move{{row, col - 1}};
        }
        if (row > 0) {
            return Move{{row - 1, lengthOf(row - 1)}};
        }
        return Rejected{"Already at beginning"};

    case Operation::MoveRight:
        if (col < line.size()) {
            return Move{{row, col + 1}};
        }
        if (row < lastRow) {
            return Move{{row + 1, 0}};
        }
        return Rejected{"Already at end"};

    case Operation::MoveLineStart:
        return Move{{row, 0}};

    case Operation::MoveLineEnd:
        return Move{{row, line.size()}};

    case Operation::MoveWordForward:
        if (const Position to = nextWordStart(buffer, cursor); to != cursor) {
            return Move{to};
        }
        return Rejected{"Already at end"};

    case Operation::MoveWordBackward:
        if (const Position to = previousWordStart(buffer, cursor); to != cursor) {
            return Move{to};
        }
        return Rejected{"Already at beginning"};

    case Operation::MoveFirstLine:
        return moveToRow(0);

    case Operation::MoveLastLine:
        return moveToRow(lastRow);

    case Operation::MoveToLine:
        return moveToRow(std::clamp<std::size_t>(action.lineNumber, 1, lastRow + 1) - 1);

    case Operation::Undo:
    case Operation::Redo:
        break;
    }
    throw std::logic_error("plan() called with a history operation");
}

} 

void Editor::handle(const Action& action)
{
    switch (action.op) {
    case Operation::Undo: undo(); break;
    case Operation::Redo: redo(); break;
    default: perform(action); break;
    }
}

void Editor::perform(const Action& action)
{
    Plan result = plan(buffer_, action);

    if (const auto* rejected = std::get_if<Rejected>(&result)) {
        status_ = rejected->reason;
        return;
    }

    if (const auto* move = std::get_if<Move>(&result)) {
        buffer_.setCursor(move->to);
    }
    else {
        Change& change = std::get<Change>(result);
        buffer_.apply(change);
        undoStack_.push_back(std::move(change));
        redoStack_.clear();
    }
    status_.clear();
}

void Editor::undo()
{
    if (undoStack_.empty()) {
        status_ = "Already at oldest change";
        return;
    }
    buffer_.revert(undoStack_.back());
    redoStack_.push_back(std::move(undoStack_.back()));
    undoStack_.pop_back();
    status_.clear();
}

void Editor::redo()
{
    if (redoStack_.empty()) {
        status_ = "Already at newest change";
        return;
    }
    buffer_.apply(redoStack_.back());
    undoStack_.push_back(std::move(redoStack_.back()));
    redoStack_.pop_back();
    status_.clear();
}

} 
