#include "Item.h"
#include <algorithm>
#include <cctype>

namespace {
    std::string toUpper(const std::string& s) {
        std::string r = s;
        std::transform(r.begin(), r.end(), r.begin(),
                       [](unsigned char c) { return std::toupper(c); });
        return r;
    }
}

Item::Item(const std::string& name, ItemType type, int value, int quantity)
    : name(name), type(type), value(value), quantity(quantity) {
    if (this->quantity < 0) this->quantity = 0;
    if (this->value < 0) this->value = 0;
}

const std::string& Item::getName() const { return name; }
ItemType Item::getType() const { return type; }
int Item::getValue() const { return value; }
int Item::getQuantity() const { return quantity; }

void Item::setName(const std::string& n) { name = n; }
void Item::setType(ItemType t) { type = t; }
void Item::setValue(int v) { value = (v < 0) ? 0 : v; }
void Item::setQuantity(int q) { quantity = (q < 0) ? 0 : q; }

void Item::decreaseQuantity() {
    if (quantity > 0) --quantity;
}

std::string Item::description() const {
    switch (type) {
        case ItemType::HEAL:
            return "heals " + std::to_string(value) + " HP";
        default:
            return "unknown effect";
    }
}

std::string Item::typeToString() const {
    switch (type) {
        case ItemType::HEAL: return "HEAL";
        default: return "UNKNOWN";
    }
}

ItemType Item::parseType(const std::string& s) {
    std::string up = toUpper(s);
    // Trim whitespace
    size_t a = up.find_first_not_of(" \t\r\n");
    size_t b = up.find_last_not_of(" \t\r\n");
    if (a == std::string::npos) return ItemType::UNKNOWN;
    up = up.substr(a, b - a + 1);
    if (up == "HEAL") return ItemType::HEAL;
    return ItemType::UNKNOWN;
}
