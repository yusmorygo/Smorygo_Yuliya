#include "player.h"


Player::Player(int start_x, int start_y, int initial_health, int initial_damage)
    : Base_Character(start_x, start_y, initial_health, initial_damage), score(0){

    }
    
int Player::getScore() const {
    return score;
}

void Player::addScore(int points) {
    score += points;
}

