#include "TextBuffer.hpp"

#include <iterator>

namespace nib {

void TextBuffer::apply(const Change& change)
{
    replaceLines(change.firstRow, change.removed.size(), change.inserted);
    cursor_ = change.after;
}

void TextBuffer::revert(const Change& change)
{
    replaceLines(change.firstRow, change.inserted.size(), change.removed);
    cursor_ = change.before;
}

void TextBuffer::replaceLines(std::size_t first, std::size_t count,
                              const std::vector<std::string>& replacement)
{
    const auto begin = std::next(lines_.begin(), static_cast<std::ptrdiff_t>(first));
    const auto end = std::next(begin, static_cast<std::ptrdiff_t>(count));
    lines_.insert(lines_.erase(begin, end), replacement.begin(), replacement.end());
}

}
