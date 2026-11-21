#include "Field.hpp"
#include "Cursor.hpp"
#include "Robot.hpp"
#include "GameCycle.hpp"


int main() {
    Field *level_field = new Field(20, 15);
    Cursor *level_cursor = new Cursor(level_field->getWidth(), level_field->getHeight());

    for (int x = 5; x < 16; x++) {
        if (x % 5 == 0) {
            for (int y = 5; y < 10; y++) {
                level_field->getTile(Position{x, y})->setAPCost(0);
            }
        }
        else {
            for (int y = 5; y < 10; y++) {
                if (y == 7) continue;
                level_field->getTile(Position{x, y})->setAPCost(4);
                level_field->getTile(Position{x, y})->addStatus(StatusId::slowdown);
                if (y < 7) {
                    level_field->getTile(Position{x, y})->addStatus(StatusId::burn);
                }
                if (y > 7) {
                    level_field->getTile(Position{x, y})->addStatus(StatusId::overload);
                }
            }
        }
        level_field->getTile(Position{x, 7})->setAPCost(0);
    }

    for (int x = 4; x < 17; x++) {
        for (int y = 1; y < 4; y++) {
            level_field->getTile(Position{x, y})->setAPCost(2);
        }
    }

    for (int x = 4; x < 17; x++) {
        for (int y = 11; y < 14; y++) {
            level_field->getTile(Position{x, y})->setAPCost(2);
        }
    }

    for (int x = 1; x < 4; x++) {
        for (int y = 4; y < 11; y++) {
            level_field->getTile(Position{x, y})->setAPCost(2);
        }
    }

    for (int x = 17; x < 20; x++) {
        for (int y = 4; y < 11; y++) {
            level_field->getTile(Position{x, y})->setAPCost(2);
        }
    }

    for (int x = 0; x < 20; x++) {
        level_field->getTile(Position{x, 0})->addStatus(StatusId::overload);
        level_field->getTile(Position{x, 14})->addStatus(StatusId::burn);
    }

    for (int y = 5; y < 10; y++) {
        level_field->getTile(Position{4, y})->addStatus(StatusId::shield);
        level_field->getTile(Position{16, y})->addStatus(StatusId::shield);
    }


    Robot *player = new Robot(Affiliation::player);

    Robot *ally1 = new Robot(Affiliation::ally);
    Robot *ally2 = new Robot(Affiliation::ally);
    Robot *ally3 = new Robot(Affiliation::ally, 2);

    Robot *enemy1 = new Robot(Affiliation::enemy);
    Robot *enemy2 = new Robot(Affiliation::enemy, 2);
    Robot *enemy3 = new Robot(Affiliation::enemy, 2);
    Robot *enemy4 = new Robot(Affiliation::enemy, 3);
    Robot *enemy5 = new Robot(Affiliation::enemy, 4);
//    player->recieveDamage(20);
//    ally->recieveDamage(50);

    level_field->spawnRobot(player, Position{2, 7});

    level_field->spawnRobot(ally1, Position{3, 2});
    level_field->spawnRobot(ally2, Position{3, 12});
    level_field->spawnRobot(ally3, Position{0, 7});

    level_field->spawnRobot(enemy1, Position{5, 4});
    level_field->spawnRobot(enemy2, Position{8, 2});
    level_field->spawnRobot(enemy3, Position{8, 12});
    level_field->spawnRobot(enemy4, Position{18, 3});
    level_field->spawnRobot(enemy5, Position{19, 7});


    GameCycle *level = new GameCycle(level_field, level_cursor);

    level->run();

    delete level;

    delete level_field;
    delete level_cursor;

    delete player;

    delete ally1;
    delete ally2;
    delete ally3;

    delete enemy1;
    delete enemy2;
    delete enemy3;
    delete enemy4;
    delete enemy5;

    return 0;
}
