#ifndef FIELD_HOG
#define FIELD_HOG

#include <unordered_map>
#include <unordered_set>
#include <vector>

#include "Position.hpp"
#include "Tile.hpp"
#include "Robot.hpp"


class Field {
private:
    int width_;
    int height_;

    Tile **field_;

    std::unordered_map<Robot*, Position> robots_on_field_;

public:
    Field(int width, int height);
    ~Field();

    int getHeight();
    int getWidth();

    Tile * getTile(Position pos);
    Tile * getTile(int x, int y);

    void spawnRobot(Robot *robot, Position pos);
    void removeRobot(Robot *robot);

    Position getRobotPosition(Robot *robot);
    void moveRobot(Robot *robot, Position to, int move_cost, bool teleportation = false);

    void robotAttack(Robot *attacker, Robot *victim);
    void robotHeal(Robot *healer, Robot *patient);

    void restoreRobotsAP();

    std::unordered_map<Position, int> * findValidMoves(Robot *robot);
    std::unordered_set<Position> * findAllTilesInRange(Position pos, int range, bool move_tiles = false);
    std::unordered_set<Position> * findAllVisableTiles();

    std::vector<Robot*> * getVectorOfRobots(std::vector<Affiliation> *affs);
};

#endif
