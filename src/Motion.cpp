#include "Motion.hpp"

#include <cctype>

namespace nib {

namespace {

enum class CharClass { Blank, Punctuation, Word };

CharClass classify(char c)
{
    const auto uc = static_cast<unsigned char>(c);
    if (std::isspace(uc)) {
        return CharClass::Blank;
    }
    return std::isalnum(uc) || c == '_' ? CharClass::Word : CharClass::Punctuation;
}

CharClass classAt(const TextBuffer& buffer, Position p)
{
    const std::string& line = buffer.line(p.row);
    return p.col < line.size() ? classify(line[p.col]) : CharClass::Blank;
}

} 

Position nextWordStart(const TextBuffer& buffer, Position from)
{
    Position p = from;
    const auto length = [&] { return buffer.line(p.row).size(); };

    if (const CharClass start = classAt(buffer, p); start != CharClass::Blank) {
        while (p.col < length() && classAt(buffer, p) == start) {
            ++p.col;
        }
    }

    for (;;) {
        while (p.col < length() && classAt(buffer, p) == CharClass::Blank) {
            ++p.col;
        }
        if (p.col < length() || p.row == buffer.lastRow()) {
            return p;
        }
        ++p.row;
        p.col = 0;
        if (length() == 0) {
            return p;
        }
    }
}

Position previousWordStart(const TextBuffer& buffer, Position from)
{
    Position p = from;

    do {
        if (p.col > 0) {
            --p.col;
        }
        else if (p.row > 0) {
            --p.row;
            p.col = buffer.line(p.row).size();
            if (p.col == 0) {
                return p;
            }
        }
        else {
            return p;
        }
    } while (classAt(buffer, p) == CharClass::Blank);

    const std::string& line = buffer.line(p.row);
    const CharClass word = classify(line[p.col]);
    while (p.col > 0 && classify(line[p.col - 1]) == word) {
        --p.col;
    }
    return p;
}

}
