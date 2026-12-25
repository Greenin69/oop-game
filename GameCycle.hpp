#ifndef GAMECYCLE_HOG
#define GAMECYCLE_HOG

#include "Field.hpp"
#include "Cursor.hpp"
#include "io/IOCore.hpp"
#include "GameplayState.hpp"
#include "RobotControl.hpp"


enum class LevelResult {
    victory,
    defeat,
    quit
};


class GameCycle {
private:
    GameplayState *current_state_;
    int turn_;

public:
    Field *field_;
    Cursor *cursor_;
    IOCore *io_;
    RobotControl *rc_;

    GameCycle(Field *field);
    ~GameCycle();

    void changeState(GameplayState *new_state);
    void changeToSkillState(Skill *skill);
    Key readKey();

    void render();

    LevelResult run();

    bool endLevelConditions(bool *victory);
    void endTurn();
};
#endif
