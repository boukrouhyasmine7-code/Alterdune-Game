# ALTERDUNE — Console RPG (C++ OOP project)

A console-based mini RPG written for the *Object-Oriented Programming in C++*
project at ESILV. The player explores a desert world, faces randomly chosen
monsters, and decides whether to **fight** or **spare** them. After 10
victories, one of three endings is revealed (Genocide, Pacifist, Neutral).

## Project structure

```
alterdune/
├── Makefile
├── README.md
├── data/
│   ├── items.csv        # initial inventory
│   └── monsters.csv     # enemy database
├── include/             # all headers
│   ├── ActAction.h
│   ├── ActCatalog.h
│   ├── Battle.h
│   ├── Bestiary.h
│   ├── Entity.h         # abstract base class
│   ├── FileLoader.h
│   ├── GameManager.h
│   ├── Inventory.h
│   ├── Item.h
│   ├── Monster.h        # derived from Entity
│   ├── Player.h         # derived from Entity
│   └── Random.h
└── src/                 # all implementations
    ├── ActAction.cpp
    ├── ActCatalog.cpp
    ├── Battle.cpp
    ├── Bestiary.cpp
    ├── Entity.cpp
    ├── FileLoader.cpp
    ├── GameManager.cpp
    ├── Inventory.cpp
    ├── Item.cpp
    ├── main.cpp
    ├── Monster.cpp
    ├── Player.cpp
    └── Random.cpp
```

## Build & run

Requires a C++17 compiler (g++ >= 7 or clang++ >= 5).

```bash
make
./alterdune
```

By default the program reads `data/items.csv` and `data/monsters.csv`. You can
override either path:

```bash
./alterdune path/to/items.csv path/to/monsters.csv
```

To clean the build:

```bash
make clean
```

## OOP design summary

- **Encapsulation** — every data attribute is `private`, exposed via getters
  and setters. HP and Mercy are clamped in setters / dedicated helpers.
- **Inheritance** — `Entity` is an abstract base class (pure virtual `attack`).
  `Player` and `Monster` derive from it.
- **Polymorphism** — `Monster::getMaxActActions()` returns 2/3/4 depending on
  the monster's category, and `attack()` is overridden in both subclasses.
- **Composition** — `Player` owns an `Inventory` of `Item`s; `GameManager` owns
  a `Bestiary` of defeated monsters and an `ActCatalog` of pre-defined ACT
  actions.

## ACT catalog

The catalog is hard-coded in `ActCatalog.cpp` and contains 11 actions; the
`monsters.csv` file only references them by ID. Three of them have a negative
mercy impact (`INSULT`, `MOCK`, `IGNORE`) — beyond the spec's minimum of 2.

## Combat formula

Per the spec, damage is drawn fresh on every attack:

```
damage = random_int(0, defender.maxHp)
```

A draw of 0 is reported as a miss. HP is clamped to `[0, maxHp]`.

## File handling

`FileLoader` throws on *file not found* (the program prints the error and
exits cleanly). Malformed lines are reported on `stderr` and skipped, so a
single bad row doesn't crash the game.

## End-of-game

The game ends after **10 victories** or if the player drops to 0 HP. The
ending is determined by the kill/spare ratio:

| Killed | Spared | Ending     |
|:------:|:------:|------------|
|  > 0   |   0    | Genocide   |
|   0    |  > 0   | Pacifist   |
|  > 0   |  > 0   | Neutral    |
