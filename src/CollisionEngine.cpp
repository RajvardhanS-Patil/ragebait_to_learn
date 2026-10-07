#include "CollisionEngine.hpp"
#include "Constants.hpp"

using namespace Constants;

// ============================================================
// CollisionEngine — Per-axis AABB sweep resolution
// Pattern from all 3 reference repos: resolve X first, then Y
// (OOP: Friend class — has direct access to Player internals)
// ============================================================

void CollisionEngine::resolvePlayerCollisions(Player& player,
                                               const std::vector<AABB>& solids,
                                               float dt) {
    bool wasGrounded = player.grounded;

    // --- X axis ---
    player.position.x += player.vx * dt;
    resolveAxis(player, solids, true);

    // --- Y axis ---
    player.position.y += player.vy * dt;
    player.grounded = false;
    resolveAxis(player, solids, false);

    // Landing effects
    if (player.grounded && !wasGrounded && player.vy > 0) {
        if (player.vy > 350) {
            player.squash = 0.12f;
        }
    }
}

void CollisionEngine::resolveAxis(Player& player, const std::vector<AABB>& solids, bool isXAxis) {
    AABB pBox = player.getHitbox();

    for (const auto& s : solids) {
        if (s.w <= 0 || s.h <= 0) continue;
        if (!pBox.intersects(s)) continue;

        if (isXAxis) {
            if (player.vx > 0) {
                player.position.x = s.x - PLAYER_W;
            } else if (player.vx < 0) {
                player.position.x = s.x + s.w;
            } else {
                // Pushed into solid — resolve to nearest side
                if (pBox.centerX() < s.x + s.w / 2) {
                    player.position.x = s.x - PLAYER_W;
                } else {
                    player.position.x = s.x + s.w;
                }
            }
            player.vx = 0;
        } else {
            if (player.vy > 0) {
                // Landing on top
                player.position.y = s.y - PLAYER_H;
                player.grounded = true;
                player.vy = 0;
            } else if (player.vy < 0) {
                // Hitting ceiling
                player.position.y = s.y + s.h;
                player.vy = 0;
            }
        }

        // Re-compute hitbox after resolution
        pBox = player.getHitbox();
    }
}

bool CollisionEngine::checkPlayerKill(const Player& player,
                                       const std::vector<AABB>& killZones) {
    AABB pBox = player.getHitbox();
    for (const auto& k : killZones) {
        if (k.w <= 0 || k.h <= 0) continue;
        if (pBox.intersects(k)) return true;
    }
    return false;
}

bool CollisionEngine::isStandingOn(const Player& player, const AABB& platform) {
    if (!player.grounded) return false;
    AABB pBox = player.getHitbox();
    return std::abs((pBox.y + pBox.h) - platform.y) < 3.0f &&
           pBox.x + pBox.w > platform.x &&
           pBox.x < platform.x + platform.w;
}

bool CollisionEngine::isOutOfBounds(const Player& player, float worldHeight) {
    return player.position.y > worldHeight + 40;
}
