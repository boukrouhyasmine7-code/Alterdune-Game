#ifndef MONSTER_H
#define MONSTER_H

#include "Entity.h"
#include <string>
#include <vector>

// Monster category: dictates how many ACT actions are available.
// Used for polymorphism — getMaxActActions() depends on this.
enum class MonsterCategory {
    NORMAL,    // 2 ACT actions
    MINIBOSS,  // 3 ACT actions
    BOSS       // 4 ACT actions
};

// A monster the player can battle. Inherits from Entity.
// Encapsulates the Mercy meter and the list of available ACT IDs.
class Monster : public Entity {
private:
    MonsterCategory category;
    int mercy;                            // current mercy (clamped)
    int mercyGoal;                        // typically 100
    std::vector<std::string> actIds;      // identifiers referencing the ActCatalog

public:
    Monster(const std::string& name,
            MonsterCategory category,
            int maxHp, int attack_, int defense,
            int mercyGoal,
            const std::vector<std::string>& actIds);

    // Getters
    MonsterCategory getCategory() const;
    int getMercy() const;
    int getMercyGoal() const;
    const std::vector<std::string>& getActIds() const;

    // Setters
    void setCategory(MonsterCategory c);
    void setMercy(int m);            // clamped to [0, mercyGoal]
    void setMercyGoal(int g);
    void setActIds(const std::vector<std::string>& ids);

    // Polymorphic: max number of ACT actions allowed for this category.
    // (NORMAL: 2, MINIBOSS: 3, BOSS: 4)
    int getMaxActActions() const;

    // Whether this monster can currently be spared.
    bool canBeSpared() const;

    // Apply a delta to mercy, clamped to [0, mercyGoal].
    void changeMercy(int delta);

    // Pretty category name.
    std::string categoryToString() const;
    static std::string categoryToString(MonsterCategory c);
    static MonsterCategory parseCategory(const std::string& s);

    // Implements Entity::attack — returns damage dealt.
    int attack(Entity& target) override;
};

#endif // MONSTER_H
