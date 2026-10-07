#include <memory>

class GameCycle;  // contains Field and Cursor


class GameplayState {
protected:
    GameCycle &context_;

public:
    GameplayState(GameCycle &gc): context_(gc) {}
    virtual ~GameplayState() = default;

    virtual void onEnter() {}
    virtual void onExit() {}
    virtual void handleInput(Key key) = 0;
    virtual void draw() = 0;
}


class NormalState: public GameplayState {
public:
    using GameplayState::GameplayState;

    void handleInput(Key key) override;
    void draw() override;
}


class MoveState: public GameplayState {
private:
    Robot *selected_robot_;
    // available_tiles

public:
    MoveState(GameCycle &gc, Robot *robot);

    void onEnter() override;
    void onExit() override;
    void handleInput(Key key) override;
    void draw() override;
}


class AttackState: public GameplayState {
private:
    Robot *selected_robot_;
    // tiles available for attack

public:
    AttackState(GameCycle &gc, Robot *robot);

    void onEnter() override;
    void onExit() override;
    void handleInput(Key key) override;
    void draw() override;
}
