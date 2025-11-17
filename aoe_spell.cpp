
#include "aoe_spell.h"
#include "field.h"

AoESpell::AoESpell(int damage, int radius) : damage_(damage), radius_(radius) {}

bool AoESpell::canCast(Field& field, int x, int y) const {
    int width = field.getWidth();
    int height = field.getHeight();

    return (x >= -radius_ && x < width + radius_ &&
            y >= -radius_ && y < height + radius_);
}


void AoESpell::cast(Field& field, int x, int y) {
    int width = field.getWidth();
    int height = field.getHeight();

    int min_x = x - radius_;
    int max_x = x + radius_;
    int min_y = y - radius_;
    int max_y = y + radius_;

    min_x = std::max(min_x, 0);
    min_y = std::max(min_y, 0);
    max_x = std::min(max_x, width - 1);
    max_y = std::min(max_y, height - 1);

    if (min_x > max_x || min_y > max_y) {
        return;
    }

    auto enemies = field.getEnemiesInArea(
        min_x, min_y,
        (max_x - min_x + 1),
        (max_y - min_y + 1)
    );

    for (Enemy* e : enemies) {
        e->takeDamage(damage_);
    }
}


std::string AoESpell::getName() const {
    return "AoE Blast (" + std::to_string(damage_) + " dmg, R=" + std::to_string(radius_) + ")";
}

int AoESpell::getDamage() const {
    return damage_;
}