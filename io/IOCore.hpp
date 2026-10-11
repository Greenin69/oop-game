#ifndef IOCORE_HOG
#define IOCORE_HOG

#include "InputSys.hpp"
#include "OutputSys.hpp"

class IOCore {
private:
    InputSys *input_;
    OutputSys *output_;

    termios *input_og_settings_;
    termios *output_og_settings_;

public:
    IOCore(Field *filed, Cursor *cursor);
    ~IOCore();

private:
    void saveOriginalSettings();
    void restoreOriginalSettings();
    void setGameSettings();
};

#endif
