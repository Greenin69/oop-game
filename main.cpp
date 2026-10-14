#include "Field.hpp"
#include "Cursor.hpp"
#include "Robot.hpp"
#include "GameCycle.hpp"


int main() {
    Field *level_field = new Field(10, 10);
    Cursor *level_cursor = new Cursor(level_field->getWidth(), level_field->getHeight());

    GameCycle *level = new GameCycle(level_field, level_cursor);

    level->run();

    delete level;
    return 0;
}
