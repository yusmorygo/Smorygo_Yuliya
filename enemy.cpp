#include "enemy.h"
#include "player.h" 
#include <cstdlib> 
#include <algorithm> 

Enemy::Enemy(int start_x, int start_y, int initial_health, int initial_damage)
    : Base_Character(start_x, start_y, initial_health, initial_damage) { 
}

void Enemy::moveToPlayer(int target_x, int target_y) {

    int dx = 0;
    int dy = 0;

    if (pos.x < target_x) {
        dx = 1;
    } else if (pos.x > target_x) {
        dx = -1;
    }

    if (pos.y < target_y) {
        dy = 1;
    } else if (pos.y > target_y) {
        dy = -1;
    }
    
    move(dx, dy);
}