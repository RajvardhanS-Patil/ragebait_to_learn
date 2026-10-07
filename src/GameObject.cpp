#include "GameObject.hpp"

// OOP: Static member definition — tracks all living game objects
int GameObject::instanceCount = 0;

// Shared theme colors
sf::Color GameObject::themeSolid(32, 35, 42);
sf::Color GameObject::themeSolidTop(56, 61, 74);
sf::Color GameObject::themeDanger(230, 57, 70);
sf::Color GameObject::themeAccent(255, 184, 0);
sf::Color GameObject::themeDoor(255, 184, 0);
sf::Color GameObject::themeDoorInner(38, 28, 5);
