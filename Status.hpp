#ifndef STATUS_HOG
#define STATUS_HOG

class Robot;

#include "Robot.hpp"


enum class StatusId {
    none,
    slowdown,
    overload,
    burn,
    shield
};


class Status {
public:
    virtual ~Status() {};

    virtual StatusId getId() const = 0;
    virtual void apply(Robot *target) = 0;
    virtual void remove() = 0;

    virtual int getDuration() = 0;
    virtual void decreaseDuration(int n) = 0;
    virtual void increaseDuration(int n) = 0;

    virtual void endTurnAction() = 0;
};


class Slowdown: public Status {
private:
    const StatusId id_;
    Robot *owner_;

    int duration_;

public:
    Slowdown();
    StatusId getId() const override;

    void apply(Robot *target) override;
    void remove() override;

    int getDuration() override;
    void decreaseDuration(int n) override;
    void increaseDuration(int n) override;

    void endTurnAction() override;
};


class Overload: public Status {
private:
    const StatusId id_;
    Robot *owner_;

public:
    Overload();
    StatusId getId() const override;

    void apply(Robot *target) override;
    void remove() override;

#pragma GCC diagnostic push
#pragma GCC diagnostic ignored "-Wreturn-type"
    int getDuration() override {}
#pragma GCC diagnostic pop
    void decreaseDuration([[maybe_unused]] int n) override {}
    void increaseDuration([[maybe_unused]] int n) override {}

    void endTurnAction() override {}
};


class Burn: public Status {
private:
    const StatusId id_;
    Robot *owner_;

    int duration_;
    int damage_;

public:
    Burn(int duration);
    StatusId getId() const override;

    void apply(Robot *target) override;
    void remove() override;

    int getDuration() override;
    void decreaseDuration(int n) override;
    void increaseDuration(int n) override;

    void endTurnAction() override;

    int getDamage();
};


class Shield: public Status {
private:
    const StatusId id_;
    Robot *owner_;

    int hp_;

public:
    Shield(int hp);
    StatusId getId() const override;

    void apply(Robot *target) override;
    void remove() override;

#pragma GCC diagnostic push
#pragma GCC diagnostic ignored "-Wreturn-type"
    int getDuration() override {}
#pragma GCC diagnostic pop
    void decreaseDuration([[maybe_unused]] int n) override {}
    void increaseDuration([[maybe_unused]] int n) override {}

    void endTurnAction() override {}

    int getHP();
    void decreaseHP(int n);
    void increaseHP(int n);
};

#endif
