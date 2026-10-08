#include <termios.h>
#include <unistd.h>

class IOCore {
private:
    InputSys *input;
    OutputSys *output;

    termios_p input_og_settings;
    termios_p output_og_settings;

public:
    IOCore();
    ~IOCore();

private:
    void saveOriginalSettings();
    void restoreOriginalSettings();
    void setGameSettings();
}

IOCore::IOCore() {
    saveOriginalSettings();
    setGameSettings();

    input = new InputSys;
    output = new OutputSys;
}

IOCore::~IOCore() {
    restoreOriginalSettings();

    delete input_og_settings;
    delete output_og_settings;

    delete input;
    delete output;
}


IOCore::saveOriginalSettings() {
    input_og_settings = new termios;
    output_og_settings = new termios;
    tcgetattr(STDIN_FILENO, input_og_settings);
    tcgetattr(STDOUT_FILENO, output_og_settings);
}

IOCore::restoreOriginalSettings() {
    tcsetattr(STDIN_FILENO, input_og_settings);
    tcsetattr(STDOUT_FILENO, output_og_settings);
}
