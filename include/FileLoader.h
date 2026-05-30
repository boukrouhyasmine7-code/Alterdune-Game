#ifndef FILELOADER_H
#define FILELOADER_H

#include "Item.h"
#include "Monster.h"
#include "ActCatalog.h"
#include <string>
#include <vector>

// Static utility class for loading game data from CSV files.
// Throws std::runtime_error on "file not found"; malformed lines are
// reported and skipped (per spec: choose to ignore the line).
class FileLoader {
public:
    // Load items from a ';'-separated CSV with header:
    //   name;type;value;quantity
    static std::vector<Item> loadItems(const std::string& path);

    // Load monsters from a ';'-separated CSV with header:
    //   category;name;hp;atk;def;mercyGoal;act1;act2;act3;act4
    // The catalog is used to validate ACT identifiers; missing ones are skipped
    // for that monster (with a warning).
    static std::vector<Monster> loadMonsters(const std::string& path,
                                             const ActCatalog& catalog);
};

#endif // FILELOADER_H
