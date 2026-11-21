#include "Tile.hpp"

Tile::Tile(int ap_cost): ap_cost_(ap_cost), standing_robot_(nullptr) {
    if (ap_cost_ < 0) {
        ap_cost_ = 0;
    }
}

int Tile::getAPCost() {
    return ap_cost_;
}

void Tile::setAPCost(int ap_cost) {
    if (ap_cost < 0) {
        ap_cost = 0;
    }
    ap_cost_ = ap_cost;
}

Robot * Tile::getStandingRobot() {
    return standing_robot_;
}

void Tile::setStandingRobot(Robot *robot) {
    standing_robot_ = robot;
}


void Tile::addStatus(StatusId id) {
    if (statuses_.size() >= 2) return;
    statuses_.push_back(StatusCreator(id));
}
