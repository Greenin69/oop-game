#ifndef GAME_HOG
#define GAME_HOG

#include "Field.hpp"
#include "Robot.hpp"
#include "GameCycle.hpp"
#include "LevelGenerators.hpp"

#include <vector>


template <typename LevelGenerator>
class Game {
private:
    LevelGenerator *level_generator_;
    int level_index_ = 0;

    GameCycle *level_ = nullptr;
    Field *level_field_ = nullptr;

    Robot *controlled_robot_;
    std::vector<Robot*> level_robots_;

public:
    Game(LevelGenerator *generator): level_generator_(generator) {
        controlled_robot_ = new Robot(Affiliation::player);
    }
    ~Game() {
        clearLevel();
        delete controlled_robot_;
        delete level_generator_;
    }

    LevelResult run() {
        while (level_generator_->hasLevel(level_index_)) {
            loadLevel();
            LevelResult result = level_->run();

            if (result != LevelResult::victory) return result;

            level_index_++;
            // controlled_robot_->prepareForNextLevel();
        }
        return LevelResult::victory;
    }

private:
    void loadLevel() {
        clearLevel();
        level_ = level_generator_->makeLevel(level_index_, controlled_robot_,
                                             level_field_, level_robots_);
    }

    void clearLevel() {
        delete level_;
        level_ = nullptr;

        delete level_field_;
        level_field_ = nullptr;

        for (Robot *robot : level_robots_) delete robot;
        level_robots_.clear();
    }

};


#endif
