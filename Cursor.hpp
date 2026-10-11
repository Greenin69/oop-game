#ifndef CURSOR_HOG
#define CURSOR_HOG

#include "Field.hpp"

enum class Direction {
    up,
    down,
    left,
    right,
};


class Cursor {
private:
    int x_;
    int y_;

    int field_width_;
    int field_height_;

public:
    Cursor(int field_width, int field_height, int x = 0, int y = 0);

    Position getPosition();
    void setPosition(Position pos);
    void moveCursor(Direction dir);
};

#endif
