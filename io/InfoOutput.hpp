#ifndef INFOOUTPUT_HOG
#define INFOOUTPUT_HOG

#include "OutputSys.hpp"
#include "../Field.hpp"
#include "../Tile.hpp"
#include "../Robot.hpp"

class InfoOutput: protected OutputSys{
public:
    InfoOutput(Field *field, Cursor *cursor);

    void printTileInfo(Position pos);
    void printRobotInfo(Robot *robot);

private:
    void clearInfoScreen();
    void takeNextLine();
};

#endif
