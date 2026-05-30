#ifndef ACTACTION_H
#define ACTACTION_H

#include <string>

// Represents a pre-defined ACT action from the in-code catalog.
// Each action has a unique identifier, a flavor text, and a Mercy delta.
class ActAction {
private:
    std::string id;          // e.g. "JOKE", "INSULT"
    std::string text;        // funny line displayed when executed
    int mercyImpact;         // can be negative (anger) or positive (calm)

public:
    ActAction();
    ActAction(const std::string& id, const std::string& text, int mercyImpact);

    // Getters
    const std::string& getId() const;
    const std::string& getText() const;
    int getMercyImpact() const;

    // Setters
    void setId(const std::string& id);
    void setText(const std::string& text);
    void setMercyImpact(int mercyImpact);
};

#endif // ACTACTION_H
