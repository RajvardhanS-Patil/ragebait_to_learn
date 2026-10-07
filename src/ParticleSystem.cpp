#include "ParticleSystem.hpp"
#include "Vec2.hpp"
#include <cmath>

ParticleSystem::ParticleSystem() {}

void ParticleSystem::addParticle(float x, float y, float vx, float vy,
                                  float r, float life, sf::Color color, bool gravity) {
    particles.push_back({x, y, vx, vy, r, life, 0, color, gravity});
}

void ParticleSystem::update(float dt) {
    for (int i = static_cast<int>(particles.size()) - 1; i >= 0; i--) {
        Particle& p = particles[i];
        p.elapsed += dt;
        if (p.elapsed > p.life) {
            particles.erase(particles.begin() + i);
            continue;
        }
        if (p.hasGravity) p.vy += 1300 * dt;
        p.x += p.vx * dt;
        p.y += p.vy * dt;
    }
}

void ParticleSystem::draw(sf::RenderWindow& window) {
    for (const auto& p : particles) {
        float alpha = 1.0f - p.elapsed / p.life;
        sf::Color c = p.color;
        c.a = static_cast<uint8_t>(alpha * 255);

        sf::CircleShape dot(p.radius);
        dot.setOrigin({p.radius, p.radius});
        dot.setPosition({p.x, p.y});
        dot.setFillColor(c);
        window.draw(dot);
    }
}

void ParticleSystem::clear() {
    particles.clear();
}

void ParticleSystem::spawnBlood(float x, float y, sf::Color primary, sf::Color secondary) {
    for (int i = 0; i < 26; i++) {
        float angle = Util::randFloat(-3.14159f, 0);
        float speed = Util::randFloat(120, 420);
        float vx = std::cos(angle) * speed;
        float vy = std::sin(angle) * speed;
        float r = Util::randFloat(2.5f, 6.0f);
        float life = Util::randFloat(0.5f, 1.1f);
        sf::Color color = (Util::randFloat(0, 1) < 0.8f) ? primary : secondary;
        addParticle(x, y, vx, vy, r, life, color, true);
    }
}

void ParticleSystem::spawnDust(float x, float y, int count, sf::Color color) {
    for (int i = 0; i < count; i++) {
        float px = x + Util::randFloat(-10, 10);
        float vx = Util::randFloat(-60, 60);
        float vy = Util::randFloat(-90, -20);
        float r = Util::randFloat(2, 4.5f);
        float life = Util::randFloat(0.25f, 0.5f);
        addParticle(px, y, vx, vy, r, life, color, false);
    }
}

void ParticleSystem::spawnPoof(float x, float y, sf::Color color) {
    for (int i = 0; i < 14; i++) {
        float angle = Util::randFloat(0, 3.14159f * 2);
        float speed = Util::randFloat(40, 160);
        float vx = std::cos(angle) * speed;
        float vy = std::sin(angle) * speed;
        float r = Util::randFloat(3, 7);
        float life = Util::randFloat(0.3f, 0.55f);
        addParticle(x, y, vx, vy, r, life, color, false);
    }
}

void ParticleSystem::spawnWinSparkle(float x, float y) {
    for (int i = 0; i < 20; i++) {
        float angle = Util::randFloat(0, 3.14159f * 2);
        float speed = Util::randFloat(60, 200);
        float vx = std::cos(angle) * speed;
        float vy = std::sin(angle) * speed;
        float r = Util::randFloat(2, 5);
        float life = Util::randFloat(0.4f, 0.8f);
        sf::Color c = sf::Color(
            Util::randInt(200, 255),
            Util::randInt(180, 255),
            Util::randInt(50, 130)
        );
        addParticle(x, y, vx, vy, r, life, c, false);
    }
}

void ParticleSystem::addStain(float x, float y) {
    for (int i = 0; i < 8; i++) {
        stains.push_back({
            x + Util::randFloat(-26, 26),
            y + Util::randFloat(-4, 4),
            Util::randFloat(3, 9)
        });
    }
}

void ParticleSystem::drawStains(sf::RenderWindow& window, sf::Color color) {
    color.a = 140;
    for (const auto& s : stains) {
        sf::CircleShape dot(s.r);
        dot.setOrigin({s.r, s.r});
        dot.setPosition({s.x, s.y});
        dot.setFillColor(color);
        window.draw(dot);
    }
}

void ParticleSystem::clearStains() {
    stains.clear();
}
