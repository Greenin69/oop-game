#ifndef FIELD_HOG
#define FIELD_HOG

#include <unordered_map>

#include "Tile.hpp"
#include "Robot.hpp"


struct Position {
    int x;
    int y;

    bool operator== (Position &other) {
        return x == other.x && y == other.y;
    }
};


class Field {
private:
    int height_;
    int width_;

    Tile **field_;

    std::unordered_map<Robot*, Position> robots_on_field_;

public:
    Field(int height, int width);
    ~Field();

    int getHeight();
    int getWidth();

    Tile * getTile(Position pos);
    Tile * getTile(int x, int y);

    Position getRobotPosition(Robot *robot);
    void moveRobot(Robot *robot, Position to);
    void spawnRobot(Robot *robot, Position pos);
    void removeRobot(Robot *robot);
};

#endif
