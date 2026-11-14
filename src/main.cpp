#include <cstdlib>
#include <exception>
#include <iostream>
#include <string>

#include "Editor.hpp"
#include "KeyInterpreter.hpp"
#include "Screen.hpp"
#include "Terminal.hpp"

namespace {

void runEditor()
{
    nib::Terminal terminal;
    nib::Editor editor;
    nib::KeyInterpreter input{editor};
    nib::Screen screen;

    do {
        screen.render(editor, input);
    } while (input.handle(terminal.readKey()));
}

}

int main(int argc, char* argv[])
{
    const std::string program = argc > 0 ? argv[0] : "nib";
    int exitCode = EXIT_SUCCESS;
    try {
        runEditor();
    }
    catch (const std::exception& e) {
        std::cerr << program << ": " << e.what() << '\n';
        exitCode = EXIT_FAILURE;
    }
    return exitCode;
}
