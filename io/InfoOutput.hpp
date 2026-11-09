#ifndef INFOOUTPUT_HOG
#define INFOOUTPUT_HOG

#include <unordered_set>
#include <unordered_map>

#include "OutputSys.hpp"
#include "../Position.hpp"
#include "../Field.hpp"
#include "../Tile.hpp"
#include "../Robot.hpp"


class InfoOutput: protected OutputSys {
public:
    InfoOutput(Field *field, Cursor *cursor);

    void printTileInfo(Position pos, std::unordered_set<Position> *visable_tiles);
    void printRobotInfo(Robot *robot);
    void printStatusInfo(Status *status);
    void printMoveTileInfo(std::unordered_map<Position, int> *highlighted_tiles, Position pos, int robot_ap, std::unordered_set<Position> *visable_tiles);

private:
    void clearInfoScreen();
    void takeNextLine();
};

#endif
