#ifndef BASE_CHARACTER_H
#define BASE_CHARACTER_H
#include "position.h"

class Base_Character {
protected:
    int health;
    int damage;
    Position pos;
public:
    Base_Character(int start_x, int start_y, int start_health, int start_damage); 

    virtual ~Base_Character() = default;

    virtual void takeDamage(int amount); 
    virtual int getDamage() const;
    virtual bool isAlive() const;

    int getHealth() const;
    Position getPosition() const;
    int getX() const;
    int getY() const;
    
    void move(int dx, int dy);
    void setPosition(int x, int y);
};

#endif