#include "GameManager.h"
#include "FileLoader.h"
#include "Battle.h"
#include "Random.h"
#include <iostream>
#include <stdexcept>
#include <string>
#include <limits>

namespace {
    std::string readLine() {
        std::string s;
        if (!std::getline(std::cin, s)) {
            std::cin.clear();
            return "";
        }
        return s;
    }

    int readIntInRange(int min, int max) {
        while (true) {
            std::string line = readLine();
            try {
                size_t pos;
                int v = std::stoi(line, &pos);
                if (v >= min && v <= max) return v;
            } catch (...) {}
            std::cout << "  Please enter a number between " << min
                      << " and " << max << ": ";
        }
    }
}

GameManager::GameManager()
    : player(nullptr),
      quitRequested(false),
      gameOver(false) {}

bool GameManager::initialize(const std::string& itemsPath,
                             const std::string& monstersPath) {
    std::cout << "========================================\n";
    std::cout << "        Welcome to ALTERDUNE\n";
    std::cout << "========================================\n";
    std::cout << "Enter your character's name: ";
    std::string name = readLine();
    if (name.empty()) name = "Hero";

    // Player starting stats: 50 max HP, 10 attack, 5 defense.
    player = std::make_unique<Player>(name, 50, 10, 5);

    // Load items
    try {
        std::vector<Item> items = FileLoader::loadItems(itemsPath);
        for (const auto& it : items) {
            player->getInventory().addItem(it);
        }
    } catch (const std::exception& e) {
        std::cerr << "ERROR loading items: " << e.what() << "\n";
        return false;
    }

    // Load monsters
    try {
        monsterPool = FileLoader::loadMonsters(monstersPath, catalog);
    } catch (const std::exception& e) {
        std::cerr << "ERROR loading monsters: " << e.what() << "\n";
        return false;
    }

    if (monsterPool.empty()) {
        std::cerr << "ERROR: monster pool is empty after loading. "
                  << "Check your monsters.csv.\n";
        return false;
    }

    // Game start summary
    std::cout << "\n--- Game Start ---\n";
    std::cout << "Name: " << player->getName() << "\n";
    std::cout << "HP:   " << player->getHp() << "/" << player->getMaxHp() << "\n";
    std::cout << "Items:\n";
    player->getInventory().display();
    std::cout << "------------------\n";

    return true;
}

void GameManager::showBestiary() const {
    std::cout << "\n--- Bestiary ---\n";
    bestiary.display();
}

void GameManager::showStats() const {
    std::cout << "\n--- Character Statistics ---\n";
    std::cout << "Name:      " << player->getName() << "\n";
    std::cout << "HP:        " << player->getHp()
              << "/" << player->getMaxHp() << "\n";
    std::cout << "Killed:    " << player->getKilledCount() << "\n";
    std::cout << "Spared:    " << player->getSparedCount() << "\n";
    std::cout << "Victories: " << player->getVictories()
              << "/" << VICTORIES_TO_WIN << "\n";
}

void GameManager::showItems() {
    while (true) {
        std::cout << "\n--- Items ---\n";
        Inventory& inv = player->getInventory();
        inv.display();
        if (inv.isEmpty()) return;

        std::cout << "  0. Back\n";
        std::cout << "Use which item? ";
        int choice = readIntInRange(0, inv.size());
        if (choice == 0) return;
        inv.useItem(choice - 1, *player);
    }
}

void GameManager::startRandomBattle() {
    if (monsterPool.empty()) {
        std::cout << "No monsters available.\n";
        return;
    }
    int idx = Random::range(0, static_cast<int>(monsterPool.size()) - 1);
    // Copy the template so each battle has fresh HP/Mercy
    Monster monster = monsterPool[idx];

    Battle battle(*player, monster, catalog);
    BattleResult result = battle.run();

    switch (result) {
        case BattleResult::KILLED:
            player->incrementKilled();
            player->incrementVictories();
            bestiary.recordDefeat(monster, false);
            std::cout << "\n>> Victory! ("
                      << player->getVictories() << "/"
                      << VICTORIES_TO_WIN << ")\n";
            break;
        case BattleResult::SPARED:
            player->incrementSpared();
            player->incrementVictories();
            bestiary.recordDefeat(monster, true);
            std::cout << "\n>> Victory through mercy! ("
                      << player->getVictories() << "/"
                      << VICTORIES_TO_WIN << ")\n";
            break;
        case BattleResult::DEFEAT:
            std::cout << "\n=== GAME OVER ===\n";
            std::cout << "You were defeated by " << monster.getName() << ".\n";
            gameOver = true;
            return;
    }

    if (player->getVictories() >= VICTORIES_TO_WIN) {
        gameOver = true;
        displayEnding();
    }
}

void GameManager::displayEnding() const {
    std::cout << "\n========================================\n";
    std::cout << "       ALTERDUNE - END OF JOURNEY\n";
    std::cout << "========================================\n";
    std::cout << "Killed: " << player->getKilledCount()
              << "  Spared: " << player->getSparedCount() << "\n\n";

    int killed = player->getKilledCount();
    int spared = player->getSparedCount();

    if (killed > 0 && spared == 0) {
        std::cout << "*** GENOCIDE ENDING ***\n";
        std::cout << "You leave behind only silence and dust. "
                  << "The dunes remember every name.\n";
    } else if (spared > 0 && killed == 0) {
        std::cout << "*** PACIFIST ENDING ***\n";
        std::cout << "You walk away with no blood on your hands. "
                  << "The desert sings your name with joy.\n";
    } else {
        std::cout << "*** NEUTRAL ENDING ***\n";
        std::cout << "Some you spared, some you struck down. "
                  << "The dunes shift, indifferent, ever onward.\n";
    }
    std::cout << "========================================\n";
}

void GameManager::run() {
    while (!quitRequested && !gameOver) {
        std::cout << "\n========== ALTERDUNE - Main Menu ==========\n";
        std::cout << "  1. Bestiary\n";
        std::cout << "  2. Start a battle\n";
        std::cout << "  3. Character statistics\n";
        std::cout << "  4. Items\n";
        std::cout << "  5. Quit\n";
        std::cout << "Choice: ";

        int choice = readIntInRange(1, 5);
        switch (choice) {
            case 1: showBestiary();      break;
            case 2: startRandomBattle(); break;
            case 3: showStats();         break;
            case 4: showItems();         break;
            case 5: quitRequested = true; break;
        }
    }

    if (quitRequested && !gameOver) {
        std::cout << "\nThanks for playing ALTERDUNE!\n";
    }
}
