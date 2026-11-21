#include <iostream>

#include "InfoOutput.hpp"
#include "esc_codes.hpp"


InfoOutput::InfoOutput(Field *field, Cursor *cursor): OutputSys::OutputSys(field, cursor, false) {}


void InfoOutput::printTileInfo(Position pos, std::unordered_set<Position> *visable_tiles) {
    clearInfoScreen();

    moveCursorUp(field_height_);
    moveCursorToColumn(field_width_ * 3 + 1);

    if (!visable_tiles->contains(pos)) {
        std::cout << "Unseen";
        restoreCursorPosition();
        return;
    }

    Tile *tile = field_->getTile(pos);

    if (tile->getStandingRobot()) {
        printRobotInfo(tile->getStandingRobot());
        return;
    }

    std::cout << "Tile";
    takeNextLine();

    int ap_cost = tile->getAPCost();
    if (ap_cost == 0) {
        std::cout << "Impassable";
    }
    else {
        std::cout << "AP cost: " << ap_cost;
    }
    takeNextLine();

    for (size_t i = 0; i < tile->statuses_.size(); i++) {
        switch (tile->statuses_[i].getStatusId()) {
            case StatusId::none:
                break;
            case StatusId::slowdown:
                std::cout << "Status: Slowdown";
                break;
            case StatusId::overload:
                std::cout << "Status: Overload";
                break;
            case StatusId::burn:
                std::cout << "Status: Burn";
                break;
            case StatusId::shield:
                std::cout << "Status: Shield";
                break;
        }

        takeNextLine();
    }

    restoreCursorPosition();
}


void InfoOutput::printRobotInfo(Robot *robot) {
    Affiliation affiliation = robot->getAffiliation();

    switch (affiliation) {
        case Affiliation::player:
            std::cout << "Player robot";
            break;
        case Affiliation::enemy:
            std::cout << "Enemy robot";
            break;
        case Affiliation::ally:
            std::cout << "Ally robot";
            break;
    }
    takeNextLine();
    std::cout << "LVL: " << robot->getLVL();
    takeNextLine();

    if (affiliation == Affiliation::player) {
        std::cout << "EXP: " << robot->getEXP() << "/" << robot->getNextLvlExp();
        takeNextLine();

        std::cout << "SP: " << robot->getSkillPoints();
        takeNextLine();
    }

    std::cout << "AP: " << robot->getAvailableAP() << "/" << robot->getMaxAP();
    takeNextLine();

    std::cout << "HP: " << robot->getCurrentHP() << "/" << robot->getMaxHP();
    takeNextLine();

    std::cout << "Damage: " << robot->getDamage();
    takeNextLine();

//    std::cout << "Attack Range: " << robot->getAttackRange();
//    takeNextLine();

    std::cout << "Visual Range: " << robot->getVisualRange();
    takeNextLine();

    takeNextLine();
    for (auto it = robot->statuses_.begin(); it != robot->statuses_.end(); it++) {
        if (*it) {
            printStatusInfo(*it);
            takeNextLine();
        }
    }

    restoreCursorPosition();
}


void InfoOutput::printStatusInfo(Status *status) {
    switch (status->getId()) {
        case StatusId::slowdown:
            std::cout << "Slowdown: " << status->getDuration() << " turns";
            break;
        case StatusId::overload:
            std::cout << "Overload";
            break;
        case StatusId::burn: {
            Burn *burn = static_cast<Burn*>(status);
            std::cout << "Burn: " << burn->getDuration() << " turns (" << burn->getDamage() << " damage)";
            break;
        }
        case StatusId::shield: {
            Shield *shield = static_cast<Shield*>(status);
            std::cout << "Shield: " << shield->getHP() << " hp";
            break;
        }
    }
}


void InfoOutput::printMoveTileInfo(std::unordered_map<Position, int> *highlighted_tiles, Position pos, int robot_ap, std::unordered_set<Position> *visable_tiles) {
    clearInfoScreen();

    moveCursorUp(field_height_);
    moveCursorToColumn(field_width_ * 3 + 1);

    if (!visable_tiles->contains(pos)) {
        std::cout << "Unseen";
        restoreCursorPosition();
        return;
    }

    Tile *tile = field_->getTile(pos);

    if (tile->getStandingRobot()) {
        printRobotInfo(tile->getStandingRobot());
        return;
    }

    std::cout << "Tile";
    takeNextLine();

    int ap_cost = tile->getAPCost();
    if (ap_cost == 0) {
        std::cout << "Impassable";
    }
    else if (highlighted_tiles->contains(pos)) {
        int move_cost = (*highlighted_tiles)[pos];
        int remainded_ap = robot_ap - move_cost;

        if (remainded_ap <= 0) {
            std::cout << "AP: " << robot_ap << " -> " << TC_RED_FG << remainded_ap << TC_DEFAULT_FG;
        }
        else {
            std::cout << "AP: " << robot_ap << " -> " << TC_YELLOW_FG << robot_ap - move_cost
                      << TC_DEFAULT_FG;
        }
    }
    else {
        std::cout << "AP cost: " << ap_cost;
    }
    takeNextLine();

    for (size_t i = 0; i < tile->statuses_.size(); i++) {
        switch (tile->statuses_[i].getStatusId()) {
            case StatusId::none:
                break;
            case StatusId::slowdown:
                std::cout << "Status: Slowdown";
                break;
            case StatusId::overload:
                std::cout << "Status: Overload";
                break;
            case StatusId::burn:
                std::cout << "Status: Burn";
                break;
            case StatusId::shield:
                std::cout << "Status: Shield";
                break;
        }

        takeNextLine();
    }

    restoreCursorPosition();
}


void InfoOutput::clearInfoScreen() {
    moveCursorUp(field_height_);
    moveCursorToColumn(field_width_ * 3 + 1);

    for (int i = 0; i < field_height_; i++) {
        eraseAfterCursor();
        takeNextLine();
    }

    restoreCursorPosition();
}


void InfoOutput::takeNextLine() {
    moveCursorDown(1);
    moveCursorToColumn(field_width_ * 3 + 1);
}
