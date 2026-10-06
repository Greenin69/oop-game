#include <exception>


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

    Robot * getStandingRobot() {
        return standing_robot_;
    }
}


class Field {
private:
    int height_;
    int width_;

    Tile **field_;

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

    Tile * getTile(int x, int y) {
        if (x >= 0 && x < width_ && y >= 0 && y < height_) {
            return &(field_[y][x]);
        }
        return nullptr;
    }
}
