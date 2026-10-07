#include "InputManager.hpp"

InputManager& InputManager::instance() {
    static InputManager mgr;
    return mgr;
}

void InputManager::update(float dt) {
    jumpBuffer = std::max(0.0f, jumpBuffer - dt);
}

void InputManager::handleKeyPress(sf::Keyboard::Key key) {
    switch (key) {
        case sf::Keyboard::Key::Left:
        case sf::Keyboard::Key::A:
            leftHeld = true;
            break;
        case sf::Keyboard::Key::Right:
        case sf::Keyboard::Key::D:
            rightHeld = true;
            break;
        case sf::Keyboard::Key::Space:
        case sf::Keyboard::Key::Up:
        case sf::Keyboard::Key::W:
            jumpHeld = true;
            jumpBuffer = JUMP_BUFFER_TIME;
            break;
        case sf::Keyboard::Key::R:
            restartPressed = true;
            break;
        case sf::Keyboard::Key::M:
            mutePressed = true;
            break;
        case sf::Keyboard::Key::T:
            themePressed = true;
            break;
        case sf::Keyboard::Key::L:
            levelSelectPressed = true;
            break;
        case sf::Keyboard::Key::Escape:
            escapePressed = true;
            break;
        case sf::Keyboard::Key::Enter:
            selectPressed = true;
            break;
        default:
            break;
    }
}

void InputManager::handleKeyRelease(sf::Keyboard::Key key) {
    switch (key) {
        case sf::Keyboard::Key::Left:
        case sf::Keyboard::Key::A:
            leftHeld = false;
            break;
        case sf::Keyboard::Key::Right:
        case sf::Keyboard::Key::D:
            rightHeld = false;
            break;
        case sf::Keyboard::Key::Space:
        case sf::Keyboard::Key::Up:
        case sf::Keyboard::Key::W:
            jumpHeld = false;
            break;
        default:
            break;
    }
}

bool InputManager::isLeftHeld() const { return leftHeld; }
bool InputManager::isRightHeld() const { return rightHeld; }
bool InputManager::isJumpHeld() const { return jumpHeld; }

void InputManager::clearOneShots() {
    restartPressed = false;
    mutePressed = false;
    themePressed = false;
    levelSelectPressed = false;
    escapePressed = false;
    selectPressed = false;
}
