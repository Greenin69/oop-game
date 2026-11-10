#ifndef GAMEPLAYSTATE_HOG
#define GAMEPLAYSTATE_HOG

#include "Skill.hpp"
#include "io/IOCore.hpp"

class GameCycle;


class GameplayState {
protected:
    GameCycle *context_;

public:
    GameplayState(GameCycle *context): context_(context) {}
    virtual ~GameplayState() {};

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


class HighlightEnemiesState: public GameplayState {
public:
    using GameplayState::GameplayState;

    void handleInput(Key key) override;
    void draw() override;
};


class HighlightImpassableState: public GameplayState {
public:
    using GameplayState::GameplayState;

    void handleInput(Key key) override;
    void draw() override;
};


class HighlightStatusesState: public GameplayState {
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
    ~MoveState();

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
    ~AttackState();

    void onEnter() override;
    void onExit() override;
    void handleInput(Key key) override;
    void draw() override;
};


class AOEHitState: public GameplayState {
private:
    Robot *selected_robot_;
    AOEHit *skill_;
    int skill_num_;
    std::unordered_set<Position> *available_tiles_;

public:
    AOEHitState(GameCycle *gc, Robot *robot);
    ~AOEHitState();

    void onEnter() override;
    void onExit() override;
    void handleInput(Key key) override;
    void draw() override;
};


class FarHitState: public GameplayState {
private:
    Robot *selected_robot_;
    FarHit *skill_;
    int skill_num_;
    std::unordered_set<Position> *available_tiles_;

public:
    FarHitState(GameCycle *gc, Robot *robot);
    ~FarHitState();

    void onEnter() override;
    void onExit() override;
    void handleInput(Key key) override;
    void draw() override;
};


class SelfHealState: public GameplayState {
private:
    Robot *selected_robot_;
    SelfHeal *skill_;
    int skill_num_;

public:
    SelfHealState(GameCycle *gc, Robot *robot);
    ~SelfHealState();

    void onEnter() override;
    void onExit() override;
    void handleInput(Key key) override;
    void draw() override;
};


class TeleportationState: public GameplayState {
private:
    Robot *selected_robot_;
    Teleportation *skill_;
    int skill_num_;
    std::unordered_set<Position> *available_tiles_;

public:
    TeleportationState(GameCycle *gc, Robot *robot);
    ~TeleportationState();

    void onEnter() override;
    void onExit() override;
    void handleInput(Key key) override;
    void draw() override;
};

#endif
