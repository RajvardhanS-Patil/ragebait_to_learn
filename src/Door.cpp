#include "Door.hpp"
#include "Player.hpp"
#include "Vec2.hpp"
#include <cmath>

// ============================================================
// DoorBase — Shared door rendering (OOP: Base class)
// ============================================================

DoorBase::DoorBase(float x, float y, float w, float h) : w(w), h(h) {
    position = {x, y};
    bounds = {x, y, w, h};
}

void DoorBase::drawDoorShape(sf::RenderWindow& window, float dx, float dy,
                              float dw, float dh, sf::Color color) {
    // Outer arch frame (Level Devil golden arch)
    sf::RectangleShape outerFrame({dw, dh - 12.0f});
    outerFrame.setPosition({dx, dy + 12.0f});
    outerFrame.setFillColor(color);
    window.draw(outerFrame);

    sf::CircleShape archCap(dw * 0.5f);
    archCap.setPosition({dx, dy});
    archCap.setFillColor(color);
    window.draw(archCap);

    // Inner dark portal threshold
    float innerMargin = 5.0f;
    float innerW = dw - innerMargin * 2.0f;
    float innerH = dh - innerMargin - 10.0f;
    sf::RectangleShape innerDoor({innerW, innerH});
    innerDoor.setPosition({dx + innerMargin, dy + innerMargin + 10.0f});
    innerDoor.setFillColor(GameObject::themeDoorInner);
    window.draw(innerDoor);

    sf::CircleShape innerArch(innerW * 0.5f);
    innerArch.setPosition({dx + innerMargin, dy + innerMargin});
    innerArch.setFillColor(GameObject::themeDoorInner);
    window.draw(innerArch);

    // Golden door knob / portal core
    sf::CircleShape knob(3.5f);
    knob.setOrigin({3.5f, 3.5f});
    knob.setPosition({dx + dw - 9.0f, dy + dh * 0.55f});
    knob.setFillColor(color);
    window.draw(knob);
}

// ============================================================
// RealDoor — Flee-and-settle door (OOP: Polymorphism)
// DSA: Queue — door visits positions in FIFO order
// ============================================================

RealDoor::RealDoor(std::vector<Vec2> positions, float fleeDist)
    : DoorBase(positions[0].x, positions[0].y), positions(std::move(positions)), fleeDist(fleeDist) {}

void RealDoor::updateWithPlayer(float dt, const Player& player) {
    poofTimer = std::max(0.0f, poofTimer - dt);

    if (currentIndex < static_cast<int>(positions.size()) - 1) {
        Vec2 pCenter = player.getCenter();
        Vec2 dCenter = {position.x + w / 2, position.y + h / 2};
        float dist = (pCenter - dCenter).length();

        if (dist < fleeDist) {
            currentIndex++;
            position = positions[currentIndex];
            bounds = {position.x, position.y, w, h};
            poofTimer = 0.25f;
        }
    }
}

void RealDoor::draw(sf::RenderWindow& window) {
    float scale = poofTimer > 0 ? 1.0f + poofTimer * 1.2f : 1.0f;

    float drawW = w * scale;
    float drawH = h * scale;
    float drawX = position.x + w / 2 - drawW / 2;
    float drawY = position.y + h - drawH;

    // Outer subtle gold aura
    sf::RectangleShape aura({drawW + 6.0f, drawH + 4.0f});
    aura.setPosition({drawX - 3.0f, drawY - 2.0f});
    aura.setFillColor(sf::Color(GameObject::themeDoor.r, GameObject::themeDoor.g, GameObject::themeDoor.b, 45));
    window.draw(aura);

    drawDoorShape(window, drawX, drawY, drawW, drawH, GameObject::themeDoor);
}

void RealDoor::reset() {
    currentIndex = 0;
    position = positions[0];
    bounds = {position.x, position.y, w, h};
    poofTimer = 0;
}

bool RealDoor::checkWin(const Player& player) const {
    if (currentIndex != static_cast<int>(positions.size()) - 1) return false;
    AABB doorHit = {position.x + 6, position.y + 6, w - 12, h - 6};
    return player.getHitbox().intersects(doorHit);
}

// ============================================================
// FakeDoor — Looks real, kills you (OOP: Polymorphism)
// ============================================================

FakeDoor::FakeDoor(float x, float y, const std::string& label)
    : DoorBase(x, y), label(label) {}

void FakeDoor::updateWithPlayer(float dt, const Player& player) {
    if (!sprung) {
        AABB doorArea = {position.x - 2, position.y, w + 4, h};
        if (player.getHitbox().intersects(doorArea)) {
            sprung = true;
        }
    }
    if (sprung) {
        spikeOut = Util::clamp(spikeOut + 16 * dt, 0, 1);
    }
}

void FakeDoor::draw(sf::RenderWindow& window) {
    // Looks identical to real door
    sf::RectangleShape aura({w + 6.0f, h + 4.0f});
    aura.setPosition({position.x - 3.0f, position.y - 2.0f});
    aura.setFillColor(sf::Color(GameObject::themeDoor.r, GameObject::themeDoor.g, GameObject::themeDoor.b, 45));
    window.draw(aura);

    drawDoorShape(window, position.x, position.y, w, h, GameObject::themeDoor);

    // Spike teeth emerge when sprung
    if (spikeOut > 0.01f) {
        int n = 4;
        for (int i = 0; i < n; i++) {
            float by = position.y + h - i * (h / n);
            float len = 30 * spikeOut;

            // Left spikes
            sf::ConvexShape leftSpike(3);
            leftSpike.setFillColor(GameObject::themeSolid);
            leftSpike.setPoint(0, {position.x + 4, by});
            leftSpike.setPoint(1, {position.x - len, by - h / n / 2});
            leftSpike.setPoint(2, {position.x + 4, by - h / n});
            window.draw(leftSpike);

            // Right spikes
            sf::ConvexShape rightSpike(3);
            rightSpike.setFillColor(GameObject::themeSolid);
            rightSpike.setPoint(0, {position.x + w - 4, by});
            rightSpike.setPoint(1, {position.x + w + len, by - h / n / 2});
            rightSpike.setPoint(2, {position.x + w - 4, by - h / n});
            window.draw(rightSpike);
        }
    }
}

void FakeDoor::reset() {
    sprung = false;
    spikeOut = 0;
}

std::vector<AABB> FakeDoor::getKillZones() const {
    if (spikeOut > 0.4f) {
        return {{position.x - 6, position.y, w + 12, h}};
    }
    return {};
}
