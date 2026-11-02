#include <cstdlib>

#include "RobotControl.hpp"

RobotControl::RobotControl(Field *field): field_(field) {}


void RobotControl::makeAllyRobotsMoves() {
    std::vector<Affiliation> aff = {Affiliation::ally};
    std::vector<Robot*> *robots = field_->getVectorOfRobots(&aff);

    for (size_t i = 0; i < robots->size(); i++) {
        Robot *robot = (*robots)[i];
        if (robot->getAffiliation() == Affiliation::player) {
            continue;
        }

        moveRobotToRandomTile(robot);

        attackRandomEnemy(robot);
    }

    delete robots;
}


void RobotControl::makeEnemyRobotsMoves() {
    std::vector<Affiliation> aff = {Affiliation::enemy};
    std::vector<Robot*> *robots = field_->getVectorOfRobots(&aff);

    for (size_t i = 0; i < robots->size(); i++) {

        Robot *robot = (*robots)[i];

        moveRobotToRandomTile(robot);

        if (rand() % 2 == 0) {
            attackRandomEnemy(robot);
        }
    }

    delete robots;
}


void RobotControl::moveRobotToRandomTile(Robot *robot) {
    std::unordered_map<Position, int> *valid_moves = field_->findValidMoves(robot);
    auto it = valid_moves->begin();
    for (size_t i = 0; i < rand() % valid_moves->size(); i++) {
        it++;
    }
    field_->moveRobot(robot, it->first, it->second);

    delete valid_moves;
}


void RobotControl::attackRandomEnemy(Robot *robot) {
    if (robot->getAvailableAP() < RB_DEFAULT_ATTACK_COST) {
        return;
    }

    Affiliation robot_af = robot->getAffiliation();

    std::unordered_set<Position> *attack_tiles = field_->findAllTilesInRange(field_->getRobotPosition(robot), robot->getAttackRange());

    for (auto it = attack_tiles->begin(); it != attack_tiles->end(); it++) {
        Robot *victim = field_->getTile(*it)->getStandingRobot();

        if (victim) {
            if (robot_af == Affiliation::ally && victim->getAffiliation() == Affiliation::enemy) {
                field_->robotAttack(robot, victim);
                break;
            }
            else if (robot_af == Affiliation::ally && victim->getAffiliation() == Affiliation::player) {
                field_->robotHeal(robot, victim);
                break;
            }
            else if (robot_af == Affiliation::enemy && victim->getAffiliation() == Affiliation::ally) {
                field_->robotAttack(robot, victim);
                break;
            }
            else if (robot_af == Affiliation::enemy && victim->getAffiliation() == Affiliation::player) {
                field_->robotAttack(robot, victim);
                break;
            }
        }
    }

    delete attack_tiles;
}
