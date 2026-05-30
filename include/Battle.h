#ifndef BATTLE_H
#define BATTLE_H

#include "Player.h"
#include "Monster.h"
#include "ActCatalog.h"

// Outcome of a battle, used by GameManager to update counters/bestiary.
enum class BattleResult {
    KILLED,    // monster reached 0 HP
    SPARED,    // player used MERCY successfully
    DEFEAT     // player reached 0 HP (game over)
};

// Encapsulates the turn-based combat loop.
// Composition: Battle uses a Player, a Monster, and the ActCatalog.
class Battle {
private:
    Player& player;
    Monster& monster;
    const ActCatalog& catalog;

    void displayHud() const;
    void monsterTurn();

    // Sub-menus for player turn
    bool handleFight();   // returns true if player's turn is consumed
    bool handleAct();
    bool handleItem();
    bool handleMercy();   // returns true if battle should end in SPARE

public:
    Battle(Player& player, Monster& monster, const ActCatalog& catalog);

    // Run the full battle loop. Returns the result.
    BattleResult run();
};

#endif // BATTLE_H
