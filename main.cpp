#include "Field.hpp"
#include "Cursor.hpp"
#include "Robot.hpp"
#include "GameCycle.hpp"


int main() {
    Field *level_field = new Field(10, 10);
    Cursor *level_cursor = new Cursor(level_field->getWidth(), level_field->getHeight());

    level_field->getTile(Position{5, 5})->setAPCost(0);

    Robot *player = new Robot(Affiliation::player);
    Robot *enemy1 = new Robot(Affiliation::enemy);
//    Robot *enemy2 = new Robot(Affiliation::enemy, 2);
//    Robot *enemy3 = new Robot(Affiliation::enemy, 3);
//    Robot *enemy4 = new Robot(Affiliation::enemy);
    Robot *ally = new Robot(Affiliation::ally);
    player->recieveDamage(20);
    ally->recieveDamage(50);

    level_field->spawnRobot(player, Position{2, 0});
    level_field->spawnRobot(enemy1, Position{8, 4});
//    level_field->spawnRobot(enemy2, Position{8, 5});
//    level_field->spawnRobot(enemy3, Position{5, 7});
//    level_field->spawnRobot(enemy4, Position{5, 8});
    level_field->spawnRobot(ally, Position{1, 1});

    GameCycle *level = new GameCycle(level_field, level_cursor);

    level->run();

    delete level;


    return 0;
}
