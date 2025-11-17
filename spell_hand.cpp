#include "spell_hand.h"
#include "field.h"
#include "direct_damage_spell.h"
#include "aoe_spell.h"
#include <iostream>
#include <random>

SpellHand::SpellHand(size_t max_size) : max_size_(max_size) {}

bool SpellHand::addSpell(std::unique_ptr<Spell> spell) {
    if (spells_.size() < max_size_) {
        spells_.push_back(std::move(spell));
        return true;
    }
    return false; // рука заполнена
}



bool SpellHand::useSpell(size_t index, Field& field, int x, int y) {
    if (index >= spells_.size()) return false;

    Spell* spell = spells_[index].get();
    if (!spell->canCast(field, x, y)) {
        std::cout << "Cannot cast spell at (" << x << "," << y << ").\n";
        return false;
    }

    spell->cast(field, x, y);
    field.removeDeadEnemies();

    spells_.erase(spells_.begin() + index);
    return true;
}

void SpellHand::display() const {
    if (spells_.empty()) {
        std::cout << "No spells.\n";
        return;
    }
    for (size_t i = 0; i < spells_.size(); ++i) {
        std::cout << (i + 1) << ": " << spells_[i]->getName();
        if (i + 1 < spells_.size()) std::cout << "  ";
    }
    std::cout << "\n";
}

const Spell* SpellHand::getSpell(size_t index) const {
    if (index < spells_.size()) {
        return spells_[index].get();
    }
    return nullptr;
}

size_t SpellHand::size() const {
    return spells_.size();
}