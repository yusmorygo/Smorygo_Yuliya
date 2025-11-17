#ifndef AOE_SPELL_H
#define AOE_SPELL_H

#include "spell.h"

class AoESpell : public Spell {
    int damage_;
    int radius_;
public:

    AoESpell(int damage = 10, int radius = 2);

    bool canCast( Field& field, int x, int y) const override;
    void cast(Field& field, int x, int y) override;
    std::string getName() const override;
    int getDamage() const override;

};

#endif