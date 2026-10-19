#ifndef POSITION_HOG
#define POSITION_HOG

#include <string>


struct Position {
    int x;
    int y;

    bool operator== (const Position &other) const {
        return x == other.x && y == other.y;
    }
};

template<>
struct std::hash<Position> {
    std::size_t operator() (const Position &pos) const noexcept {
        std::size_t hx = std::hash<int>{}(pos.x);
        std::size_t hy = std::hash<int>{}(pos.y);
        return hx ^ (hy << 1);
    }
};


#endif
