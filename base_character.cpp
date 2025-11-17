#include "base_character.h"
#include <algorithm>

Base_Character::Base_Character(int start_x, int start_y, int start_health, int start_damage)
    : pos(start_x, start_y), health(start_health), damage(start_damage) {}

void Base_Character::takeDamage(int amount) {
    health -= amount;
    if (health < 0) health = 0;
}

int Base_Character::getDamage() const {
    return damage;
}

bool Base_Character::isAlive() const {
    return health > 0;
}

int Base_Character::getHealth() const {
    return health;
}

Position Base_Character::getPosition() const {
    return pos;
}

int Base_Character::getX() const {
    return pos.x;
}

int Base_Character::getY() const {
    return pos.y;
}

void Base_Character::move(int dx, int dy) {
    pos.x += dx;
    pos.y += dy;
}

void Base_Character::setPosition(int x, int y) {
    pos.x = x;
    pos.y = y;
}