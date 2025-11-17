#ifndef FIELD_H
#define FIELD_H

#include "player.h" 
#include "enemy.h"  
#include <vector>  
#include <stdexcept> 

class Player; 
class Enemy;

class Field {
private:
    int width_; 
    int height_; 

    std::vector<Enemy> enemies_; 
    Player player_;              

    std::pair<int, int> getRandomFreePosition() const;

public:
    Field(int width, int height);
    Field(int width, int height, int startX, int startY);

    Field(const Field& other);
    Field& operator=(const Field& other);
    Field(Field&& other) noexcept;
    Field& operator=(Field&& other) noexcept;

    int getWidth() const;
    int getHeight() const;
    const Player& getPlayer() const;
    const std::vector<Enemy>& getEnemies() const;

    bool isValidPosition(int x, int y) const; 
    bool movePlayer(int dx, int dy); 
    void updateEnemies();
    void addEnemy(const Enemy& enemy);
    void removeDeadEnemies();
    bool isGameOver() const;
    
    //доп к 2 лр
    Enemy* getEnemyAt(int x, int y);
    void print() const;

    bool isPositionOccupiedByEnemy(int x, int y) const;
    bool isPositionOccupiedByPlayer(int x, int y) const;

    Enemy* getEnemyAt(int x, int y) const;
    std::vector<Enemy*> getEnemiesInArea(int x, int y, int width, int height) const;
};

#endif 