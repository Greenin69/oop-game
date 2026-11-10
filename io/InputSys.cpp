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

        case '1': return Key::skill1;
        case '2': return Key::skill2;
        case '3': return Key::skill3;
        case '4': return Key::skill4;

        case '!': return Key::upgrade_skill1;  // shift + 1
        case '@': return Key::upgrade_skill2;  // shift + 2
        case '#': return Key::upgrade_skill3;  // shift + 3
        case '$': return Key::upgrade_skill4;  // shift + 4

        case 'v': return Key::view;
        case ' ': return Key::select;
        case 27 : return Key::cancel;   // ESC
        case 10 : return Key::turn_end; // Enter
    }

    return Key::none;
}
