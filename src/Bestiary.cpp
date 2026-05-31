#include "Bestiary.h"
#include <iostream>

void Bestiary::recordDefeat(const Monster& monster, bool spared) {
    BestiaryEntry e;
    e.name     = monster.getName();
    e.category = monster.getCategory();
    e.maxHp    = monster.getMaxHp();
    e.attack   = monster.getAttack();
    e.defense  = monster.getDefense();
    e.spared   = spared;
    entries.push_back(e);
}

const std::vector<BestiaryEntry>& Bestiary::getEntries() const { return entries; }
bool Bestiary::isEmpty() const { return entries.empty(); }
int Bestiary::size() const { return static_cast<int>(entries.size()); }

void Bestiary::display() const {
    if (entries.empty()) {
        std::cout << "  (no monsters defeated yet)\n";
        return;
    }
    for (size_t i = 0; i < entries.size(); ++i) {
        const BestiaryEntry& e = entries[i];
        std::cout << "  " << (i + 1) << ". " << e.name
                  << " [" << Monster::categoryToString(e.category) << "]"
                  << " - HP:" << e.maxHp
                  << " ATK:" << e.attack
                  << " DEF:" << e.defense
                  << " - " << (e.spared ? "SPARED" : "KILLED") << "\n";
    }
}
