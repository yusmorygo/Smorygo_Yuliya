#ifndef DIRECT_DAMAGE_SPELL_H
#define DIRECT_DAMAGE_SPELL_H

#include "spell.h"

class DirectDamageSpell : public Spell {

    int damage_;

public:

    DirectDamageSpell(int damage = 20);
    
    bool canCast( Field& field, int x, int y) const override;
    void cast(Field& field, int x, int y) override;
    std::string getName() const override;
    int getDamage() const override;

};

#endif