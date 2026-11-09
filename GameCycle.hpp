#ifndef GAMECYCLE_HOG
#define GAMECYCLE_HOG

#include "Field.hpp"
#include "Cursor.hpp"
#include "io/IOCore.hpp"
#include "GameplayState.hpp"
#include "RobotControl.hpp"


class GameCycle {
private:
    GameplayState *current_state_;
    int turn_;

public:
    Field *field_;
    Cursor *cursor_;
    IOCore *io_;
    RobotControl *rc_;

    GameCycle(Field *field, Cursor *cursor);
    ~GameCycle();

    void changeState(GameplayState *new_state);
    void changeToSkillState(Skill *skill);
    Key readKey();

    void render();

    void run();

    bool endLevelConditions(bool *victory);
    void endTurn();
};
#endif
