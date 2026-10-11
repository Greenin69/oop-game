#include <stdexcept>

#include "Field.hpp"


Field::Field(int height, int width): height_(height), width_(width) {
    if (height_ < 5 || width_ < 5) {
        throw std::range_error("Minimal size of field: 5x5");
    }
    if (height_ > 20 || width_ > 20) {
        throw std::range_error("Maximal size of field: 20x20");
    }

    field_ = new Tile*[height_];
    for (int i = 0; i < height_; i++) {
        field_[i] = new Tile[width_];
    }
}


Field::~Field() {
    for (int i = 0; i < height_; i++) {
        delete[] field_[i];
    }
    delete[] field_;
}


int Field::getHeight() {
    return height_;
}


int Field::getWidth() {
    return width_;
}


Tile * Field::getTile(Position pos) {
    if (pos.x >= 0 && pos.x < width_ && pos.y >= 0 && pos.y < height_) {
        return &(field_[pos.y][pos.x]);
    }
    return nullptr;
}


Tile * Field::getTile(int x, int y) {
    if (x >= 0 && x < width_ && y >= 0 && y < height_) {
        return &(field_[y][x]);
    }
    return nullptr;
}


Position Field::getRobotPosition(Robot *robot) {
    auto search = robots_on_field_.find(robot);
    if (search != robots_on_field_.end()) {
        return search->second;
    }
    return Position{-1, -1};
}


void Field::moveRobot(Robot *robot, Position to) {
    Tile *from_tile = getTile(getRobotPosition(robot));
    Tile *to_tile = getTile(to);

    if (from_tile && to_tile) {
        from_tile->setStandingRobot(nullptr);
        to_tile->setStandingRobot(robot);
        robots_on_field_[robot] = to;
    }
}


void Field::spawnRobot(Robot *robot, Position pos) {
    Tile *tile = getTile(pos);
    if (tile) {
        tile->setStandingRobot(robot);
        robots_on_field_[robot] = pos;
    }
}


void Field::removeRobot(Robot *robot) {
    Position pos = getRobotPosition(robot);
    if (pos.x != -1) {
        Tile *tile = getTile(pos);
        tile->setStandingRobot(nullptr);
        robots_on_field_.erase(robot);
    }
}
