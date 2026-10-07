#include "Platform.hpp"
#include "Constants.hpp"
#include "Vec2.hpp"
#include <cmath>

using namespace Constants;

// ============================================================
// Platform — Base class (OOP: Inheritance base)
// ============================================================

Platform::Platform(float x, float y, float w, float h)
    : width(w), height(h) {
    position = {x, y};
    syncBounds(w, h);
}

void Platform::update(float dt) { (void)dt; }

void Platform::draw(sf::RenderWindow& window) {
    if (!active) return;
    sf::RectangleShape rect({width, height});
    rect.setPosition({position.x, position.y});
    rect.setFillColor(GameObject::themeSolid);
    window.draw(rect);

    if (height > 4.0f) {
        sf::RectangleShape topEdge({width, 2.0f});
        topEdge.setPosition({position.x, position.y});
        topEdge.setFillColor(GameObject::themeSolidTop);
        window.draw(topEdge);
    }
}

void Platform::reset() { active = true; }

std::vector<AABB> Platform::getSolids() const {
    if (!active) return {};
    return {{position.x, position.y, width, height}};
}

// ============================================================
// CrumblingPlatform (OOP: Inheritance — extends Platform)
// Shakes, then falls when player stands on it
// ============================================================

CrumblingPlatform::CrumblingPlatform(float x, float y, float w, float h, float delay)
    : Platform(x, y, w, h), delay(delay), homePos{x, y} {}

void CrumblingPlatform::onPlayerStand() {
    if (state == State::IDLE) {
        state = State::SHAKING;
        timer = 0;
    }
}

void CrumblingPlatform::update(float dt) {
    switch (state) {
        case State::IDLE:
            break;
        case State::SHAKING:
            timer += dt;
            shakeOffset = Util::randFloat(-2.5f, 2.5f);
            if (timer >= delay) {
                state = State::FALLING;
                timer = 0;
            }
            break;
        case State::FALLING:
            fallVel += COLLAPSE_GRAVITY * dt;
            position.y += fallVel * dt;
            syncBounds(width, height);
            break;
    }
}

void CrumblingPlatform::draw(sf::RenderWindow& window) {
    if (position.y > WINDOW_H + 40) return;

    float ox = (state == State::SHAKING) ? shakeOffset : 0;

    if (state == State::FALLING) {
        // Break into chunks when falling
        int n = std::max(2, static_cast<int>(width / 46));
        float cw = width / n;
        for (int i = 0; i < n; i++) {
            float wob = std::sin(i * 7.3f) * (position.y - homePos.y) * 0.18f;
            sf::RectangleShape chunk({cw - 2, height});
            chunk.setPosition({position.x + i * cw + 1, position.y + wob});
            chunk.setFillColor(GameObject::themeSolid);
            window.draw(chunk);
        }
    } else {
        sf::RectangleShape rect({width, height});
        rect.setPosition({position.x + ox, position.y});
        rect.setFillColor(GameObject::themeSolid);
        window.draw(rect);

        if (height > 4.0f) {
            sf::RectangleShape topEdge({width, 2.0f});
            topEdge.setPosition({position.x + ox, position.y});
            topEdge.setFillColor(GameObject::themeSolidTop);
            window.draw(topEdge);
        }

        // Crack lines to hint it's crumbly
        sf::RectangleShape crack({2, height - 4});
        crack.setFillColor(sf::Color(GameObject::themeSolidTop.r, GameObject::themeSolidTop.g, GameObject::themeSolidTop.b, 180));
        for (int i = 1; i < 3; i++) {
            crack.setPosition({position.x + (width / 3.0f) * i - 1 + ox, position.y + 2});
            window.draw(crack);
        }
    }
}

void CrumblingPlatform::reset() {
    state = State::IDLE;
    timer = 0;
    fallVel = 0;
    shakeOffset = 0;
    position = homePos;
    syncBounds(width, height);
    active = true;
}

std::vector<AABB> CrumblingPlatform::getSolids() const {
    if (state == State::FALLING) return {};
    return {{position.x, position.y, width, height}};
}

// ============================================================
// MovingPlatform — Patrols between two points (OOP: Inheritance)
// ============================================================

MovingPlatform::MovingPlatform(float x, float y, float w, float h,
                               float toX, float toY, float speed,
                               float phase, float pauseTime)
    : Platform(x, y, w, h),
      pointA{x, y}, pointB{toX, toY},
      speed(speed), phase(phase), pauseTime(pauseTime) {
    float dist = (pointB - pointA).length();
    travelTime = (dist > 0.001f) ? dist / speed : 1.0f;
    cycleTime = travelTime * 2 + pauseTime * 2;
    t = phase * cycleTime;
}

Vec2 MovingPlatform::positionAt(float time) const {
    float cycleMod = std::fmod(std::fmod(time, cycleTime) + cycleTime, cycleTime);
    float f;
    if (cycleMod < travelTime) {
        f = cycleMod / travelTime;
    } else if (cycleMod < travelTime + pauseTime) {
        f = 1.0f;
    } else if (cycleMod < travelTime * 2 + pauseTime) {
        f = 1.0f - (cycleMod - travelTime - pauseTime) / travelTime;
    } else {
        f = 0.0f;
    }
    float e = Util::easeInOut(f);
    return {Util::lerp(pointA.x, pointB.x, e), Util::lerp(pointA.y, pointB.y, e)};
}

void MovingPlatform::update(float dt) {
    Vec2 prev = position;
    t += dt;
    Vec2 newPos = positionAt(t);
    position = newPos;
    dx = position.x - prev.x;
    dy = position.y - prev.y;
    syncBounds(width, height);
}

void MovingPlatform::draw(sf::RenderWindow& window) {
    sf::RectangleShape rect({width, height});
    rect.setPosition({position.x, position.y});
    rect.setFillColor(GameObject::themeSolid);
    window.draw(rect);

    if (height > 4.0f) {
        sf::RectangleShape topEdge({width, 2.0f});
        topEdge.setPosition({position.x, position.y});
        topEdge.setFillColor(GameObject::themeSolidTop);
        window.draw(topEdge);
    }

    // Grip dots / motion lines
    sf::CircleShape dot(1.8f);
    dot.setFillColor(GameObject::themeSolidTop);
    for (int i = 0; i < 3; i++) {
        dot.setPosition({position.x + width / 2 - 14 + i * 12, position.y + height / 2 - 1.8f});
        window.draw(dot);
    }
}

void MovingPlatform::reset() {
    t = phase * cycleTime;
    Vec2 p = positionAt(t);
    position = p;
    dx = 0; dy = 0;
    syncBounds(width, height);
    active = true;
}

std::vector<AABB> MovingPlatform::getSolids() const {
    return {{position.x, position.y, width, height}};
}

// ============================================================
// BlinkPlatform — Phases in/out on a timer
// ============================================================

BlinkPlatform::BlinkPlatform(float x, float y, float w, float h,
                             float period, float onFraction, float phase)
    : Platform(x, y, w, h), period(period), onFraction(onFraction), phase(phase) {
    t = phase * period;
}

bool BlinkPlatform::isOn() const {
    return std::fmod(t, period) < period * onFraction;
}

void BlinkPlatform::update(float dt) {
    t += dt;
}

void BlinkPlatform::draw(sf::RenderWindow& window) {
    sf::RectangleShape rect({width, height});
    rect.setPosition({position.x, position.y});

    if (isOn()) {
        rect.setFillColor(GameObject::themeSolid);
        window.draw(rect);

        if (height > 4.0f) {
            sf::RectangleShape topEdge({width, 2.0f});
            topEdge.setPosition({position.x, position.y});
            topEdge.setFillColor(GameObject::themeSolidTop);
            window.draw(topEdge);
        }
    } else {
        rect.setFillColor(sf::Color::Transparent);
        rect.setOutlineColor(sf::Color(GameObject::themeSolid.r, GameObject::themeSolid.g, GameObject::themeSolid.b, 60));
        rect.setOutlineThickness(1.5f);
        window.draw(rect);
    }
}

void BlinkPlatform::reset() {
    t = phase * period;
    active = true;
}

std::vector<AABB> BlinkPlatform::getSolids() const {
    if (!isOn()) return {};
    return {{position.x, position.y, width, height}};
}
