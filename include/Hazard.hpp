#pragma once
#include "GameObject.hpp"
#include "Vec2.hpp"
#include <SFML/Graphics.hpp>
#include <vector>
#include <functional>

// ============================================================
// Hazard — Abstract base for all traps (OOP: Abstraction, Pure Virtual)
// Pattern from Ref 1: every trap has update(), solids(), kills(), draw(), reset()
// ============================================================

class Player; // Forward declaration

class Hazard : public GameObject {
public:
    Hazard() = default;
    virtual ~Hazard() = default;

    // Hazards may need access to player position for triggers
    virtual void updateWithPlayer(float dt, const Player& player) { (void)dt; (void)player; }
    void update(float dt) override { (void)dt; }

    // Pure virtual: every hazard must define its kill zones
    std::vector<AABB> getKillZones() const override = 0;
};

// ============================================================
// CollapseFloor — Looks like floor, falls when triggered
// DSA tie-in: Array deletion — removing an element from a sequence
// ============================================================

class CollapseFloor : public Hazard {
public:
    CollapseFloor(AABB rect, AABB triggerZone, float shakeTime = 0.18f, float delay = 0.0f);

    void updateWithPlayer(float dt, const Player& player) override;
    void draw(sf::RenderWindow& window) override;
    void reset() override;
    std::vector<AABB> getSolids() const override;
    std::vector<AABB> getKillZones() const override { return {}; }

private:
    enum class State { IDLE, WAITING, SHAKING, FALLING };
    State state = State::IDLE;
    AABB rect, triggerZone;
    float shakeTime, delay;
    float timer = 0;
    float fallVel = 0;
    float dy = 0;
};

// ============================================================
// PopSpike — Hidden spikes that pop up when triggered
// ============================================================

class PopSpike : public Hazard {
public:
    PopSpike(float x, float y, float w, AABB triggerZone,
             float spikeSize = 26.0f, float delay = 0.0f, bool dirUp = true);

    void updateWithPlayer(float dt, const Player& player) override;
    void draw(sf::RenderWindow& window) override;
    void reset() override;
    std::vector<AABB> getKillZones() const override;

private:
    enum class State { IDLE, POPPING };
    State state = State::IDLE;
    float x, y, w;
    AABB triggerZone;
    float spikeSize;
    float delay;
    bool dirUp;
    float outAmount = 0;    // 0 = hidden, 1 = fully extended
    float timer = 0;
    float popSpeed = 14.0f;
};

// ============================================================
// FallingBlock — Block that falls from ceiling when triggered
// ============================================================

class FallingBlock : public Hazard {
public:
    FallingBlock(AABB rect, AABB triggerZone, float floorY = 480.0f);

    void updateWithPlayer(float dt, const Player& player) override;
    void draw(sf::RenderWindow& window) override;
    void reset() override;
    std::vector<AABB> getSolids() const override;
    std::vector<AABB> getKillZones() const override;

private:
    enum class State { IDLE, SHAKING, FALLING, LANDED };
    State state = State::IDLE;
    AABB homeRect, rect, triggerZone;
    float floorY;
    float timer = 0;
    float fallVel = 0;
    float shakeTime = 0.12f;
};

// ============================================================
// Crusher — Ceiling block that slams down periodically
// ============================================================

class Crusher : public Hazard {
public:
    Crusher(float x, float w, float topY = 0, float floorY = 480,
            float headH = 46, float period = 2.0f, float phase = 0.0f);

    void updateWithPlayer(float dt, const Player& player) override;
    void draw(sf::RenderWindow& window) override;
    void reset() override;
    std::vector<AABB> getSolids() const override;
    std::vector<AABB> getKillZones() const override;

private:
    enum class State { WAITING, SLAM, HOLD, RISE };
    State state = State::WAITING;
    float x, w, topY, floorY, headH;
    float period, phase;
    float currentY;
    float timer = 0;
    float holdTime = 0.32f;
    float slamSpeed = 1500.0f;
    float riseSpeed = 240.0f;
};

// ============================================================
// Saw — Spinning blade that follows a polyline path
// ============================================================

class Saw : public Hazard {
public:
    Saw(std::vector<Vec2> path, float radius = 22.0f, float speed = 130.0f);

    void update(float dt) override;
    void draw(sf::RenderWindow& window) override;
    void reset() override;
    std::vector<AABB> getKillZones() const override;

private:
    std::vector<Vec2> path;
    float radius, speed;
    int segment = 0;
    int direction = 1;
    float fraction = 0;
    float spin = 0;
    float posX, posY;
};

// ============================================================
// StaticSpike — Always-visible spikes (floor or ceiling)
// ============================================================

class StaticSpike : public Hazard {
public:
    StaticSpike(float x, float y, float w, float spikeSize = 26.0f, bool dirUp = true);

    void update(float dt) override { (void)dt; }
    void draw(sf::RenderWindow& window) override;
    void reset() override {}
    std::vector<AABB> getKillZones() const override;

private:
    float x, y, w, spikeSize;
    bool dirUp;
};
