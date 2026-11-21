#ifndef TILE_HOG
#define TILE_HOG

#include "Robot.hpp"
#include "Status.hpp"
#include "StatusCreator.hpp"

class Tile {
private:
    int ap_cost_;
    Robot *standing_robot_;

public:
    std::vector<StatusCreator> statuses_;

    Tile(int ap_cost = 1);

    int getAPCost();
    void setAPCost(int ap_cost);

    Robot * getStandingRobot();
    void setStandingRobot(Robot *robot);

    void addStatus(StatusId id);
};
#endif
