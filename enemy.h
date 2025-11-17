#ifndef ENEMY_H
#define ENEMY_H
#include "position.h"
#include "base_character.h"

class Player;

class Enemy : public Base_Character {
public:
    Enemy(int start_x, int start_y, int start_health = 50, int start_damage = 5);

    void moveToPlayer(int target_x, int target_y);
};

#endif