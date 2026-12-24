#include <iostream>
#include "GameCycle.hpp"


GameCycle::GameCycle(Field *field): field_(field) {
    cursor_ = new Cursor(field_->getWidth(), field_->getHeight());
    io_ = new IOCore(field_, cursor_);
    rc_ = new RobotControl(field_);
    current_state_ = new NormalState(this);
    turn_ = 1;
}


GameCycle::~GameCycle() {
    delete cursor_;
    delete io_;
    delete rc_;
    delete current_state_;
}


void GameCycle::changeState(GameplayState *new_state) {
    current_state_->onExit();
    delete current_state_;

    current_state_ = new_state;
    current_state_->onEnter();
}


void GameCycle::changeToSkillState(Skill *skill) {
    switch (skill->getId()) {
        case (SkillId::aoe_hit):
            if (skill->getLevel() != 0) {
                changeState(new AOEHitState(this, skill->getCaster()));
                return;
            }
            break;
        case (SkillId::far_hit):
            if (skill->getLevel() != 0) {
                changeState(new FarHitState(this, skill->getCaster()));
                return;
            }
            break;
        case (SkillId::self_heal):
            if (skill->getLevel() != 0) {
                changeState(new SelfHealState(this, skill->getCaster()));
                return;
            }
            break;
        case (SkillId::teleportation):
            if (skill->getLevel() != 0) {
                changeState(new TeleportationState(this, skill->getCaster()));
                return;
            }
            break;
    }
}


Key GameCycle::readKey() {
    return io_->input_->readKey();
}


void GameCycle::render() {
    current_state_->draw();
}


void GameCycle::run() {
    render();
    io_->output_->updateTurnCounter(turn_);

    bool victory = false;
    bool game_running = true;
    while (game_running) {
        Key pressed_key = readKey();

        switch (pressed_key) {
            case Key::up:
                cursor_->moveCursor(Direction::up);
                break;
            case Key::down:
                cursor_->moveCursor(Direction::down);
                break;
            case Key::left:
                cursor_->moveCursor(Direction::left);
                break;
            case Key::right:
                cursor_->moveCursor(Direction::right);
                break;

            case Key::quit:
                game_running = false;
                break;
            case Key::turn_end:
                changeState(new NormalState(this));
                endTurn();
                break;

            default:
                current_state_->handleInput(pressed_key);
                break;
        }

        render();
        
        if (endLevelConditions(&victory)) {
            game_running = false;

            if (victory) {
                std::cout << "Level cleard\n";
            } else {
                std::cout << "You've lost\n";
            }
        }

    }
}


bool GameCycle::endLevelConditions(bool *victory) {
    std::vector<Affiliation> affs = {Affiliation::player};

    std::vector<Robot*> *robots = field_->getVectorOfRobots(&affs);
    if (robots->empty()) {
        delete robots;
        *victory = false;
        return true;
    }
    delete robots;

    affs[0] = Affiliation::enemy;
    robots = field_->getVectorOfRobots(&affs);
    if (robots->empty()) {
        delete robots;
        *victory = true;
        return true;
    }
    delete robots;

    return false;
}


void GameCycle::endTurn() {
    rc_->makeAllyRobotsMoves();
    rc_->makeEnemyRobotsMoves();

    field_->restoreRobotsAP();
    io_->output_->updateTurnCounter(++turn_);
}
