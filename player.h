#ifndef PLAYER_H
#define PLAYER_H
#include "position.h"
#include "base_character.h"

class Player : public Base_Character {
private:
    int score;
public:

    Player(int start_x, int start_y, int start_health = 100, int start_damage = 10);
    
    int getScore() const;
    
    void addScore(int points);
};

#endif