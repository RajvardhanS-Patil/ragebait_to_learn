#include "Player.hpp"
#include "Constants.hpp"
#include "Vec2.hpp"
#include <cmath>
#include <algorithm>

using namespace Constants;

// ============================================================
// Player Implementation (OOP: Encapsulation)
// All physics are private; external code uses move()/jump()/die()
// ============================================================

Player::Player() {
    position = {0, 0};
    bounds = {0, 0, PLAYER_W, PLAYER_H};
    loadTextures();
}

void Player::loadTextures() {
    const char* happyPaths[] = {
        "happy.png",
        "../happy.png",
        "/home/raj/Documents/level_devil/happy.png"
    };
    const char* sadPaths[] = {
        "sad.png",
        "../sad.png",
        "/home/raj/Documents/level_devil/sad.png"
    };

    for (const auto* path : happyPaths) {
        if (texHappy.loadFromFile(path)) {
            texHappy.setSmooth(true);
            break;
        }
    }
    for (const auto* path : sadPaths) {
        if (texSad.loadFromFile(path)) {
            texSad.setSmooth(true);
            break;
        }
    }

    if (texHappy.getSize().x > 0 && texSad.getSize().x > 0) {
        texturesLoaded = true;
    }
}

void Player::move(int direction) {
    moveDir = static_cast<float>(direction);
    if (direction != 0) facing = direction;
}

void Player::requestJump() {
    jumpBuffer = JUMP_BUFFER;
}

void Player::releaseJump() {
    // Variable jump height: cut velocity if jump released early
    if (jumping && vy < JUMP_CUT_VEL) {
        vy = JUMP_CUT_VEL;
        jumping = false;
    }
}

void Player::die() {
    dead = true;
    vx = 0;
    vy = 0;
    deathAnimTimer = 0;
    currentEmotion = Emotion::SAD;
}

void Player::respawn(Vec2 spawnPos) {
    position = spawnPos;
    vx = 0;
    vy = 0;
    grounded = false;
    jumping = false;
    dead = false;
    coyoteTimer = 0;
    jumpBuffer = 0;
    squash = 0;
    moveDir = 0;
    facing = 1;
    runTimer = 0;
    deathAnimTimer = 0;
    panicking = false;
    currentEmotion = Emotion::HAPPY;
    syncBounds(PLAYER_W, PLAYER_H);
}

void Player::reset() {
    respawn({0, 0});
}

AABB Player::getHitbox() const {
    return {position.x, position.y, PLAYER_W, PLAYER_H};
}

Vec2 Player::getCenter() const {
    return {position.x + PLAYER_W * 0.5f, position.y + PLAYER_H * 0.5f};
}

void Player::update(float dt) {
    if (dead) {
        deathAnimTimer += dt;
        currentEmotion = Emotion::SAD;
        return;
    }

    runTimer += dt;

    applyMovement(dt);
    applyGravity(dt);
    tryJump();

    // Update jump buffer
    jumpBuffer = std::max(0.0f, jumpBuffer - dt);

    // Coyote time: if grounded, reset; otherwise decay
    if (grounded) {
        coyoteTimer = COYOTE_TIME;
    } else {
        coyoteTimer = std::max(0.0f, coyoteTimer - dt);
    }

    // Variable jump: if falling, no longer jumping
    if (vy >= 0) jumping = false;

    // Emotion state logic:
    // SAD when falling fast, near bottom pit, panicking, or dying
    if (panicking || vy > 240.0f || position.y > 440.0f) {
        currentEmotion = Emotion::SAD;
    } else {
        currentEmotion = Emotion::HAPPY;
    }

    // Landing squash animation
    squash = std::max(0.0f, squash - dt);

    syncBounds(PLAYER_W, PLAYER_H);
}

void Player::applyMovement(float dt) {
    float accel = grounded ? GROUND_ACCEL : AIR_ACCEL;
    float target = moveDir * MOVE_SPEED;

    if (target > vx) {
        vx = std::min(target, vx + accel * dt);
    } else if (target < vx) {
        vx = std::max(target, vx - accel * dt);
    }
}

void Player::applyGravity(float dt) {
    vy = std::min(vy + GRAVITY * dt, TERMINAL_VEL);
}

void Player::tryJump() {
    if (jumpBuffer > 0 && coyoteTimer > 0) {
        vy = JUMP_VELOCITY;
        grounded = false;
        coyoteTimer = 0;
        jumping = true;
        jumpBuffer = 0;
    }
}

void Player::draw(sf::RenderWindow& window) {
    drawCharacter(window);
}

void Player::drawCharacter(sf::RenderWindow& window) {
    const sf::Texture* activeTex = (currentEmotion == Emotion::SAD) ? &texSad : &texHappy;

    // Fallback if textures couldn't be loaded
    if (!texturesLoaded || activeTex->getSize().x == 0) {
        float w = PLAYER_W;
        float h = PLAYER_H;
        float sq = squash * 3.0f;
        float drawW = w + sq * 6.0f;
        float drawH = h - sq * 4.0f;
        float drawX = position.x - (drawW - w) * 0.5f;
        float drawY = position.y + (h - drawH);

        sf::RectangleShape body({drawW, drawH});
        body.setPosition({drawX, drawY});
        body.setFillColor(sf::Color(252, 252, 255));
        body.setOutlineColor(sf::Color(24, 26, 33));
        body.setOutlineThickness(1.8f);
        window.draw(body);
        return;
    }

    float texW = static_cast<float>(activeTex->getSize().x);
    float texH = static_cast<float>(activeTex->getSize().y);

    // Height scaled cleanly to the player hitbox
    float targetH = 38.0f;
    float targetW = targetH * (texW / texH);

    float baseScaleX = targetW / texW;
    float baseScaleY = targetH / texH;

    float scaleX = baseScaleX;
    float scaleY = baseScaleY;

    // Landing squash & stretch animation
    if (squash > 0.0f) {
        float sq = squash * 2.5f;
        scaleX *= (1.0f + sq * 0.35f);
        scaleY *= (1.0f - sq * 0.28f);
    } else if (vy < -120.0f) {
        // Jumping upward stretch
        scaleY *= 1.12f;
        scaleX *= 0.92f;
    }

    // Direction flip based on facing
    if (facing < 0) {
        scaleX = -scaleX;
    }

    // Foot position (bottom center of player hitbox)
    float footX = position.x + PLAYER_W * 0.5f;
    float footY = position.y + PLAYER_H;

    // Running bob and rotation tilt
    float tiltDeg = 0.0f;
    float bobY = 0.0f;

    if (grounded && std::abs(vx) > 30.0f) {
        tiltDeg = std::sin(runTimer * 16.0f) * 6.5f * (facing > 0 ? 1.0f : -1.0f);
        bobY = -std::abs(std::sin(runTimer * 16.0f)) * 2.2f;
    } else if (currentEmotion == Emotion::SAD) {
        // Nervous panic jitter when scared
        tiltDeg = std::sin(runTimer * 40.0f) * 3.5f;
    }

    // Defeat animation when dead
    if (dead) {
        tiltDeg = (facing > 0 ? 38.0f : -38.0f);
        scaleY *= 0.92f;
    }

    // Ground shadow beneath feet
    if (!dead && position.y < 510.0f) {
        sf::CircleShape shadow(targetW * 0.44f);
        shadow.setScale({1.0f, 0.35f});
        shadow.setOrigin({targetW * 0.44f, targetW * 0.44f});
        shadow.setPosition({footX, footY + 1.0f});
        shadow.setFillColor(sf::Color(0, 0, 0, 45));
        window.draw(shadow);
    }

    // Render Character Sprite
    sf::Sprite sprite(*activeTex);
    sprite.setOrigin({texW * 0.5f, texH * 0.95f});
    sprite.setScale({scaleX, scaleY});
    sprite.setPosition({footX, footY + bobY});
    sprite.setRotation(sf::degrees(tiltDeg));

    if (dead) {
        sprite.setColor(sf::Color(255, 115, 125, 230));
    } else {
        sprite.setColor(sf::Color(255, 255, 255));
    }

    window.draw(sprite);

    // Sweat / panic beads when scared
    if (!dead && currentEmotion == Emotion::SAD) {
        float sweatAlpha = (std::sin(runTimer * 20.0f) * 0.5f + 0.5f);
        sf::CircleShape drop(2.4f);
        drop.setFillColor(sf::Color(90, 185, 255, static_cast<uint8_t>(220 * sweatAlpha)));
        float dropX = footX + (facing > 0 ? targetW * 0.46f : -targetW * 0.46f);
        float dropY = footY - targetH * 0.82f + bobY;
        drop.setPosition({dropX, dropY});
        window.draw(drop);
    }
}
