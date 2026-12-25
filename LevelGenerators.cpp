#include "LevelGenerators.hpp"


bool FileLevelGenerator::hasLevel(int index) {
    return index >= 0 && index < 2;
}


GameCycle * FileLevelGenerator::makeLevel(int index, Robot *controlled_robot,
                                          Field *&field_ts, std::vector<Robot*> &robots_ts)
{
    field_ts = new Field(20, 15);

    for (int x = 5; x < 16; x++) {
        if (x % 5 == 0) {
            for (int y = 5; y < 10; y++) {
                field_ts->getTile(Position{x, y})->setAPCost(0);
            }
        }
        else {
            for (int y = 5; y < 10; y++) {
                if (y == 7) continue;
                field_ts->getTile(Position{x, y})->setAPCost(4);
                field_ts->getTile(Position{x, y})->addStatus(StatusId::slowdown);
                if (y < 7) {
                    field_ts->getTile(Position{x, y})->addStatus(StatusId::burn);
                }
                if (y > 7) {
                    field_ts->getTile(Position{x, y})->addStatus(StatusId::overload);
                }
            }
        }
        field_ts->getTile(Position{x, 7})->setAPCost(0);
    }

    for (int x = 4; x < 17; x++) {
        for (int y = 1; y < 4; y++) {
            field_ts->getTile(Position{x, y})->setAPCost(2);
        }
    }

    for (int x = 4; x < 17; x++) {
        for (int y = 11; y < 14; y++) {
            field_ts->getTile(Position{x, y})->setAPCost(2);
        }
    }

    for (int x = 1; x < 4; x++) {
        for (int y = 4; y < 11; y++) {
            field_ts->getTile(Position{x, y})->setAPCost(2);
        }
    }

    for (int x = 17; x < 20; x++) {
        for (int y = 4; y < 11; y++) {
            field_ts->getTile(Position{x, y})->setAPCost(2);
        }
    }

    for (int x = 0; x < 20; x++) {
        field_ts->getTile(Position{x, 0})->addStatus(StatusId::overload);
        field_ts->getTile(Position{x, 14})->addStatus(StatusId::burn);
    }

    for (int y = 5; y < 10; y++) {
        field_ts->getTile(Position{4, y})->addStatus(StatusId::shield);
        field_ts->getTile(Position{16, y})->addStatus(StatusId::shield);
    }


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

    field_ts->spawnRobot(controlled_robot, Position{2, 7});

    field_ts->spawnRobot(ally1, Position{3, 2});
    field_ts->spawnRobot(ally2, Position{3, 12});
    field_ts->spawnRobot(ally3, Position{0, 7});
    robots_ts.push_back(ally1);
    robots_ts.push_back(ally2);
    robots_ts.push_back(ally3);

    field_ts->spawnRobot(enemy1, Position{5, 4});
    field_ts->spawnRobot(enemy2, Position{8, 2});
    field_ts->spawnRobot(enemy3, Position{8, 12});
    field_ts->spawnRobot(enemy4, Position{18, 3});
    field_ts->spawnRobot(enemy5, Position{19, 7});
    robots_ts.push_back(enemy1);
    robots_ts.push_back(enemy2);
    robots_ts.push_back(enemy3);
    robots_ts.push_back(enemy4);
    robots_ts.push_back(enemy5);

    return new GameCycle(field_ts);
}

