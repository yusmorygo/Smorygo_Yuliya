#ifndef SPELL_H
#define SPELL_H

#include <string>

class Field;

class Spell {
public:
    virtual ~Spell() = default;

    virtual bool canCast( Field& field, int x, int y) const = 0;
    virtual void cast(Field& field, int x, int y) = 0;
    virtual std::string getName() const = 0;
    virtual int getDamage() const = 0;
};

#endif