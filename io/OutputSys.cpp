#include <iostream>

#include "OutputSys.hpp"
#include "esc_codes.hpp"


OutputSys::OutputSys(Field *field, Cursor *cursor, bool reserve_lines): field_(field), field_cursor_(cursor)
{
    field_height_ = field_->getHeight();
    field_width_ = field_->getWidth();
    hideCursor();

    if (reserve_lines) {
        for (int i = 0; i < field_height_ + 1; i++) {
            std::cout << '\n';
        }
        saveCursorPosition();
    }
}

OutputSys::~OutputSys() {
    showCursor();
}


void OutputSys::updateTurnCounter(int turn) {
    moveCursorUp(field_height_ + 1);
    eraseAfterCursor();

    std::cout << "Turn: " << turn;

    restoreCursorPosition();
}


void OutputSys::drawFieldNormal() {
    moveCursorUp(field_height_);

    std::unordered_set<Position> *visable_tiles = findAllVisableTiles();

    for (int y = 0; y < field_height_; y++) {
        for (int x = 0; x < field_width_; x++) {
            Tile *tile = field_->getTile(x, y);

            char frame = getFrameChar(Position{x, y});

            if (!visable_tiles->contains(Position{x, y})) {
                if (known_impassable_tiles.contains(Position{x, y})) {
                    drawTile('@', frame, TC_GRAY_FG, TC_DEFAULT_BG);
                    continue;
                }
                drawTile('~', frame, TC_GRAY_FG, TC_DEFAULT_BG);
                continue;
            }

            char content = tile->getAPCost() ? '.' : '@';
            if (content == '@') {
                known_impassable_tiles.insert(Position{x, y});
            }

            std::string fg_color = TC_DEFAULT_FG;
            Robot *tile_robot = tile->getStandingRobot();
            if (tile_robot) {
                content = 'R';
                switch (tile_robot->getAffiliation()) {
                    case Affiliation::player: fg_color = TC_BLUE_FG; break;
                    case Affiliation::enemy: fg_color = TC_RED_FG; break;
                    case Affiliation::ally: fg_color = TC_GREEN_FG; break;
                }
            }

            drawTile(content, frame, fg_color, TC_DEFAULT_BG);
        }
        moveCursorDown(1);
    }
//    restoreCursorPosition();
}

void OutputSys::drawFieldMovement(std::unordered_map<Position, int> *highlighted_tiles) {
    moveCursorUp(field_height_);

    std::unordered_set<Position> *visable_tiles = findAllVisableTiles();

    for (int y = 0; y < field_height_; y++) {
        for (int x = 0; x < field_width_; x++) {
            Tile *tile = field_->getTile(x, y);

            char frame = getFrameChar(Position{x, y});

            if (!visable_tiles->contains(Position{x, y})) {
                if (known_impassable_tiles.contains(Position{x, y})) {
                    drawTile('@', frame, TC_GRAY_FG, TC_DEFAULT_BG);
                    continue;
                }
                drawTile('~', frame, TC_GRAY_FG, TC_DEFAULT_BG);
                continue;
            }

            char content = tile->getAPCost() ? '.' : '@';
            if (content == '@') {
                known_impassable_tiles.insert(Position{x, y});
            }

            std::string fg_color = TC_DEFAULT_FG;
            std::string bg_color = TC_DEFAULT_BG;
            bool selected_tile = false;

            if (highlighted_tiles->contains(Position{x, y})) {
                 bg_color = TC_BLUE_BG;
                 selected_tile = true;
            }

            Robot *tile_robot = tile->getStandingRobot();
            if (tile_robot) {
                content = 'R';
                switch (tile_robot->getAffiliation()) {
                    case Affiliation::player:
                        fg_color = selected_tile ? TC_DEFAULT_FG : TC_BLUE_FG;
                        break;
                    case Affiliation::enemy:
                        bg_color = TC_DEFAULT_BG;
                        fg_color = TC_RED_FG;
                        break;
                    case Affiliation::ally:
                        bg_color = TC_DEFAULT_BG;
                        fg_color = TC_GREEN_FG;
                        break;
                }
            }
            drawTile(content, frame, fg_color, bg_color);
        }
        moveCursorDown(1);
    }
//    restoreCursorPosition();
}

void OutputSys::drawFieldAttack(std::unordered_set<Position> *highlighted_tiles) {
    moveCursorUp(field_height_);

    std::unordered_set<Position> *visable_tiles = findAllVisableTiles();

    for (int y = 0; y < field_height_; y++) {
        for (int x = 0; x < field_width_; x++) {
            Tile *tile = field_->getTile(x, y);

            char frame = getFrameChar(Position{x, y});

            if (!visable_tiles->contains(Position{x, y})) {
                if (known_impassable_tiles.contains(Position{x, y})) {
                    drawTile('@', frame, TC_GRAY_FG, TC_DEFAULT_BG);
                    continue;
                }
                drawTile('~', frame, TC_GRAY_FG, TC_DEFAULT_BG);
                continue;
            }

            char content = tile->getAPCost() ? '.' : '@';
            if (content == '@') {
                known_impassable_tiles.insert(Position{x, y});
            }

            std::string fg_color = TC_DEFAULT_FG;
            std::string bg_color = TC_DEFAULT_BG;
            bool selected_tile = false;

            if (highlighted_tiles->contains(Position{x, y})) {
                 bg_color = TC_RED_BG;
                 selected_tile = true;
            }

            Robot *tile_robot = tile->getStandingRobot();
            if (tile_robot) {
                content = 'R';
                switch (tile_robot->getAffiliation()) {
                    case Affiliation::player:
                        fg_color = TC_BLUE_FG;
                        break;
                    case Affiliation::enemy:
                        fg_color = selected_tile ? TC_DEFAULT_FG : TC_RED_FG;
                        break;
                    case Affiliation::ally:
                        bg_color = selected_tile ? TC_GREEN_BG : TC_DEFAULT_BG;
                        fg_color = selected_tile ? TC_DEFAULT_FG : TC_GREEN_FG;
                        break;
                }
            }
            drawTile(content, frame, fg_color, bg_color);
        }
        moveCursorDown(1);
    }
//    restoreCursorPosition();
}

void OutputSys::drawTile(char content = '.', char o_frame = ' ',
        std::string fg_color = TC_DEFAULT_FG, std::string bg_color = TC_DEFAULT_BG)
{
    char c_frame = o_frame == '[' ? ']' : o_frame;
    std::cout << bg_color << o_frame << fg_color << content << TC_DEFAULT_FG
              << c_frame << TC_DEFAULT_BG;
}

char OutputSys::getFrameChar(Position pos) {
    if (field_cursor_->getPosition() == pos) {
        return '[';
    }
    return ' ';
}

std::unordered_set<Position> * OutputSys::findAllVisableTiles() {
    std::unordered_set<Position> *visable_tiles = new std::unordered_set<Position>;
    std::vector<Robot*> *ally_robots = field_->getAllAllyRobots();

    for (int i = 0; i < ally_robots->size(); i++) {
        Robot *robot = (*ally_robots)[i];
        std::unordered_set<Position> *robot_visable_tiles =
            field_->findAllTilesInRange(field_->getRobotPosition(robot), robot->getVisualRange());
        visable_tiles->merge(*robot_visable_tiles);
        delete robot_visable_tiles;
    }
    return visable_tiles;
}

void OutputSys::hideCursor() {
    std::cout << TC_HIDEC;
}

void OutputSys::showCursor() {
    std::cout << TC_SHOWC;
}

void OutputSys::moveCursorUp(int n) {
    for (int i = 0; i < n; i++) {
        std::cout << TC_PREVLN;
    }
}

void OutputSys::moveCursorDown(int n) {
    for (int i = 0; i < n; i++) {
        std::cout << TC_NEXTLN;
    }
}

void OutputSys::moveCursorToColumn(int n) {
    std::cout << TC_COLUMN(n);
}

void OutputSys::saveCursorPosition() {
    std::cout << TC_SAVEPOS;
}

void OutputSys::restoreCursorPosition() {
    std::cout << TC_RESTOREPOS;
}

void OutputSys::eraseAfterCursor() {
    std::cout << TC_ERRASE_AFTER_CURSOR;
}
