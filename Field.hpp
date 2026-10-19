#ifndef FIELD_HOG
#define FIELD_HOG

#include <unordered_map>
#include <unordered_set>
#include <vector>

#include "Tile.hpp"
#include "Robot.hpp"


struct Position {
    int x;
    int y;

    bool operator== (const Position &other) const {
        return x == other.x && y == other.y;
    }
};

template<>
struct std::hash<Position> {
    std::size_t operator() (const Position &pos) const noexcept {
        std::size_t hx = std::hash<int>{}(pos.x);
        std::size_t hy = std::hash<int>{}(pos.y);
        return hx ^ (hy << 1);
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

    void spawnRobot(Robot *robot, Position pos);
    void removeRobot(Robot *robot);

    Position getRobotPosition(Robot *robot);
    void moveRobot(Robot *robot, Position to, int move_cost);

    void robotAttack(Robot *attacker, Robot *victim);
    void robotHeal(Robot *healer, Robot *patient);

    void restoreRobotsAP();

    std::unordered_map<Position, int> * findValidMoves(Robot *robot);
    std::unordered_set<Position> * findAllTilesInRange(Position pos, int range);
    std::unordered_set<Position> * findAllVisableTiles();

    std::vector<Robot*> * getAllAllyRobots();
    std::vector<Robot*> * getAllEnemyRobots();
};

#endif
