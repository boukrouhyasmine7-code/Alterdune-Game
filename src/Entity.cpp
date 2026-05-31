#include "Entity.h"
#include <algorithm>

Entity::Entity(const std::string& name, int maxHp, int attack_, int defense)
    : name(name), hp(maxHp), maxHp(maxHp), attack_(attack_), defense(defense) {}

const std::string& Entity::getName() const { return name; }
int Entity::getHp() const { return hp; }
int Entity::getMaxHp() const { return maxHp; }
int Entity::getAttack() const { return attack_; }
int Entity::getDefense() const { return defense; }

void Entity::setName(const std::string& n) { name = n; }
void Entity::setHp(int h) { hp = std::max(0, std::min(h, maxHp)); }
void Entity::setMaxHp(int m) { maxHp = std::max(1, m); }
void Entity::setAttack(int a) { attack_ = a; }
void Entity::setDefense(int d) { defense = d; }

bool Entity::isAlive() const { return hp > 0; }

void Entity::takeDamage(int damage) {
    if (damage < 0) damage = 0;
    hp -= damage;
    if (hp < 0) hp = 0;
}

void Entity::heal(int amount) {
    if (amount < 0) amount = 0;
    hp += amount;
    if (hp > maxHp) hp = maxHp;
}
