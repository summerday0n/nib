#ifndef MOTION_HPP
#define MOTION_HPP

#include "TextBuffer.hpp"

namespace nib {

Position nextWordStart(const TextBuffer& buffer, Position from);
Position previousWordStart(const TextBuffer& buffer, Position from);

}

#endif