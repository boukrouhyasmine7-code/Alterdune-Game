#include "Monster.h"
#include "Random.h"
#include <algorithm>
#include <cctype>
#include <stdexcept>

namespace {
    std::string toUpper(const std::string& s) {
        std::string r = s;
        std::transform(r.begin(), r.end(), r.begin(),
                       [](unsigned char c) { return std::toupper(c); });
        // trim
        size_t a = r.find_first_not_of(" \t\r\n");
        size_t b = r.find_last_not_of(" \t\r\n");
        if (a == std::string::npos) return "";
        return r.substr(a, b - a + 1);
    }
}

Monster::Monster(const std::string& name,
                 MonsterCategory category,
                 int maxHp, int attack_, int defense,
                 int mercyGoal,
                 const std::vector<std::string>& actIds)
    : Entity(name, maxHp, attack_, defense),
      category(category),
      mercy(0),
      mercyGoal(mercyGoal),
      actIds(actIds) {}

MonsterCategory Monster::getCategory() const { return category; }
int Monster::getMercy() const { return mercy; }
int Monster::getMercyGoal() const { return mercyGoal; }
const std::vector<std::string>& Monster::getActIds() const { return actIds; }

void Monster::setCategory(MonsterCategory c) { category = c; }
void Monster::setMercy(int m) {
    if (m < 0) m = 0;
    if (m > mercyGoal) m = mercyGoal;
    mercy = m;
}
void Monster::setMercyGoal(int g) { mercyGoal = (g < 1) ? 1 : g; }
void Monster::setActIds(const std::vector<std::string>& ids) { actIds = ids; }

// Polymorphism: the limit depends on the category.
int Monster::getMaxActActions() const {
    switch (category) {
        case MonsterCategory::NORMAL:   return 2;
        case MonsterCategory::MINIBOSS: return 3;
        case MonsterCategory::BOSS:     return 4;
    }
    return 2;
}

bool Monster::canBeSpared() const {
    return mercy >= mercyGoal;
}

void Monster::changeMercy(int delta) {
    setMercy(mercy + delta);
}

std::string Monster::categoryToString() const {
    return categoryToString(category);
}

std::string Monster::categoryToString(MonsterCategory c) {
    switch (c) {
        case MonsterCategory::NORMAL:   return "NORMAL";
        case MonsterCategory::MINIBOSS: return "MINIBOSS";
        case MonsterCategory::BOSS:     return "BOSS";
    }
    return "NORMAL";
}

MonsterCategory Monster::parseCategory(const std::string& s) {
    std::string up = toUpper(s);
    if (up == "NORMAL")   return MonsterCategory::NORMAL;
    if (up == "MINIBOSS") return MonsterCategory::MINIBOSS;
    if (up == "BOSS")     return MonsterCategory::BOSS;
    throw std::runtime_error("Unknown monster category: " + s);
}

int Monster::attack(Entity& target) {
    // Damage rule from spec: random integer in [0, target.maxHp].
    int dmg = Random::range(0, target.getMaxHp());
    target.takeDamage(dmg);
    return dmg;
}
