#include "FileLoader.h"
#include <fstream>
#include <sstream>
#include <iostream>
#include <algorithm>
#include <cctype>
#include <stdexcept>

namespace {
    // Trim leading/trailing whitespace.
    std::string trim(const std::string& s) {
        size_t a = s.find_first_not_of(" \t\r\n");
        if (a == std::string::npos) return "";
        size_t b = s.find_last_not_of(" \t\r\n");
        return s.substr(a, b - a + 1);
    }

    // Split a CSV line by ';' and trim each field.
    std::vector<std::string> splitCsv(const std::string& line) {
        std::vector<std::string> out;
        std::stringstream ss(line);
        std::string field;
        while (std::getline(ss, field, ';')) {
            out.push_back(trim(field));
        }
        return out;
    }

    // Robust integer parser: returns false if parsing fails.
    bool tryParseInt(const std::string& s, int& out) {
        if (s.empty()) return false;
        try {
            size_t pos;
            int v = std::stoi(s, &pos);
            // ensure full consumption (allow trailing whitespace already trimmed)
            if (pos != s.size()) return false;
            out = v;
            return true;
        } catch (...) {
            return false;
        }
    }
}

std::vector<Item> FileLoader::loadItems(const std::string& path) {
    std::ifstream file(path);
    if (!file.is_open()) {
        throw std::runtime_error("File not found: " + path);
    }

    std::vector<Item> items;
    std::string line;
    int lineNum = 0;
    bool headerSkipped = false;

    while (std::getline(file, line)) {
        ++lineNum;
        // Skip empty lines and full-line comments
        std::string t = trim(line);
        if (t.empty() || t[0] == '#') continue;

        // Skip the header line (first non-empty line that contains "name")
        if (!headerSkipped) {
            headerSkipped = true;
            std::string lower = t;
            std::transform(lower.begin(), lower.end(), lower.begin(),
                           [](unsigned char c) { return std::tolower(c); });
            if (lower.find("name") != std::string::npos &&
                lower.find("type") != std::string::npos) {
                continue;
            }
            // not actually a header — fall through and parse
        }

        std::vector<std::string> fields = splitCsv(line);
        if (fields.size() < 4) {
            std::cerr << "[items.csv] Malformed line " << lineNum
                      << " (need 4 fields): " << line << "\n";
            continue;
        }

        const std::string& name = fields[0];
        ItemType type = Item::parseType(fields[1]);
        int value = 0, quantity = 0;
        if (!tryParseInt(fields[2], value) ||
            !tryParseInt(fields[3], quantity)) {
            std::cerr << "[items.csv] Malformed line " << lineNum
                      << " (bad numeric value): " << line << "\n";
            continue;
        }
        if (type == ItemType::UNKNOWN) {
            std::cerr << "[items.csv] Unknown item type on line " << lineNum
                      << ": '" << fields[1] << "' (skipped)\n";
            continue;
        }
        if (name.empty()) {
            std::cerr << "[items.csv] Empty item name on line " << lineNum
                      << " (skipped)\n";
            continue;
        }

        items.emplace_back(name, type, value, quantity);
    }

    return items;
}

std::vector<Monster> FileLoader::loadMonsters(const std::string& path,
                                              const ActCatalog& catalog) {
    std::ifstream file(path);
    if (!file.is_open()) {
        throw std::runtime_error("File not found: " + path);
    }

    std::vector<Monster> monsters;
    std::string line;
    int lineNum = 0;
    bool headerSkipped = false;

    while (std::getline(file, line)) {
        ++lineNum;
        std::string t = trim(line);
        if (t.empty() || t[0] == '#') continue;

        if (!headerSkipped) {
            headerSkipped = true;
            std::string lower = t;
            std::transform(lower.begin(), lower.end(), lower.begin(),
                           [](unsigned char c) { return std::tolower(c); });
            if (lower.find("category") != std::string::npos &&
                lower.find("name") != std::string::npos) {
                continue;
            }
        }

        std::vector<std::string> fields = splitCsv(line);
        if (fields.size() < 10) {
            std::cerr << "[monsters.csv] Malformed line " << lineNum
                      << " (need 10 fields): " << line << "\n";
            continue;
        }

        // Parse fields
        MonsterCategory category;
        try {
            category = Monster::parseCategory(fields[0]);
        } catch (const std::exception& e) {
            std::cerr << "[monsters.csv] " << e.what()
                      << " (line " << lineNum << ", skipped)\n";
            continue;
        }

        const std::string& name = fields[1];
        if (name.empty()) {
            std::cerr << "[monsters.csv] Empty monster name on line "
                      << lineNum << " (skipped)\n";
            continue;
        }

        int hp = 0, atk = 0, def = 0, mercyGoal = 100;
        if (!tryParseInt(fields[2], hp) ||
            !tryParseInt(fields[3], atk) ||
            !tryParseInt(fields[4], def) ||
            !tryParseInt(fields[5], mercyGoal)) {
            std::cerr << "[monsters.csv] Bad numeric value on line "
                      << lineNum << " (skipped)\n";
            continue;
        }
        if (hp <= 0 || mercyGoal <= 0) {
            std::cerr << "[monsters.csv] HP and mercyGoal must be positive on line "
                      << lineNum << " (skipped)\n";
            continue;
        }

        // Determine how many ACT IDs we expect for this category
        int expected = 2;
        if (category == MonsterCategory::MINIBOSS) expected = 3;
        else if (category == MonsterCategory::BOSS) expected = 4;

        std::vector<std::string> actIds;
        for (int i = 0; i < expected; ++i) {
            const std::string& aid = fields[6 + i];
            if (aid == "-" || aid.empty()) {
                std::cerr << "[monsters.csv] Monster '" << name
                          << "' missing required act" << (i + 1)
                          << " for category " << Monster::categoryToString(category)
                          << " (line " << lineNum << ", skipped)\n";
                actIds.clear();
                break;
            }
            if (!catalog.hasAction(aid)) {
                std::cerr << "[monsters.csv] Unknown ACT id '" << aid
                          << "' for monster '" << name
                          << "' (line " << lineNum << ", skipped)\n";
                actIds.clear();
                break;
            }
            actIds.push_back(aid);
        }
        if (actIds.empty()) continue;

        monsters.emplace_back(name, category, hp, atk, def, mercyGoal, actIds);
    }

    return monsters;
}
