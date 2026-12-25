#ifndef LEVEL_GENERATORS_HOG
#define LEVEL_GENERATORS_HOG

#include "Field.hpp"
#include "Robot.hpp"
#include "GameCycle.hpp"

#include <vector>


class FileLevelGenerator {
public:
    bool hasLevel(int index);
    GameCycle * makeLevel(int index, Robot *controlled_robot,
                          Field *&field_ts, std::vector<Robot*> &robots_ts);
};


template <int LevelCount>
class RandomLevelGenerator {
public:
    bool hasLevel(int index);
    GameCycle * makeLevel(int index, Robot *controlled_robot,
                          Field *&field_ts, std::vector<Robot*> &robots_ts);
};


class EndlessLevelGenerator {
public:
    bool hasLevel(int index);
    GameCycle * makeLevel(int index, Robot *controlled_robot,
                          Field *&field_ts, std::vector<Robot*> &robots_ts);
};

#endif
