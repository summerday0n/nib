#ifndef EDITOR_HPP
#define EDITOR_HPP

#include <string>
#include <utility>
#include <vector>

#include "Action.hpp"
#include "TextBuffer.hpp"

namespace nib {

class Editor {
public:
    void handle(const Action& action);

    const TextBuffer& buffer() const noexcept { return buffer_; }

    const std::string& status() const noexcept { return status_; }
    void setStatus(const std::string& message) { status_ = message; }

private:
    void perform(const Action& action);
    void undo();
    void redo();

    TextBuffer buffer_;
    std::vector<Change> undoStack_;
    std::vector<Change> redoStack_;
    std::string status_;
};

} 

#endif