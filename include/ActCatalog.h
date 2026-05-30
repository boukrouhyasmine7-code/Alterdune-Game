#ifndef ACTCATALOG_H
#define ACTCATALOG_H

#include "ActAction.h"
#include <map>
#include <string>

// In-code catalog of pre-defined ACT actions.
// Contains at least 8 actions, with at least 2 having a negative mercy impact.
// monsters.csv references actions by ID; the behavior (text + impact) lives here.
class ActCatalog {
private:
    std::map<std::string, ActAction> actions;
    void initialize(); // populates the catalog with the default set

public:
    ActCatalog();

    bool hasAction(const std::string& id) const;
    const ActAction& getAction(const std::string& id) const; // throws if missing
    int size() const;
};

#endif // ACTCATALOG_H
