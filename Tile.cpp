#include "Tile.hpp"

Tile::Tile(int ap_cost): ap_cost_(ap_cost), standing_robot_(nullptr), status_(StatusId::none) {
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


StatusId Tile::getStatusId() {
    return status_;
}


void Tile::setStatusId(StatusId id) {
    status_ = id;
}


Status * Tile::getStatus() {
    Status *status;
    switch (status_) {
        case StatusId::none:
            status = nullptr;
            break;
        case StatusId::slowdown:
            status = new Slowdown;
            break;
        case StatusId::overload:
            status = new Overload;
            break;
        case StatusId::burn:
            status = new Burn(1);
            break;
        case StatusId::shield:
            status = new Shield(5);
            break;
    }

    return status;
}
