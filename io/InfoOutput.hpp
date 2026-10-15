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
    void printMoveTileInfo(std::unordered_map<Position, int> *highlighted_tiles, Position pos, int robot_ap);

private:
    void clearInfoScreen();
    void takeNextLine();
};

#endif
