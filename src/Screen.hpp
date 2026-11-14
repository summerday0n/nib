#ifndef SCREEN_HPP
#define SCREEN_HPP

#include <cstddef>

#include "Editor.hpp"
#include "KeyInterpreter.hpp"

namespace nib {

class Screen {
public:
    void render(const Editor& editor, const KeyInterpreter& input);

private:
    std::size_t topRow_ = 0;
    std::size_t leftCol_ = 0;
};

}

#endif