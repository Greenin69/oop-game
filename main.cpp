#include "Field.hpp"
#include "Cursor.hpp"
#include "Robot.hpp"
#include "GameCycle.hpp"


int main() {
    Field *level_field = new Field(10, 10);
    Cursor *level_cursor = new Cursor(level_field->getWidth(), level_field->getHeight());

    level_field->getTile(Position{5, 5})->setAPCost(0);

    Robot *player = new Robot(Affiliation::player);
    Robot *enemy = new Robot(Affiliation::enemy);
    Robot *ally = new Robot(Affiliation::ally);
    ally->recieveDamage(50);

    level_field->spawnRobot(player, Position{2, 4});
    level_field->spawnRobot(enemy, Position{8, 5});
    level_field->spawnRobot(ally, Position{1, 1});

    GameCycle *level = new GameCycle(level_field, level_cursor);

    level->run();

    delete level;
    return 0;
}
