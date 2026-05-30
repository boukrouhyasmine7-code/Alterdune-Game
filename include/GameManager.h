#ifndef GAMEMANAGER_H
#define GAMEMANAGER_H

#include "Player.h"
#include "Monster.h"
#include "Bestiary.h"
#include "ActCatalog.h"
#include <vector>
#include <memory>
#include <string>

// Top-level controller. Owns the player, the monster pool, the bestiary,
// and the ACT catalog. Drives the main menu loop and triggers battles.
class GameManager {
public:
    static const int VICTORIES_TO_WIN = 10;

private:
    std::unique_ptr<Player> player;
    std::vector<Monster> monsterPool; // templates loaded from monsters.csv
    Bestiary bestiary;
    ActCatalog catalog;
    bool quitRequested;
    bool gameOver;

    // Main-menu actions
    void showBestiary() const;
    void showStats() const;
    void showItems();
    void startRandomBattle();

    // Endings
    void displayEnding() const;

public:
    GameManager();

    // Initialization: prompts for player name, loads CSV files.
    // itemsPath / monstersPath default to "data/items.csv" and "data/monsters.csv".
    // Returns false on a fatal error (file not found, empty pools).
    bool initialize(const std::string& itemsPath = "data/items.csv",
                    const std::string& monstersPath = "data/monsters.csv");

    // Run the main menu loop until quit / game over.
    void run();
};

#endif // GAMEMANAGER_H
