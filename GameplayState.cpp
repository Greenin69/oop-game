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
/*
        case Key::select:
            Robot *robot = context_->field_->getTile(context_->cursor_->getPosition())->getStandingRobot();
            if (robot && robot->getAffiliation() == Affiliation::player) {
                context_->changeState(std::make_unique<MoveState>(context_, robot));
                return;
            }
            break;
*/
    }
}


void NormalState::draw() {
    context_->io_->output_->drawFieldNormal();
}


// Move State

/*
MoveState::MoveState(GameCycle *context, Robot *robot): GameplayState(context), selected_robot_(robot) {}

void onEnter() {
    available_tiles_ = new std::unordered_set<Tile*>;
    findMoveTiles(available_tiles_, context_->field_->getRobotPosition());
}

void onExit() {
    delete available_tiles_;
}

*/
