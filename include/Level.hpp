#pragma once
#include "Vec2.hpp"
#include "Platform.hpp"
#include "Hazard.hpp"
#include "Door.hpp"
#include <vector>
#include <memory>
#include <string>

// ============================================================
// Level — Contains all objects for a single level
// (OOP: Move Semantics for efficient level transitions)
// (DSA: Each level demonstrates a specific concept)
// ============================================================

struct Level {
    std::string name;
    std::string subtitle;           // Displayed in top HUD bar, not obstructing gameplay!
    std::string dsaConcept;         // The DSA concept this level teaches
    std::string dsaHint;            // Shown after death: how DSA relates
    Vec2 spawnPos;

    // Owned objects (OOP: Smart Pointers for ownership)
    std::vector<AABB> staticSolids;                           // walls, floors
    std::vector<std::unique_ptr<Platform>> platforms;         // dynamic platforms
    std::vector<std::unique_ptr<Hazard>> hazards;             // traps
    std::unique_ptr<RealDoor> door;                           // exit
    std::vector<std::unique_ptr<FakeDoor>> fakeDoors;         // trick doors

    // Decorative text hints (kept minimal and strictly outside action zone)
    struct Note { float x, y; std::string text; float size; };
    std::vector<Note> notes;

    // Move-only (OOP: Move Semantics — levels cannot be copied)
    Level() = default;
    Level(Level&&) = default;
    Level& operator=(Level&&) = default;
    Level(const Level&) = delete;
    Level& operator=(const Level&) = delete;
};

// ============================================================
// LevelManager — Builds and manages levels
// (OOP: Abstraction — hides complex level construction)
// ============================================================

class LevelManager {
public:
    LevelManager();

    Level buildLevel(int index) const;
    int getLevelCount() const { return levelCount; }
    std::string getLevelName(int index) const;
    std::string getDsaConcept(int index) const;

private:
    int levelCount;

    // Handcrafted level builders
    Level buildLevel0() const;  // "JUST WALK"           — Arrays
    Level buildLevel1() const;  // "TRUST ISSUES"        — Stack (LIFO)
    Level buildLevel2() const;  // "THE CHASE"           — Queue (FIFO)
    Level buildLevel3() const;  // "WATCH YOUR STEP"     — Linear Search
    Level buildLevel4() const;  // "CHOOSE WISELY"       — Binary Search
    Level buildLevel5() const;  // "REVERSE LOGIC"       — Two Pointers
    Level buildLevel6() const;  // "LEAP OF FAITH"       — Linked List
    Level buildLevel7() const;  // "DIVIDE & CONQUER"    — Divide & Conquer
    Level buildLevel8() const;  // "THE MAZE"            — Breadth-First Search
    Level buildLevel9() const;  // "RECURSION"           — Backtracking
    Level buildLevel10() const; // "THE GAUNTLET"        — Graph Traversal
    Level buildLevel11() const; // "FINAL EXAM: O(N^2)"  — Big-O Complexity
};
