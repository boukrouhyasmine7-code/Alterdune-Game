#include "Inventory.h"
#include "Player.h"
#include <iostream>

void Inventory::addItem(const Item& item) {
    // Stack with existing item of same name & type
    for (auto& existing : items) {
        if (existing.getName() == item.getName() &&
            existing.getType() == item.getType()) {
            existing.setQuantity(existing.getQuantity() + item.getQuantity());
            return;
        }
    }
    items.push_back(item);
}

bool Inventory::useItem(int index, Player& player) {
    if (index < 0 || index >= static_cast<int>(items.size())) {
        std::cout << "Invalid item selection.\n";
        return false;
    }
    Item& it = items[index];
    if (it.getQuantity() <= 0) {
        std::cout << "You have no " << it.getName() << " left.\n";
        return false;
    }

    switch (it.getType()) {
        case ItemType::HEAL: {
            int before = player.getHp();
            player.heal(it.getValue());
            int healed = player.getHp() - before;
            std::cout << "You used " << it.getName() << " and recovered "
                      << healed << " HP. (" << player.getHp() << "/"
                      << player.getMaxHp() << ")\n";
            break;
        }
        default:
            std::cout << "This item does nothing.\n";
            return false;
    }

    it.decreaseQuantity();
    return true;
}

const std::vector<Item>& Inventory::getItems() const { return items; }
bool Inventory::isEmpty() const { return items.empty(); }
int Inventory::size() const { return static_cast<int>(items.size()); }

void Inventory::display() const {
    if (items.empty()) {
        std::cout << "  (empty)\n";
        return;
    }
    for (size_t i = 0; i < items.size(); ++i) {
        const Item& it = items[i];
        std::cout << "  " << (i + 1) << ". " << it.getName()
                  << " x" << it.getQuantity()
                  << " [" << it.typeToString() << "] - "
                  << it.description() << "\n";
    }
}
