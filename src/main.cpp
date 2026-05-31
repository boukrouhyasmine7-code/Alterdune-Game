#include "GameManager.h"
#include <iostream>
#include <string>

int main(int argc, char* argv[]) {
    // Default paths; can be overridden from the command line.
    std::string itemsPath    = "data/items.csv";
    std::string monstersPath = "data/monsters.csv";

    if (argc >= 2) itemsPath    = argv[1];
    if (argc >= 3) monstersPath = argv[2];

    GameManager game;
    if (!game.initialize(itemsPath, monstersPath)) {
        std::cerr << "\nFailed to initialize the game. Exiting.\n";
        return 1;
    }
    game.run();
    return 0;
}
