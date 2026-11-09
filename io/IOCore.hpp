#ifndef IOCORE_HOG
#define IOCORE_HOG

#include <termios.h>

#include "InputSys.hpp"
#include "OutputSys.hpp"
#include "InfoOutput.hpp"
#include "SkillOutput.hpp"


class IOCore {
private:
    termios *input_og_settings_;
    termios *output_og_settings_;

public:
    InputSys *input_;
    OutputSys *output_;
    InfoOutput *info_out_;
    SkillOutput *skill_out_;

    IOCore(Field *filed, Cursor *cursor);
    ~IOCore();

private:
    void saveOriginalSettings();
    void restoreOriginalSettings();
    void setGameSettings();
};

#endif
