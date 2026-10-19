#ifndef ROBOTCONTROL_HOG
#define ROBOTCONTROL_HOG

#include <vector>

#include "Field.hpp"
#include "Robot.hpp"


class RobotControl {
private:
    Field *field_;

public:
    RobotControl(Field *field);

    void makeAllyRobotsMoves();
    void makeEnemyRobotsMoves();

private:
    void moveRobotToRandomTile(Robot *robot);
    void attackRandomEnemy(Robot *robot);
};


#endif
