#include "Battle.h"
#include <iostream>
#include <limits>
#include <string>

namespace {
    // Read a line; returns empty string on EOF.
    std::string readLine() {
        std::string s;
        if (!std::getline(std::cin, s)) {
            // restore stream so subsequent prompts don't loop forever
            std::cin.clear();
            return "";
        }
        return s;
    }

    // Read an integer in [min,max], reprompting on bad input.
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

Battle::Battle(Player& player, Monster& monster, const ActCatalog& catalog)
    : player(player), monster(monster), catalog(catalog) {}

void Battle::displayHud() const {
    std::cout << "\n----------------------------------------\n";
    std::cout << " " << monster.getName()
              << " [" << monster.categoryToString() << "]"
              << "  HP: " << monster.getHp() << "/" << monster.getMaxHp()
              << "  Mercy: " << monster.getMercy() << "/" << monster.getMercyGoal()
              << "\n";
    std::cout << " " << player.getName()
              << "  HP: " << player.getHp() << "/" << player.getMaxHp() << "\n";
    std::cout << "----------------------------------------\n";
}

void Battle::monsterTurn() {
    if (!monster.isAlive()) return;
    std::cout << "\n>> " << monster.getName() << " attacks!\n";
    int dmg = monster.attack(player);
    if (dmg == 0) {
        std::cout << "   ... but it MISSED!\n";
    } else {
        std::cout << "   You took " << dmg << " damage. ("
                  << player.getHp() << "/" << player.getMaxHp() << " HP)\n";
    }
}

bool Battle::handleFight() {
    std::cout << "\n>> You attack " << monster.getName() << "!\n";
    int dmg = player.attack(monster);
    if (dmg == 0) {
        std::cout << "   ... but you MISSED!\n";
    } else {
        std::cout << "   You dealt " << dmg << " damage. ("
                  << monster.getHp() << "/" << monster.getMaxHp() << " HP)\n";
    }
    return true;
}

bool Battle::handleAct() {
    const auto& ids = monster.getActIds();
    int maxAllowed = monster.getMaxActActions();
    int n = std::min(static_cast<int>(ids.size()), maxAllowed);

    if (n <= 0) {
        std::cout << "  No ACT actions available for this monster.\n";
        return false;
    }

    std::cout << "\nAvailable actions:\n";
    for (int i = 0; i < n; ++i) {
        std::cout << "  " << (i + 1) << ". " << ids[i] << "\n";
    }
    std::cout << "  0. Back\n";
    std::cout << "Choose action: ";

    int choice = readIntInRange(0, n);
    if (choice == 0) return false;

    const ActAction& a = catalog.getAction(ids[choice - 1]);
    std::cout << "\n* " << a.getText() << "\n";
    int before = monster.getMercy();
    monster.changeMercy(a.getMercyImpact());
    int after = monster.getMercy();
    int delta = after - before;

    if (delta > 0) {
        std::cout << "  Mercy +" << delta
                  << " (" << after << "/" << monster.getMercyGoal() << ")\n";
    } else if (delta < 0) {
        std::cout << "  Mercy " << delta
                  << " (" << after << "/" << monster.getMercyGoal() << ")\n";
    } else {
        std::cout << "  Mercy unchanged (" << after << "/"
                  << monster.getMercyGoal() << ")\n";
    }

    if (monster.canBeSpared()) {
        std::cout << "  *** " << monster.getName()
                  << " seems ready to be spared! ***\n";
    }
    return true;
}

bool Battle::handleItem() {
    Inventory& inv = player.getInventory();
    if (inv.isEmpty()) {
        std::cout << "  Your inventory is empty.\n";
        return false;
    }

    std::cout << "\nInventory:\n";
    inv.display();
    std::cout << "  0. Back\n";
    std::cout << "Use which item? ";

    int choice = readIntInRange(0, inv.size());
    if (choice == 0) return false;

    bool used = inv.useItem(choice - 1, player);
    return used;
}

bool Battle::handleMercy() {
    if (monster.canBeSpared()) {
        std::cout << "\n>> You spare " << monster.getName() << ".\n";
        std::cout << "   The monster bows respectfully and walks away.\n";
        return true;
    } else {
        std::cout << "\n>> " << monster.getName()
                  << " is not ready to be spared yet."
                  << " (Mercy " << monster.getMercy()
                  << "/" << monster.getMercyGoal() << ")\n";
        return false;
    }
}

BattleResult Battle::run() {
    std::cout << "\n========================================\n";
    std::cout << " A wild " << monster.getName()
              << " [" << monster.categoryToString() << "] appears!\n";
    std::cout << "========================================\n";

    while (player.isAlive() && monster.isAlive()) {
        displayHud();
        std::cout << "\nYour turn:\n";
        std::cout << "  1. FIGHT\n";
        std::cout << "  2. ACT\n";
        std::cout << "  3. ITEM\n";
        std::cout << "  4. MERCY\n";
        std::cout << "Choice: ";

        int choice = readIntInRange(1, 4);
        bool turnConsumed = false;

        switch (choice) {
            case 1: turnConsumed = handleFight(); break;
            case 2: turnConsumed = handleAct(); break;
            case 3: turnConsumed = handleItem(); break;
            case 4: {
                if (handleMercy()) {
                    return BattleResult::SPARED;
                }
                turnConsumed = false; // failed mercy doesn't burn the turn
                break;
            }
        }

        // Check monster death after FIGHT
        if (!monster.isAlive()) {
            std::cout << "\n>> " << monster.getName() << " is defeated!\n";
            return BattleResult::KILLED;
        }

        // Monster's turn (only if the player's turn was actually consumed)
        if (turnConsumed) {
            monsterTurn();
            if (!player.isAlive()) {
                std::cout << "\n>> You have fallen in battle...\n";
                return BattleResult::DEFEAT;
            }
        }
    }

    // Safety net (shouldn't reach here)
    if (!player.isAlive()) return BattleResult::DEFEAT;
    return BattleResult::KILLED;
}
