#ifndef GAMECYCLE_HOG
#define GAMECYCLE_HOG

#include <memory>

#include "Field.hpp"
#include "Cursor.hpp"
#include "io/IOCore.hpp"

class GameCycle {
private:
    std::unique_ptr<GameplayState> current_state_;

public:
    Field *field_;
    Cursor *cursor_;
    IOCore *io_;

    GameCycle();
    ~GameCycle();

    void changeState(std::unique_ptr<GameplayState> new_state);
    Key readKey();

    void run();
    void endTurn();

    bool checkEndTurn();
};
#endif
