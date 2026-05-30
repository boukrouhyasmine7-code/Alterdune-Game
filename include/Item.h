#ifndef ITEM_H
#define ITEM_H

#include <string>

// Type of an item. Project requirements only mandate HEAL,
// but the enum leaves room for future extension.
enum class ItemType {
    HEAL,
    UNKNOWN
};

// Represents an inventory item. Encapsulated attributes with
// public getters/setters. Composition: Inventory holds Items.
class Item {
private:
    std::string name;
    ItemType type;
    int value;     // for HEAL: amount of HP restored
    int quantity;  // remaining count

public:
    Item(const std::string& name, ItemType type, int value, int quantity);

    // Getters
    const std::string& getName() const;
    ItemType getType() const;
    int getValue() const;
    int getQuantity() const;

    // Setters
    void setName(const std::string& name);
    void setType(ItemType type);
    void setValue(int value);
    void setQuantity(int quantity);

    // Helpers
    void decreaseQuantity();   // -1 (clamped at 0)
    std::string description() const; // e.g. "heals 15 HP"
    std::string typeToString() const;

    static ItemType parseType(const std::string& s);
};

#endif // ITEM_H
