#ifndef TILE_HOG
#define TILE_HOG

#include "Robot.hpp"

class Tile {
private:
    int ap_cost_;
    Robot *standing_robot_;

public:
    Tile(int ap_cost = 1);

    int getAPCost(); 
    void setAPCost(int ap_cost); 

    Robot * getStandingRobot(); 
    void setStandingRobot(Robot *robot); 
}
#endif
