#ifndef INVENTORY_H
#define INVENTORY_H

#include "Item.h"
#include <vector>
#include <string>

// Composition: the Player owns an Inventory, the Inventory owns Items.
class Inventory {
private:
    std::vector<Item> items;

public:
    Inventory() = default;

    void addItem(const Item& item);                      // adds or stacks if same name
    bool useItem(int index, class Player& player);       // applies effect, decreases qty
    const std::vector<Item>& getItems() const;
    bool isEmpty() const;
    int size() const;
    void display() const;                                // prints the inventory
};

#endif // INVENTORY_H
