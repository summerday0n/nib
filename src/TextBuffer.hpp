#ifndef TEXTBUFFER_HPP
#define TEXTBUFFER_HPP

#include <cstddef>
#include <string>
#include <vector>

namespace nib {

struct Position {
    std::size_t row = 0;
    std::size_t col = 0;
};

inline bool operator==(Position a, Position b) noexcept { return a.row == b.row && a.col == b.col; }
inline bool operator!=(Position a, Position b) noexcept { return !(a == b); }

struct Change {
    std::size_t firstRow = 0;
    std::vector<std::string> removed;
    std::vector<std::string> inserted;
    Position before;
    Position after;
};

class TextBuffer {
public:
    std::size_t lineCount() const noexcept { return lines_.size(); }
    std::size_t lastRow() const noexcept { return lines_.size() - 1; }
    const std::string& line(std::size_t row) const { return lines_.at(row); }
    Position cursor() const noexcept { return cursor_; }

    void setCursor(Position position) noexcept { cursor_ = position; }
    void apply(const Change& change);
    void revert(const Change& change);

private:
    void replaceLines(std::size_t first, std::size_t count,
                      const std::vector<std::string>& replacement);

    std::vector<std::string> lines_{std::string{}};
    Position cursor_;
};

} 

#endif