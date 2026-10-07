#pragma once
#include <SFML/Window.hpp>

// ============================================================
// InputManager — Abstracts keyboard input with jump buffering
// (OOP: Encapsulation, Static Members for singleton-style access)
// ============================================================

class InputManager {
public:
    static InputManager& instance();

    void update(float dt);
    void handleKeyPress(sf::Keyboard::Key key);
    void handleKeyRelease(sf::Keyboard::Key key);

    // Queries
    bool isLeftHeld() const;
    bool isRightHeld() const;
    bool isJumpHeld() const;
    bool isJumpBuffered() const { return jumpBuffer > 0; }
    bool isRestartPressed() const { return restartPressed; }
    bool isMutePressed() const { return mutePressed; }
    bool isThemePressed() const { return themePressed; }
    bool isLevelSelectPressed() const { return levelSelectPressed; }
    bool isEscapePressed() const { return escapePressed; }
    bool isSelectPressed() const { return selectPressed; }

    void consumeJumpBuffer() { jumpBuffer = 0; }
    void clearOneShots();   // Clear single-frame flags

private:
    InputManager() = default;

    bool leftHeld = false;
    bool rightHeld = false;
    bool jumpHeld = false;
    float jumpBuffer = 0;
    bool restartPressed = false;
    bool mutePressed = false;
    bool themePressed = false;
    bool levelSelectPressed = false;
    bool escapePressed = false;
    bool selectPressed = false;

    static constexpr float JUMP_BUFFER_TIME = 0.12f;
};
