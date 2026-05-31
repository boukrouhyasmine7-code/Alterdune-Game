#include "ActCatalog.h"
#include <stdexcept>

ActCatalog::ActCatalog() {
    initialize();
}

void ActCatalog::initialize() {
    // 10 actions total; 3 of them DECREASE mercy (>= 2 required by the spec).
    actions["JOKE"]        = ActAction("JOKE",
        "You tell a terrible pun about sand dunes. The monster groans... but smiles a little.",
        +20);
    actions["COMPLIMENT"]  = ActAction("COMPLIMENT",
        "You tell the monster its scales look extra shiny today. It blushes.",
        +25);
    actions["DISCUSS"]     = ActAction("DISCUSS",
        "You start a calm conversation about the weather in the dunes.",
        +15);
    actions["PET"]         = ActAction("PET",
        "You gently pet the monster. It purrs unexpectedly.",
        +30);
    actions["OBSERVE"]     = ActAction("OBSERVE",
        "You observe the monster carefully. It feels seen for the first time in centuries.",
        +10);
    actions["DANCE"]       = ActAction("DANCE",
        "You bust out an improvised dance. The monster cannot help but groove along.",
        +25);
    actions["OFFER_SNACK"] = ActAction("OFFER_SNACK",
        "You offer the monster a tiny snack. It accepts with a satisfied chirp.",
        +20);
    actions["REASON"]      = ActAction("REASON",
        "You try to reason with the monster about the futility of conflict.",
        +15);

    // --- Negative-mercy actions ---
    actions["INSULT"]      = ActAction("INSULT",
        "You insult the monster's mother. It is NOT amused.",
        -25);
    actions["MOCK"]        = ActAction("MOCK",
        "You mock the monster's combat stance. It growls furiously.",
        -20);
    actions["IGNORE"]      = ActAction("IGNORE",
        "You ignore the monster completely. It feels deeply offended.",
        -15);
}

bool ActCatalog::hasAction(const std::string& id) const {
    return actions.find(id) != actions.end();
}

const ActAction& ActCatalog::getAction(const std::string& id) const {
    auto it = actions.find(id);
    if (it == actions.end()) {
        throw std::runtime_error("ACT action not found in catalog: " + id);
    }
    return it->second;
}

int ActCatalog::size() const { return static_cast<int>(actions.size()); }
