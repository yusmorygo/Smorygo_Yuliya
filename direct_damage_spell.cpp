#include "direct_damage_spell.h"
#include "field.h"
#include <cmath>

DirectDamageSpell::DirectDamageSpell(int damage) : damage_(damage) {}

//проверка на возможность нанести удар по врагу на x,y
bool DirectDamageSpell::canCast(Field& field, int x, int y) const {
    const auto& player = field.getPlayer();
    int px = player.getX();
    int py = player.getY();

    if (std::abs(x - px) > 3 || std::abs(y - py) > 3) {
        return false;
    }

    return field.getEnemyAt(x, y) != nullptr;
}

void DirectDamageSpell::cast(Field& field, int x, int y) {
    Enemy* e = field.getEnemyAt(x, y);
    if (e) {
        e->takeDamage(damage_);
    }
}

std::string DirectDamageSpell::getName() const {
    return "Direct Damage (" + std::to_string(damage_) + ", R=3)";
}

int DirectDamageSpell::getDamage() const {
    return damage_;
}