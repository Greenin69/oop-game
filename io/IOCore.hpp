#ifndef IOCORE_HOG
#define IOCORE_HOG

#include <termios.h>

#include "InputSys.hpp"
#include "OutputSys.hpp"

class IOCore {
private:
    termios *input_og_settings_;
    termios *output_og_settings_;

public:
    InputSys *input_;
    OutputSys *output_;

    IOCore(Field *filed, Cursor *cursor);
    ~IOCore();

private:
    void saveOriginalSettings();
    void restoreOriginalSettings();
    void setGameSettings();
};

#endif
