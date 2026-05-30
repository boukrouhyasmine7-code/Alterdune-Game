#ifndef ENTITY_H
#define ENTITY_H

#include <string>

// Abstract base class for all living entities (Player and Monster).
// Demonstrates inheritance and encapsulation: private attributes are
// accessed through public getters/setters, and derived classes must
// implement attack() (polymorphism via pure virtual function).
class Entity {
private:
    std::string name;
    int hp;
    int maxHp;
    int attack_;   // base attack stat (kept for design completeness)
    int defense;   // base defense stat (kept for design completeness)

public:
    Entity(const std::string& name, int maxHp, int attack_, int defense);
    virtual ~Entity() = default;

    // Getters
    const std::string& getName() const;
    int getHp() const;
    int getMaxHp() const;
    int getAttack() const;
    int getDefense() const;

    // Setters
    void setName(const std::string& name);
    void setHp(int hp);
    void setMaxHp(int maxHp);
    void setAttack(int attack_);
    void setDefense(int defense);

    // Helpers
    bool isAlive() const;
    // Apply incoming damage. HP is clamped to [0, maxHp].
    void takeDamage(int damage);
    // Heal by amount. HP is clamped to [0, maxHp].
    void heal(int amount);

    // Pure virtual: each subclass attacks differently (polymorphism).
    // Returns the damage dealt.
    virtual int attack(Entity& target) = 0;
};

#endif // ENTITY_H
