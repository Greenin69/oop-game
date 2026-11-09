#include <termios.h>
#include <unistd.h>

#include "IOCore.hpp"


IOCore::IOCore(Field *field, Cursor *cursor) {
    saveOriginalSettings();
    setGameSettings();

    std::setvbuf(stdout, nullptr, _IONBF, 0);

    input_ = new InputSys;
    output_ = new OutputSys(field, cursor);
    info_out_ = new InfoOutput(field, cursor);
    skill_out_ = new SkillOutput(field, cursor);
}


IOCore::~IOCore() {
    restoreOriginalSettings();

    delete input_og_settings_;
    delete output_og_settings_;

    delete input_;
    delete output_;
    delete info_out_;
    delete skill_out_;
}


void IOCore::saveOriginalSettings() {
    input_og_settings_ = new termios;
    output_og_settings_ = new termios;

    tcgetattr(STDIN_FILENO, input_og_settings_);
    tcgetattr(STDOUT_FILENO, output_og_settings_);
}


void IOCore::restoreOriginalSettings() {
    tcsetattr(STDIN_FILENO, TCSANOW, input_og_settings_);
    tcsetattr(STDOUT_FILENO, TCSANOW, output_og_settings_);
}


void IOCore::setGameSettings() {
    termios game_settings;
    tcgetattr(STDIN_FILENO, &game_settings);

    game_settings.c_lflag &= ~ICANON;
    game_settings.c_lflag &= ~ECHO;
//    game_settings.c_cc[VMIN] = 0;
//    game_settings.c_cc[VTIME] = 0;

    tcsetattr(STDIN_FILENO, TCSANOW, &game_settings);
}
