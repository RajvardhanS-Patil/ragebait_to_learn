#include "Hazard.hpp"
#include "Player.hpp"
#include "Constants.hpp"
#include "Vec2.hpp"
#include <cmath>

using namespace Constants;

// ============================================================
// CollapseFloor — Floor that falls when triggered
// ============================================================

CollapseFloor::CollapseFloor(AABB rect, AABB triggerZone, float shakeTime, float delay)
    : rect(rect), triggerZone(triggerZone), shakeTime(shakeTime), delay(delay) {
    position = {rect.x, rect.y};
}

void CollapseFloor::updateWithPlayer(float dt, const Player& player) {
    AABB playerBox = player.getHitbox();
    switch (state) {
        case State::IDLE:
            if (playerBox.intersects(triggerZone)) {
                state = State::WAITING;
                timer = 0;
            }
            break;
        case State::WAITING:
            timer += dt;
            if (timer >= delay) {
                state = State::SHAKING;
                timer = 0;
            }
            break;
        case State::SHAKING:
            timer += dt;
            if (timer >= shakeTime) {
                state = State::FALLING;
            }
            break;
        case State::FALLING:
            fallVel += COLLAPSE_GRAVITY * dt;
            dy += fallVel * dt;
            break;
    }
}

void CollapseFloor::draw(sf::RenderWindow& window) {
    if (dy > WINDOW_H) return;

    float ox = 0;
    if (state == State::SHAKING) ox = Util::randFloat(-2.5f, 2.5f);

    if (state == State::FALLING) {
        int n = std::max(2, static_cast<int>(rect.w / 46));
        float cw = rect.w / n;
        for (int i = 0; i < n; i++) {
            float wob = std::sin(i * 7.3f) * dy * 0.18f;
            sf::RectangleShape chunk({cw - 2, rect.h});
            chunk.setPosition({rect.x + i * cw + 1, rect.y + dy + wob});
            chunk.setFillColor(GameObject::themeSolid);
            window.draw(chunk);
        }
    } else {
        sf::RectangleShape shape({rect.w, rect.h});
        shape.setPosition({rect.x + ox, rect.y});
        shape.setFillColor(GameObject::themeSolid);
        window.draw(shape);

        if (rect.h > 4.0f) {
            sf::RectangleShape topEdge({rect.w, 2.0f});
            topEdge.setPosition({rect.x + ox, rect.y});
            topEdge.setFillColor(GameObject::themeSolidTop);
            window.draw(topEdge);
        }
    }
}

void CollapseFloor::reset() {
    state = State::IDLE;
    timer = 0;
    fallVel = 0;
    dy = 0;
}

std::vector<AABB> CollapseFloor::getSolids() const {
    if (state == State::FALLING) return {};
    return {rect};
}

// ============================================================
// PopSpike — Spikes that pop out when triggered
// ============================================================

PopSpike::PopSpike(float x, float y, float w, AABB triggerZone,
                   float spikeSize, float delay, bool dirUp)
    : x(x), y(y), w(w), triggerZone(triggerZone),
      spikeSize(spikeSize), delay(delay), dirUp(dirUp) {}

void PopSpike::updateWithPlayer(float dt, const Player& player) {
    AABB playerBox = player.getHitbox();
    switch (state) {
        case State::IDLE:
            if (playerBox.intersects(triggerZone)) {
                state = State::POPPING;
                timer = -delay;
            }
            break;
        case State::POPPING:
            timer += dt;
            if (timer >= 0) {
                outAmount = Util::clamp(outAmount + popSpeed * dt, 0, 1);
            }
            break;
    }
}

void PopSpike::draw(sf::RenderWindow& window) {
    if (outAmount <= 0.01f) return;

    float h = spikeSize * outAmount;
    int n = std::max(2, static_cast<int>(std::round(w / 18)));
    float sw = w / n;

    for (int i = 0; i < n; i++) {
        float bx = x + i * sw;
        sf::ConvexShape spike(3);
        spike.setFillColor(GameObject::themeSolid);
        spike.setOutlineColor(GameObject::themeDanger);
        spike.setOutlineThickness(1.0f);

        if (dirUp) {
            spike.setPoint(0, {bx, y});
            spike.setPoint(1, {bx + sw / 2, y - h});
            spike.setPoint(2, {bx + sw, y});
        } else {
            spike.setPoint(0, {bx, y});
            spike.setPoint(1, {bx + sw / 2, y + h});
            spike.setPoint(2, {bx + sw, y});
        }
        window.draw(spike);
    }
}

void PopSpike::reset() {
    state = State::IDLE;
    outAmount = 0;
    timer = 0;
}

std::vector<AABB> PopSpike::getKillZones() const {
    if (outAmount < 0.45f) return {};
    float h = spikeSize * outAmount - 6;
    if (dirUp) return {{x + 4, y - h, w - 8, h}};
    return {{x + 4, y, w - 8, h}};
}

// ============================================================
// FallingBlock — Block that falls from above when triggered
// ============================================================

FallingBlock::FallingBlock(AABB rect, AABB triggerZone, float floorY)
    : homeRect(rect), rect(rect), triggerZone(triggerZone), floorY(floorY) {
    position = {rect.x, rect.y};
}

void FallingBlock::updateWithPlayer(float dt, const Player& player) {
    AABB playerBox = player.getHitbox();
    switch (state) {
        case State::IDLE:
            if (playerBox.intersects(triggerZone)) {
                state = State::SHAKING;
                timer = 0;
            }
            break;
        case State::SHAKING:
            timer += dt;
            if (timer > shakeTime) state = State::FALLING;
            break;
        case State::FALLING:
            fallVel += FALLBLOCK_GRAVITY * dt;
            rect.y += fallVel * dt;
            if (rect.y + rect.h >= floorY) {
                rect.y = floorY - rect.h;
                state = State::LANDED;
            }
            break;
        case State::LANDED:
            break;
    }
}

void FallingBlock::draw(sf::RenderWindow& window) {
    float ox = (state == State::SHAKING) ? Util::randFloat(-2, 2) : 0;
    sf::RectangleShape shape({rect.w, rect.h});
    shape.setPosition({rect.x + ox, rect.y});
    shape.setFillColor(GameObject::themeSolid);
    window.draw(shape);

    if (rect.h > 4.0f) {
        sf::RectangleShape topEdge({rect.w, 2.0f});
        topEdge.setPosition({rect.x + ox, rect.y});
        topEdge.setFillColor(GameObject::themeSolidTop);
        window.draw(topEdge);
    }

    // Crack lines
    sf::VertexArray crack(sf::PrimitiveType::LineStrip, 3);
    crack[0].position = {rect.x + rect.w * 0.3f + ox, rect.y};
    crack[1].position = {rect.x + rect.w * 0.45f + ox, rect.y + rect.h * 0.5f};
    crack[2].position = {rect.x + rect.w * 0.32f + ox, rect.y + rect.h};
    crack[0].color = GameObject::themeSolidTop;
    crack[1].color = GameObject::themeSolidTop;
    crack[2].color = GameObject::themeSolidTop;
    window.draw(crack);
}

void FallingBlock::reset() {
    state = State::IDLE;
    rect = homeRect;
    timer = 0;
    fallVel = 0;
}

std::vector<AABB> FallingBlock::getSolids() const {
    if (state == State::FALLING) return {};
    return {rect};
}

std::vector<AABB> FallingBlock::getKillZones() const {
    if (state == State::FALLING) {
        return {{rect.x + 3, rect.y + 4, rect.w - 6, rect.h - 4}};
    }
    return {};
}

// ============================================================
// Crusher — Ceiling block that slams down
// ============================================================

Crusher::Crusher(float x, float w, float topY, float floorY,
                 float headH, float period, float phase)
    : x(x), w(w), topY(topY), floorY(floorY),
      headH(headH), period(period), phase(phase) {
    currentY = topY;
}

void Crusher::updateWithPlayer(float dt, const Player& player) {
    (void)player;
    float maxY = floorY - headH;

    switch (state) {
        case State::WAITING:
            timer += dt;
            if (timer >= period) {
                timer = 0;
                state = State::SLAM;
            }
            break;
        case State::SLAM:
            currentY += slamSpeed * dt;
            if (currentY >= maxY) {
                currentY = maxY;
                state = State::HOLD;
                timer = 0;
            }
            break;
        case State::HOLD:
            timer += dt;
            if (timer >= holdTime) state = State::RISE;
            break;
        case State::RISE:
            currentY -= riseSpeed * dt;
            if (currentY <= topY) {
                currentY = topY;
                state = State::WAITING;
                timer = 0;
            }
            break;
    }
}

void Crusher::draw(sf::RenderWindow& window) {
    // Arm (connecting rod)
    sf::RectangleShape arm({18, currentY - topY + 4});
    arm.setPosition({x + w / 2 - 9, topY});
    arm.setFillColor(GameObject::themeSolidTop);
    window.draw(arm);

    // Head
    sf::RectangleShape head({w, headH});
    head.setPosition({x, currentY});
    head.setFillColor(GameObject::themeSolid);
    window.draw(head);

    // Teeth on bottom of head
    int teeth = static_cast<int>(w / 16) + 1;
    for (int i = 0; i < teeth; i++) {
        sf::ConvexShape tooth(3);
        tooth.setFillColor(GameObject::themeDanger);
        tooth.setPoint(0, {x + i * 16.0f, currentY + headH});
        tooth.setPoint(1, {x + i * 16.0f + 8, currentY + headH - 12});
        tooth.setPoint(2, {x + i * 16.0f + 16, currentY + headH});
        window.draw(tooth);
    }
}

void Crusher::reset() {
    currentY = topY;
    state = State::WAITING;
    timer = phase * period;
}

std::vector<AABB> Crusher::getSolids() const {
    return {{x, currentY, w, headH}};
}

std::vector<AABB> Crusher::getKillZones() const {
    if (state == State::SLAM) {
        return {{x + 2, currentY + headH - 14, w - 4, 16}};
    }
    return {};
}

// ============================================================
// Saw — Spinning blade on a polyline path
// ============================================================

Saw::Saw(std::vector<Vec2> path, float radius, float speed)
    : path(std::move(path)), radius(radius), speed(speed) {
    if (!this->path.empty()) {
        posX = this->path[0].x;
        posY = this->path[0].y;
    }
}

void Saw::update(float dt) {
    spin += dt * 9;
    if (path.size() < 2) return;

    int nextSeg = segment + direction;
    if (nextSeg < 0 || nextSeg >= static_cast<int>(path.size())) {
        direction *= -1;
        return;
    }

    Vec2 a = path[segment];
    Vec2 b = path[nextSeg];
    float len = (b - a).length();
    if (len < 0.001f) len = 1.0f;

    fraction += (speed * dt) / len;
    while (fraction >= 1.0f) {
        fraction -= 1.0f;
        segment += direction;
        int next = segment + direction;
        if (next < 0 || next >= static_cast<int>(path.size())) {
            direction *= -1;
        }
    }

    int seg2 = segment;
    int next2 = seg2 + direction;
    if (next2 < 0 || next2 >= static_cast<int>(path.size())) next2 = seg2;

    posX = Util::lerp(path[seg2].x, path[next2].x, fraction);
    posY = Util::lerp(path[seg2].y, path[next2].y, fraction);
}

void Saw::draw(sf::RenderWindow& window) {
    // Draw spinning saw blade
    int teeth = 10;
    sf::ConvexShape blade(teeth * 2);
    for (int i = 0; i < teeth; i++) {
        float a0 = (float(i) / teeth) * 3.14159f * 2 + spin;
        float a1 = ((i + 0.5f) / teeth) * 3.14159f * 2 + spin;
        blade.setPoint(i * 2, {posX + std::cos(a0) * radius, posY + std::sin(a0) * radius});
        blade.setPoint(i * 2 + 1, {posX + std::cos(a1) * radius * 0.74f, posY + std::sin(a1) * radius * 0.74f});
    }
    blade.setFillColor(GameObject::themeSolid);
    blade.setOutlineColor(GameObject::themeDanger);
    blade.setOutlineThickness(1.0f);
    window.draw(blade);

    // Center pin
    sf::CircleShape center(radius * 0.28f);
    center.setOrigin({radius * 0.28f, radius * 0.28f});
    center.setPosition({posX, posY});
    center.setFillColor(GameObject::themeAccent);
    window.draw(center);
}

void Saw::reset() {
    segment = 0;
    direction = 1;
    fraction = 0;
    spin = 0;
    if (!path.empty()) {
        posX = path[0].x;
        posY = path[0].y;
    }
}

std::vector<AABB> Saw::getKillZones() const {
    float killR = radius * 0.66f;
    return {{posX - killR, posY - killR, killR * 2, killR * 2}};
}

// ============================================================
// StaticSpike — Always-visible danger
// ============================================================

StaticSpike::StaticSpike(float x, float y, float w, float spikeSize, bool dirUp)
    : x(x), y(y), w(w), spikeSize(spikeSize), dirUp(dirUp) {}

void StaticSpike::draw(sf::RenderWindow& window) {
    int n = std::max(2, static_cast<int>(std::round(w / 18)));
    float sw = w / n;

    for (int i = 0; i < n; i++) {
        float bx = x + i * sw;
        sf::ConvexShape spike(3);
        spike.setFillColor(GameObject::themeSolid);
        spike.setOutlineColor(GameObject::themeDanger);
        spike.setOutlineThickness(1.0f);

        if (dirUp) {
            spike.setPoint(0, {bx, y});
            spike.setPoint(1, {bx + sw / 2, y - spikeSize});
            spike.setPoint(2, {bx + sw, y});
        } else {
            spike.setPoint(0, {bx, y});
            spike.setPoint(1, {bx + sw / 2, y + spikeSize});
            spike.setPoint(2, {bx + sw, y});
        }
        window.draw(spike);
    }
}

std::vector<AABB> StaticSpike::getKillZones() const {
    if (dirUp) return {{x + 4, y - spikeSize + 8, w - 8, spikeSize - 8}};
    return {{x + 4, y, w - 8, spikeSize - 8}};
}
