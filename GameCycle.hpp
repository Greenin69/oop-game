#include <memory>


class GameCycle {
private:
    Field *field_;
    Cursor *cursor_;

    std::unique_ptr<GameplayState> current_state_;

public:
    GameCycle();
    ~GameCycle();

    void run();
    void changeState(std::unique_ptr<GameplayState> new_state);
    void handleInput();
}
