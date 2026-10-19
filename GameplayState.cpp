#include "GameplayState.hpp"
#include "GameCycle.hpp"


// Noraml State

void NormalState::handleInput(Key key) {
    switch (key) {
        case Key::up:
            context_->cursor_->moveCursor(Direction::up);
            break;
        case Key::down:
            context_->cursor_->moveCursor(Direction::down);
            break;
        case Key::left:
            context_->cursor_->moveCursor(Direction::left);
            break;
        case Key::right:
            context_->cursor_->moveCursor(Direction::right);
            break;

        case Key::select:
            Robot *robot = context_->field_->getTile(context_->cursor_->getPosition())->getStandingRobot();
            if (robot && robot->getAffiliation() == Affiliation::player) {
                context_->changeState(new MoveState(context_, robot));
                return;
            }
            break;

    }
}


void NormalState::draw() {
    std::unordered_set<Position> *visable_tiles = context_->field_->findAllVisableTiles();

    context_->io_->output_->drawFieldNormal(visable_tiles);
    context_->io_->info_out_->printTileInfo(context_->cursor_->getPosition(), visable_tiles);

    delete visable_tiles;
}



// Move State


MoveState::MoveState(GameCycle *context, Robot *robot): GameplayState(context), selected_robot_(robot) {}


MoveState::~MoveState() {
    if (available_tiles_) {
        delete available_tiles_;
    }
}


void MoveState::onEnter() {
    available_tiles_ = context_->field_->findValidMoves(selected_robot_);
}


void MoveState::onExit() {
    delete available_tiles_;
    available_tiles_ = nullptr;
}


void MoveState::handleInput(Key key) {
    switch (key) {
        case Key::up:
            context_->cursor_->moveCursor(Direction::up);
            break;
        case Key::down:
            context_->cursor_->moveCursor(Direction::down);
            break;
        case Key::left:
            context_->cursor_->moveCursor(Direction::left);
            break;
        case Key::right:
            context_->cursor_->moveCursor(Direction::right);
            break;

        case Key::cancel:
            context_->changeState(new NormalState(context_));
            return;
            break;

        case Key::select:
            Position cursor_pos = context_->cursor_->getPosition();
            if (context_->field_->getTile(cursor_pos)->getStandingRobot() == selected_robot_) {
                context_->changeState(new AttackState(context_, selected_robot_));
                return;
            }
            if (available_tiles_->contains(cursor_pos)) {
                context_->field_->moveRobot(selected_robot_, cursor_pos, (*available_tiles_)[cursor_pos]);
                context_->changeState(new NormalState(context_));
                return;
            }
            break;
    }
}


void MoveState::draw() {
    std::unordered_set<Position> *visable_tiles = context_->field_->findAllVisableTiles();

    context_->io_->output_->drawFieldMovement(available_tiles_, visable_tiles);
    context_->io_->info_out_->printMoveTileInfo(available_tiles_, context_->cursor_->getPosition(), selected_robot_->getAvailableAP(), visable_tiles);

    delete visable_tiles;
}



// Attack state


AttackState::AttackState(GameCycle *context, Robot *robot): GameplayState(context), selected_robot_(robot) {}


AttackState::~AttackState() {
    if (available_tiles_) {
        delete available_tiles_;
    }
}


void AttackState::onEnter() {
    available_tiles_ = context_->field_->findAllTilesInRange(context_->field_->getRobotPosition(selected_robot_), selected_robot_->getAttackRange());
}


void AttackState::onExit() {
    delete available_tiles_;
    available_tiles_ = nullptr;
}


void AttackState::handleInput(Key key) {
    switch (key) {
        case Key::up:
            context_->cursor_->moveCursor(Direction::up);
            break;
        case Key::down:
            context_->cursor_->moveCursor(Direction::down);
            break;
        case Key::left:
            context_->cursor_->moveCursor(Direction::left);
            break;
        case Key::right:
            context_->cursor_->moveCursor(Direction::right);
            break;

        case Key::cancel:
            context_->changeState(new NormalState(context_));
            return;
            break;

        case Key::select:
            Robot *robot = context_->field_->getTile(context_->cursor_->getPosition())->getStandingRobot();
            if (robot && robot->getAffiliation() == Affiliation::enemy) {
                context_->field_->robotAttack(selected_robot_, robot);
                context_->changeState(new NormalState(context_));
                return;
            }
            else if (robot && robot->getAffiliation() == Affiliation::ally) {
                context_->field_->robotHeal(selected_robot_, robot);
                context_->changeState(new NormalState(context_));
                return;
            }
            else if (robot && robot->getAffiliation() == Affiliation::player) {
                context_->changeState(new NormalState(context_));
                return;
            }
            break;
    }
}


void AttackState::draw() {
    std::unordered_set<Position> *visable_tiles = context_->field_->findAllVisableTiles();

    context_->io_->output_->drawFieldAttack(available_tiles_, visable_tiles);
    context_->io_->info_out_->printTileInfo(context_->cursor_->getPosition(), visable_tiles);

    delete visable_tiles;
}

