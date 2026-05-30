#ifndef BESTIARY_H
#define BESTIARY_H

#include "Monster.h"
#include <vector>
#include <string>

// Records a defeated monster and how it was defeated.
// Composition: the GameManager owns a Bestiary, the Bestiary owns BestiaryEntry items.
struct BestiaryEntry {
    std::string name;
    MonsterCategory category;
    int maxHp;
    int attack;
    int defense;
    bool spared;   // true = SPARED, false = KILLED
};

class Bestiary {
private:
    std::vector<BestiaryEntry> entries;

public:
    Bestiary() = default;

    void recordDefeat(const Monster& monster, bool spared);
    const std::vector<BestiaryEntry>& getEntries() const;
    bool isEmpty() const;
    int size() const;
    void display() const;
};

#endif // BESTIARY_H
