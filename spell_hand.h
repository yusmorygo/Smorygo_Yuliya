#ifndef SPELL_HAND_H
#define SPELL_HAND_H

#include "spell.h"
#include <vector>
#include <memory>

class SpellHand {
    std::vector<std::unique_ptr<Spell>> spells_; //вектор заклинаний
    size_t max_size_; //макс размер руки

public:
    SpellHand(size_t max_size = 3);

    bool addSpell(std::unique_ptr<Spell> spell);
    bool useSpell(size_t index, Field& field, int x, int y);
    void display() const;
    size_t size() const;
    const Spell* getSpell(size_t index) const;
    
};

#endif