#pragma once
#include "GameObject.hpp"
#include "Constants.hpp"
#include <SFML/Graphics.hpp>

// ============================================================
// Player — Encapsulates all player physics (OOP: Encapsulation)
// Private internals, public interface: move(), jump(), die()
// ============================================================

class Player : public GameObject {
public:
    Player();

    // Public interface — the ONLY way to control the player
    void move(int direction);       // -1 left, 0 stop, 1 right
    void requestJump();             // buffer a jump
    void releaseJump();             // variable jump height
    void die();
    void respawn(Vec2 spawnPos);

    // GameObject interface
    void update(float dt) override;
    void draw(sf::RenderWindow& window) override;
    void reset() override;

    // State queries
    bool isDead() const { return dead; }
    bool isGrounded() const { return grounded; }
    AABB getHitbox() const;
    Vec2 getCenter() const;

    // Emotion query & texture access
    enum class Emotion { HAPPY, SAD };
    Emotion getEmotion() const { return currentEmotion; }
    void setPanicking(bool panic) { panicking = panic; }

    const sf::Texture& getHappyTexture() const { return texHappy; }
    const sf::Texture& getSadTexture() const { return texSad; }
    bool hasTextures() const { return texturesLoaded; }

    // Let CollisionEngine resolve collisions (OOP: Friend Class)
    friend class CollisionEngine;

    // Public velocity for trap interactions (moving platforms, conveyors)
    float vx = 0, vy = 0;
    bool grounded = false;
    int facing = 1;

private:
    // Encapsulated internals — cannot be accessed directly
    float moveDir = 0;
    float coyoteTimer = 0;
    float jumpBuffer = 0;
    bool jumping = false;
    bool dead = false;
    float squash = 0;           // landing squash animation
    float runTimer = 0;         // running bob/wobble cycle
    float deathAnimTimer = 0;   // defeat animation timer
    bool panicking = false;

    Emotion currentEmotion = Emotion::HAPPY;

    sf::Texture texHappy;
    sf::Texture texSad;
    bool texturesLoaded = false;

    void loadTextures();
    void applyGravity(float dt);
    void applyMovement(float dt);
    void tryJump();
    void drawCharacter(sf::RenderWindow& window);
};
