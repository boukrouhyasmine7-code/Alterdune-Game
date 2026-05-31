#include "Player.h"
#include "Random.h"

Player::Player(const std::string& name, int maxHp, int attack_, int defense)
    : Entity(name, maxHp, attack_, defense),
      inventory(),
      killedCount(0),
      sparedCount(0),
      victories(0) {}

Inventory& Player::getInventory() { return inventory; }
const Inventory& Player::getInventory() const { return inventory; }
int Player::getKilledCount() const { return killedCount; }
int Player::getSparedCount() const { return sparedCount; }
int Player::getVictories() const { return victories; }

void Player::setKilledCount(int k) { killedCount = (k < 0) ? 0 : k; }
void Player::setSparedCount(int s) { sparedCount = (s < 0) ? 0 : s; }
void Player::setVictories(int v)   { victories   = (v < 0) ? 0 : v; }

void Player::incrementKilled()    { ++killedCount; }
void Player::incrementSpared()    { ++sparedCount; }
void Player::incrementVictories() { ++victories; }

int Player::attack(Entity& target) {
    // Same damage formula as monsters (per spec).
    int dmg = Random::range(0, target.getMaxHp());
    target.takeDamage(dmg);
    return dmg;
}
