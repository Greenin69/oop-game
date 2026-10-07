enum class Direction {
    up;
    down;
    left;
    right;
};


class Cursor {
private:
    int x_;
    int y_;

    int field_width_;
    int field_height_;

public:
    Cursor(int field_width, int field_height, int x = 0, int y = 0):
        field_width_(field_width), field_height_(field_height), x_(x), y_(y)
    {
        if (x_ < 0) x_ = 0;
        if (x_ >= field_width_) x_ = field_width_ - 1;
        if (y_ < 0) y_ = 0;
        if (y_ >= field_height_) y_ = field_height_ - 1;
    }

    Position getPosition() {
        return Position{x_, y_};
    }

    void setPosition(Position pos) {
        if (pos.x < 0) pos.x = 0;
        if (pos.x >= field_width_) pos.x = field_width_ - 1;
        if (pos.y < 0) pos.y = 0;
        if (pos.y >= field_height_) pos.y = field_height_ - 1;

        x_ = pos.x;
        y_ = pos.y;
    }

    void moveCursor(Direction dir) {
        switch (dir) {
            case up:
                if (y_ - 1 >= 0) y_ -= 1;
                break;
            case down:
                if (y_ + 1 < field_height_) y_ += 1;
                break;
            case left:
                if (x_ - 1 >= 0) x_ -= 1;
                break;
            case right:
                if (x_ + 1 < field_width_) x_ += 1;
                break;
        }
    }


}
