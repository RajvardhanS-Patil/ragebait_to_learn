#pragma once
#include "Vec2.hpp"
#include "Player.hpp"
#include <vector>

// ============================================================
// CollisionEngine — AABB sweep collision resolution
// Pattern from references: resolve X axis first, then Y axis
// (OOP: Friend class of Player for direct physics access)
// ============================================================

class CollisionEngine {
public:
    // Resolve player against a list of solid AABBs
    // Modifies player position and velocity directly (friend access)
    static void resolvePlayerCollisions(Player& player,
                                        const std::vector<AABB>& solids,
                                        float dt);

    // Check if player overlaps any kill zone
    static bool checkPlayerKill(const Player& player,
                                const std::vector<AABB>& killZones);

    // Check if player is standing on a specific platform
    static bool isStandingOn(const Player& player, const AABB& platform);

    // Check if player fell out of the world
    static bool isOutOfBounds(const Player& player, float worldHeight);

private:
    // Resolve along one axis
    static void resolveAxis(Player& player, const std::vector<AABB>& solids, bool isXAxis);
};
