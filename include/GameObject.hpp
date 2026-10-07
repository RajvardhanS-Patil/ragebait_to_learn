#pragma once
#include "Vec2.hpp"
#include <SFML/Graphics.hpp>
#include <vector>
#include <string>

// ============================================================
// GameObject — Abstract Base Class (OOP: Abstraction, Polymorphism)
// Every entity in the game world derives from this.
// Pure virtual functions enforce the contract.
// ============================================================

class GameObject {
public:
    // Static member to track total instances (OOP: Static Members)
    static int instanceCount;

    // Shared theme colors (OOP: Class-level shared state)
    static sf::Color themeSolid;
    static sf::Color themeSolidTop;
    static sf::Color themeDanger;
    static sf::Color themeAccent;
    static sf::Color themeDoor;
    static sf::Color themeDoorInner;

    GameObject() { ++instanceCount; }
    virtual ~GameObject() { --instanceCount; } // OOP: Virtual Destructor

    // Pure virtual interface — every game object MUST implement these
    virtual void update(float dt) = 0;
    virtual void draw(sf::RenderWindow& window) = 0;
    virtual void reset() = 0;

    // Optional: return solid collision rects (platforms return these)
    virtual std::vector<AABB> getSolids() const { return {}; }

    // Optional: return kill zones (hazards return these)
    virtual std::vector<AABB> getKillZones() const { return {}; }

    // Position and bounds
    Vec2 position{0, 0};
    AABB bounds{0, 0, 0, 0};

protected:
    // Helper to sync bounds with position
    void syncBounds(float w, float h) {
        bounds = {position.x, position.y, w, h};
    }
};
