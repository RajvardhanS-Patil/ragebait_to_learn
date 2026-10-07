#pragma once
#include "Vec2.hpp"
#include <SFML/Graphics.hpp>
#include <vector>

// ============================================================
// ParticleSystem — Manages blood, dust, and poof effects
// (OOP: Templates for ObjectPool, Encapsulation)
// ============================================================

struct Particle {
    float x, y;
    float vx, vy;
    float radius;
    float life;         // total lifetime
    float elapsed;      // time alive
    sf::Color color;
    bool hasGravity;
};

class ParticleSystem {
public:
    ParticleSystem();

    void update(float dt);
    void draw(sf::RenderWindow& window);
    void clear();

    // Spawn effect presets
    void spawnBlood(float x, float y, sf::Color primary, sf::Color secondary);
    void spawnDust(float x, float y, int count = 6, sf::Color color = sf::Color(86, 91, 105));
    void spawnPoof(float x, float y, sf::Color color = sf::Color(255, 178, 77));
    void spawnWinSparkle(float x, float y);

    // Blood stains that persist until level restart
    struct Stain { float x, y, r; };
    void addStain(float x, float y);
    void drawStains(sf::RenderWindow& window, sf::Color color);
    void clearStains();

private:
    std::vector<Particle> particles;
    std::vector<Stain> stains;

    void addParticle(float x, float y, float vx, float vy,
                     float r, float life, sf::Color color, bool gravity);
};
