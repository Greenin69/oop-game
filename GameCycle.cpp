#include "GameCycle.hpp"


GameCycle::GameCycle(Field *field, Cursor *cursor): field_(field), cursor_(cursor) {
    io_ = new IOCore(field_, cursor_);
    current_state_ = std::make_unique<NormalState>(this);
    turn_ = 1;
}

GameCycle::~GameCycle() {
    delete io_;
}

void GameCycle::changeState(std::unique_ptr<GameplayState> new_state) {
    current_state_->onExit();
    current_state_ = std::move(new_state);
    current_state_->onEnter();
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

    bool game_running = true;
    while (game_running) {

        Key pressed_key = readKey();

        switch (pressed_key) {
            case Key::quit:
                game_running = false;
                break;
            case Key::turn_end:
                endTurn();
                break;
            default:
                current_state_->handleInput(pressed_key);
                break;
        }


        render();
    }
}

bool GameCycle::checkEndTurn() {
}

void GameCycle::endTurn() {
    field_->restoreRobotsAP();
    io_->output_->updateTurnCounter(++turn_);
}
