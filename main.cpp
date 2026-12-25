#include "Game.hpp"


int main() {

    Game<FileLevelGenerator> game(new FileLevelGenerator());
    game.run();

    return 0;
}
