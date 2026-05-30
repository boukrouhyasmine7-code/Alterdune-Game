#ifndef PLAYER_H
#define PLAYER_H

#include "Entity.h"
#include "Inventory.h"

// The player character. Inherits from Entity (inheritance) and
// owns an Inventory (composition). Tracks game-progress counters.
class Player : public Entity {
private:
    Inventory inventory;
    int killedCount;
    int sparedCount;
    int victories;

public:
    Player(const std::string& name, int maxHp, int attack_, int defense);

    // Getters
    Inventory& getInventory();
    const Inventory& getInventory() const;
    int getKilledCount() const;
    int getSparedCount() const;
    int getVictories() const;

    // Setters
    void setKilledCount(int k);
    void setSparedCount(int s);
    void setVictories(int v);

    // Counter helpers
    void incrementKilled();
    void incrementSpared();
    void incrementVictories();

    // Implements Entity::attack — returns damage dealt.
    int attack(Entity& target) override;
};

#endif // PLAYER_H
