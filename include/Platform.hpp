#pragma once
#include "GameObject.hpp"
#include <SFML/Graphics.hpp>

// ============================================================
// Platform Hierarchy (OOP: Inheritance)
// Base Platform → StaticPlatform, CrumblingPlatform, MovingPlatform, BlinkPlatform
// ============================================================

class Platform : public GameObject {
public:
    Platform(float x, float y, float w, float h);

    void update(float dt) override;
    void draw(sf::RenderWindow& window) override;
    void reset() override;
    std::vector<AABB> getSolids() const override;

protected:
    float width, height;
    bool active = true;     // inactive platforms have no collision
};

// ============================================================
// CrumblingPlatform — shakes then falls when player stands on it
// (OOP: Inheritance from Platform, extends behavior)
// ============================================================

class CrumblingPlatform : public Platform {
public:
    CrumblingPlatform(float x, float y, float w, float h, float delay = 0.35f);

    void update(float dt) override;
    void draw(sf::RenderWindow& window) override;
    void reset() override;
    std::vector<AABB> getSolids() const override;

    // Called by collision engine when player stands on this
    void onPlayerStand();

    enum class State { IDLE, SHAKING, FALLING };
    State getState() const { return state; }

private:
    State state = State::IDLE;
    float timer = 0;
    float fallVel = 0;
    float delay;
    float shakeOffset = 0;
    Vec2 homePos;       // original position for reset
};

// ============================================================
// MovingPlatform — patrols between two points with easing
// (OOP: Inheritance + different behavior)
// ============================================================

class MovingPlatform : public Platform {
public:
    MovingPlatform(float x, float y, float w, float h,
                   float toX, float toY, float speed = 80.0f,
                   float phase = 0.0f, float pauseTime = 0.0f);

    void update(float dt) override;
    void draw(sf::RenderWindow& window) override;
    void reset() override;
    std::vector<AABB> getSolids() const override;

    // How much the platform moved this frame (for carrying the player)
    Vec2 getDelta() const { return {dx, dy}; }

private:
    Vec2 pointA, pointB;
    float speed;
    float phase;
    float pauseTime;
    float travelTime;
    float cycleTime;
    float t;
    float dx = 0, dy = 0;      // frame delta for carrying player

    Vec2 positionAt(float time) const;
};

// ============================================================
// BlinkPlatform — phases in and out on a timer
// ============================================================

class BlinkPlatform : public Platform {
public:
    BlinkPlatform(float x, float y, float w, float h,
                  float period = 1.8f, float onFraction = 0.5f, float phase = 0.0f);

    void update(float dt) override;
    void draw(sf::RenderWindow& window) override;
    void reset() override;
    std::vector<AABB> getSolids() const override;

private:
    float period;
    float onFraction;
    float phase;
    float t;

    bool isOn() const;
};
