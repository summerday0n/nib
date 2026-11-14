#ifndef TERMINAL_HPP
#define TERMINAL_HPP

namespace nib {

class Terminal {
public:
    Terminal();
    ~Terminal();

    Terminal(const Terminal&) = delete;
    Terminal& operator=(const Terminal&) = delete;

    int readKey();
};

}

#endif