#include <termios.h>
#include <unistd.h>

#include "InputSys.hpp"


Key InputSys::readKey() {
    char ch;

    if (read(STDIN_FILENO, &ch, 1) == 0) {
        return Key::none;
    }

    switch (ch) {
        case 'q': return Key::quit;

        case 'w': return Key::up;
        case 's': return Key::down;
        case 'a': return Key::left;
        case 'd': return Key::right;

        case ' ': return Key::select;
        case 27 : return Key::cancel;   // ESC
        case 10 : return Key::turn_end; // Enter
    }

    return Key::none;
}
