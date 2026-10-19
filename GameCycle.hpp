#ifndef GAMECYCLE_HOG
#define GAMECYCLE_HOG

#include <memory>

#include "GameplayState.hpp"
#include "RobotControl.hpp"
#include "Field.hpp"
#include "Cursor.hpp"
#include "io/IOCore.hpp"

class GameCycle {
private:
    std::unique_ptr<GameplayState> current_state_;
    int turn_;

public:
    Field *field_;
    Cursor *cursor_;
    IOCore *io_;
    RobotControl *rc_;

    GameCycle(Field *field, Cursor *cursor);
    ~GameCycle();

    void changeState(std::unique_ptr<GameplayState> new_state);
    Key readKey();

    void render();

    void run();

    bool endLevelConditions(bool *victory);
    void endTurn();
};
#endif
