#ifndef TILE_HOG
#define TILE_HOG

#include "Robot.hpp"
#include "Status.hpp"

class Tile {
private:
    int ap_cost_;
    Robot *standing_robot_;
    StatusId status_;


public:
    Tile(int ap_cost = 1);

    int getAPCost();
    void setAPCost(int ap_cost);

    Robot * getStandingRobot();
    void setStandingRobot(Robot *robot);

    StatusId getStatusId();
    void setStatusId(StatusId id);
    Status * getStatus();
};
#endif
