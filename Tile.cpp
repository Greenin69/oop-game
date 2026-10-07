#include "Tile.hpp"

Tile::Tile(int ap_cost = 1): ap_cost_(ap_cost), standing_robot_(nullptr) {}

int Tile::getAPCost() {
    return ap_cost_;
}

void Tile::setAPCost(int ap_cost) {
    ap_cost_ = ap_cost;
}

Robot * Tile::getStandingRobot() {
    return standing_robot_;
}

void Tile::setStandingRobot(Robot *robot) {
    standing_robot_ = robot;
}
