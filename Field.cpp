#include <exception>
#include <unordered_map>


struct Position {
    int x;
    int y;
};


class Tile {
private:
    int ap_cost_;
    Robot *standing_robot_;

public:
    Tile(int ap_cost = 1) {
        ap_cost_ = ap_cost;
        standing_robot_ = nullptr;
    }

    int getAPCost() {
        return ap_cost_;
    }

    void setAPCost(int ap_cost) {
        ap_cost_ = ap_cost;
    }

    Robot * getStandingRobot() {
        return standing_robot_;
    }

    void setStandingRobot(Robot *robot) {
        standing_robot_ = robot;
    }

}


class Field {
private:
    int height_;
    int width_;

    Tile **field_;

    std::unordered_map<Robot*, Position> robots_on_field_;

public:
    Field(int height, int width) {
        if (height < 5 || width < 5) {
            throw std::range_error("Minimal size of field: 5x5");
        }
        if (height > 20 || width > 20) {
            throw std::range_error("Maximal size of field: 20x20");
        }

        height_ = height;
        width_ = width;

        field_ = new Tile*[height_];
        for (int i = 0; i < height_; i++) {
            field_[i] = new Tile[width_];
        }
    }

    ~Field() {
        for (int i = 0; i < height_; i++) {
            delete[] field_[i];
        }
        delete[] field_;
    }


    Tile * getTile(Position pos) {
        if (pos.x >= 0 && pos.x < width_ && pos.y >= 0 && pos.y < height_) {
            return &(field_[pos.y][pos.x]);
        }
        return nullptr;
    }

    Tile * getTile(int x, int y) {
        if (x >= 0 && x < width_ && y >= 0 && y < height_) {
            return &(field_[y][x]);
        }
        return nullptr;
    }

    Position getRobotPosition(Robot *robot) {
        auto search = robots_on_field_.find(robot);
        if (search != robots_on_field_.end()) {
            return search->second;
        }
        return Position{-1, -1};
    }

    void moveRobot(Robot *robot, Position to) {
        Tile *from_tile = getTile(getRobotPosition(robot));
        Tile *to_tile = getTile(to);

        if (from_tile && to_tile) {
            from_tile->setStandingRobot(nullptr);
            to_tile->setStandingRobot(robot);
            robots_on_field_[robot] = to;
        }
    }

    void spawnRobot(Robot *robot, Position pos) {
        Tile *tile = getTile(pos);
        if (tile) {
            tile->setStandingRobot(robot);
            robots_on_field_[robot] = pos;
        }
    }

    void removeRobot(Robot *robot) {
        Position pos = getRobotPosition(robot);
        if (pos.x != -1) {
            Tile *tile = getTile(pos);
            tile->setStandingRobot(nullptr);
            robots_on_field_.erase(robot);
        }
    }


}
