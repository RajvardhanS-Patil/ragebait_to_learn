#pragma once
#include "GameObject.hpp"
#include "Vec2.hpp"
#include <SFML/Graphics.hpp>
#include <vector>
#include <string>

// ============================================================
// Door System — Real and Fake doors (OOP: Polymorphism)
// Pattern from references: doors that flee, trick, or reward
// ============================================================

class Player; // Forward declaration

class DoorBase : public GameObject {
public:
    DoorBase(float x, float y, float w = 38.0f, float h = 64.0f);
    virtual ~DoorBase() = default;

    // Does the player win by touching this door?
    virtual bool checkWin(const Player& player) const = 0;

    static constexpr float DOOR_W = 38.0f;
    static constexpr float DOOR_H = 64.0f;

protected:
    float w, h;
    void drawDoorShape(sf::RenderWindow& window, float dx, float dy,
                       float dw, float dh, sf::Color color);
};

// ============================================================
// RealDoor — The exit. May flee from the player before settling.
// DSA tie-in: Queue of positions the door teleports through
// ============================================================

class RealDoor : public DoorBase {
public:
    // positions: the door starts at positions[0] and flees to each subsequent one
    // when the player gets close. The last position is where it stays.
    RealDoor(std::vector<Vec2> positions, float fleeDist = 110.0f);

    void update(float dt) override { (void)dt; }
    void updateWithPlayer(float dt, const Player& player);
    void draw(sf::RenderWindow& window) override;
    void reset() override;
    bool checkWin(const Player& player) const override;
    std::vector<AABB> getSolids() const override { return {}; }

private:
    std::vector<Vec2> positions;
    int currentIndex = 0;
    float fleeDist;
    float poofTimer = 0;
};

// ============================================================
// FakeDoor — Looks real but kills the player on contact
// ============================================================

class FakeDoor : public DoorBase {
public:
    FakeDoor(float x, float y, const std::string& label = "");

    void update(float dt) override { (void)dt; }
    void updateWithPlayer(float dt, const Player& player);
    void draw(sf::RenderWindow& window) override;
    void reset() override;
    bool checkWin(const Player&) const override { return false; }
    std::vector<AABB> getKillZones() const;

private:
    std::string label;
    bool sprung = false;
    float spikeOut = 0;
};
