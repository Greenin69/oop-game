#include "OutputSys.hpp"
#include "esc_codes.hpp"


OutputSys::OutputSys(Field *field, Cursor *cursor): field_(field), field_cursor_(cursor)
{
    field_height_ = field_->getHeight();
    field_width_ = field_->getWidth();
    hideCursor();

    for (int i = 0; i < field_height_ + 1; i++) {
        std::cout << '\n';
    }
    saveCursorPosition();
    line_ = 0;
    column_ = 0;
}

OutputSys::~OutputSys() {
    showCursor();
}


void OutputSys::drawFieldNormal() {
    moveCursorUp(field_height_);

    for (int y = 0; y < field_height_; y++) {
        for (int x = 0; x < field_width_; x++) {
            Tile *tile = field_->getTile(x, y);

            char frame = getFrameChar();

            char content = tile->getAPCost() ? '.' : '@';

            std::string fg_color = TC_DEFAULT_FG;
            Robot *tile_robot = tile->getStandingRobot();
            if (tile_robot) {
                content = 'R';
                switch (tile_robot->getAffiliation()) {
                    case player: fg_color = TC_BLUE_FG; break;
                    case enemy: fg_color = TC_RED_FG; break;
                    case ally: fg_color = TC_GREEN_FG; break;
                }
            }

            drawTile(content, frame, fg_color, TC_DEFAULT_BG);
        }
        moveCursorDown();
    }
    restoreCursorPosition();
}

void OutputSys::drawFieldMovement(std::unordered_set<Tile*> *highlighted_tiles) {
    moveCursorUp(field_height_);

    for (int y = 0; y < field_height_; y++) {
        for (int x = 0; x < field_width_; x++) {
            Tile *tile = field_->getTile(x, y);

            char frame = getFrameChar();

            char content = tile->getAPCost() ? '.' : '@';
            if (content == '@') {
                drawTile(content, frame, TC_DEFAULT_FG, TC_DEFAULT_BG);
                continue;
            }

            std::string fg_color = TC_DEFAULT_FG;
            std::string bg_color = TC_DEFAULT_BG;
            if (highlighted_tiles->contains(tile)) {
                 bg_color = TC_BLUE_BG;
            }

            Robot *tile_robot = tile->getStandingRobot();
            if (tile_robot) {
                content = 'R';
                switch (tile_robot->getAffiliation()) {
                    case player:
		        fg_color = TC_BLUE_FG;
			break;
                    case enemy:
		        fg_color = TC_RED_FG;
		        bg_color = TC_DEFAULT_BG;
			break;
                    case ally:
			fg_color = TC_GREEN_FG;
		        bg_color = TC_DEFAULT_BG;
			break;
                }
            }
            drawTile(content, frame, fg_color, bg_color);
        }
        moveCursorDown();
    }
    restoreCursorPosition();
}

void OutputSys::drawFieldAttack(std::unordered_set<Tile*> *highlighted_tiles) {
    moveCursorUp(field_height_);

    for (int y = 0; y < field_height_; y++) {
        for (int x = 0; x < field_width_; x++) {
            Tile *tile = getTile(x, y);

            char frame = getFrameChar();
            char content = tile->getAPCost() ? '.' : '@';

            std::string bg_color = TC_DEFAULT_BG;
            if (highlighted_tiles->contains(tile)) {
                bg_color = TC_RED_BG;
            }

            Robot *tile_robot = tile->getStandingRobot();
            if (tile_robot) {
                content = 'R';
                switch (tile_robot->getAffiliation()) {
                    case player: fg_color = TC_BLUE_FG; break;
                    case enemy: fg_color = TC_RED_FG; break;
                    case ally: fg_color = TC_GREEN_FG; break;
                }
            }
            drawTile(content, frame, fg_color, bg_color);
        }
        moveCursorDown();
    }
    restoreCursorPosition();
}

void OutputSys::drawTile(char content = '.', char o_frame = ' ',
        std::string fg_color = TC_DEFAULT_FG, std::string bg_color = TC_DEFAULT_BG)
{
    char c_frame = o_frame == '[' ? ']' : o_frame;
    std::cout << bg_color << o_frame << fg_color << content << TC_DEFAULT_FG
              << c_frame << TC_DEFAULT_BG;
}

void OutputSys::getFrameChar() {
    if (field_cursor_->getPosition() == Position{x, y}) {
        return '[';
    }
    return ' ';
}

void OutputSys::hideCursor() {
    std::cout << TC_HIDEC;
}

void OutputSys::showCursor() {
    std::cout << TC_SHOWC;
}

void OutputSys::moveCursorUp(int n = 1) {
    for (int i = 0; i < n; i++) {
        std::cout << TC_PREVLN;
        line_++;
    }
}

void OutputSys::moveCursorDown(int n = 1) {
    for (int i = 0; i < n; i++) {
        std::cout << TC_NEXTLN;
        line_--;
    }
}

void OutputSys::moveCursorToColumn(int n) {
    std::cout << TC_COLUMN(n);
    column_ = n;
}

void OutputSys::saveCursorPosition() {
    std::cout << TC_SAVEPOS;
}

void OutputSys::restoreCursorPosition() {
    std::cout << TC_RESTOREPOS;
}
