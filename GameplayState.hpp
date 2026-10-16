#ifndef GAMEPLAYSTATE_HOG
#define GAMEPLAYSTATE_HOG

#include <memory>

#include "io/IOCore.hpp"

class GameCycle;  // contains Field and Cursor


class GameplayState {
protected:
    GameCycle *context_;

public:
    GameplayState(GameCycle *context): context_(context) {}
    virtual ~GameplayState() = default;

    virtual void onEnter() {}
    virtual void onExit() {}
    virtual void handleInput(Key key) = 0;
    virtual void draw() = 0;
};


class NormalState: public GameplayState {
public:
    using GameplayState::GameplayState;

    void handleInput(Key key) override;
    void draw() override;
};


class MoveState: public GameplayState {
private:
    Robot *selected_robot_;
    std::unordered_map<Position, int> *available_tiles_;

public:
    MoveState(GameCycle *context, Robot *robot);

    void onEnter() override;
    void onExit() override;
    void handleInput(Key key) override;
    void draw() override;
};

class AttackState: public GameplayState {
private:
    Robot *selected_robot_;
    std::unordered_set<Position> *available_tiles_;

public:
    AttackState(GameCycle *gc, Robot *robot);

    void onEnter() override;
    void onExit() override;
    void handleInput(Key key) override;
    void draw() override;
};

#endif
