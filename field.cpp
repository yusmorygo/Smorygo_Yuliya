#include "field.h"
#include "enemy.h"
#include "player.h"
#include <stdexcept>
#include <algorithm> 
#include <random>
#include <stdexcept>
#include <iostream>


std::pair<int, int> Field::getRandomFreePosition() const {
    std::random_device rd;
    std::mt19937 gen(rd());
    std::uniform_int_distribution<> dis_x(0, width_ - 1);
    std::uniform_int_distribution<> dis_y(0, height_ - 1);

    for (int attempt = 0; attempt < 100; ++attempt) {
        int x = dis_x(gen);
        int y = dis_y(gen);
        if (!isPositionOccupiedByPlayer(x, y) && !isPositionOccupiedByEnemy(x, y)) {
            return {x, y};
        }
    }
    throw std::runtime_error("Cannot find free position on field");
}

bool Field::isValidPosition(int x, int y) const {
    return x >= 0 && x < width_ && y >= 0 && y < height_;
}

bool Field::isPositionOccupiedByEnemy(int x, int y) const {
    for (const auto& enemy : enemies_) {
        if (enemy.getX() == x && enemy.getY() == y) {
            return true; 
        }
    }
    return false; 
}

bool Field::isPositionOccupiedByPlayer(int x, int y) const {
    return (player_.getX() == x && player_.getY() == y);
}


Field::Field(int width, int height)
    : width_(width), height_(height), player_(0, 0, 100, 10) { // временные координаты
    if (width_ < 10 || width_ > 25 || height_ < 10 || height_ > 25) {
        throw std::invalid_argument("Field size must be between 10x10 and 25x25");
    }
    auto [px, py] = getRandomFreePosition();
    player_.setPosition(px, py);
}

Field::Field(int width, int height, int startX, int startY)
    : width_(width), height_(height), player_(startX, startY, 100, 10) {
    if (width_ < 10 || width_ > 25 || height_ < 10 || height_ > 25) {
        throw std::invalid_argument("Field size must be between 10x10 and 25x25");
    }
    if (!isValidPosition(startX, startY)) {
        throw std::invalid_argument("Invalid player start position");
    }
}

Field::Field(const Field& other)
    : width_(other.width_), height_(other.height_),
      player_(other.player_), 
      enemies_(other.enemies_) {
}

Field::Field(Field&& other) noexcept
    : width_(other.width_), height_(other.height_),
      player_(std::move(other.player_)), 
      enemies_(std::move(other.enemies_)) { 
    other.width_ = 0;
    other.height_ = 0;
}

Field& Field::operator=(const Field& other) {
    if (this != &other) {
        width_ = other.width_;
        height_ = other.height_;
        player_ = other.player_; 
        enemies_ = other.enemies_; 
    }
    return *this;
}

Field& Field::operator=(Field&& other) noexcept {
    if (this != &other) {
        width_ = other.width_;
        height_ = other.height_;
        player_ = std::move(other.player_);
        enemies_ = std::move(other.enemies_); 
        other.width_ = 0;
        other.height_ = 0;
    }
    return *this;
}

int Field::getWidth() const {
    return width_;
}

int Field::getHeight() const {
    return height_;
}

const Player& Field::getPlayer() const {
    return player_;
}

const std::vector<Enemy>& Field::getEnemies() const {
    return enemies_;
}

bool Field::movePlayer(int dx, int dy) {
    Position current_pos = player_.getPosition();
    int new_x = current_pos.x + dx;
    int new_y = current_pos.y + dy;

    if (!isValidPosition(new_x, new_y)) {
        return false; 
    }

    if (isPositionOccupiedByEnemy(new_x, new_y)) { 
        return false; 
    }

    player_.move(dx, dy); 
    
    return true;
}

void Field::updateEnemies() {
    for (auto& enemy : enemies_) {
        if (!enemy.isAlive()) continue;

        int ex = enemy.getX();
        int ey = enemy.getY();
        int px = player_.getX();
        int py = player_.getY();

        int dx = (px > ex) ? 1 : (px < ex) ? -1 : 0;
        int dy = (py > ey) ? 1 : (py < ey) ? -1 : 0;

        int new_x = ex;
        int new_y = ey;

        //пробуем шаг по X
        if (dx != 0 && isValidPosition(ex + dx, ey) && !isPositionOccupiedByEnemy(ex + dx, ey)) {
            if (ex + dx == px && ey == py) {
                player_.takeDamage(enemy.getDamage());
            } else {
                new_x = ex + dx;
            }
        }
        // шаг по Y
        else if (dy != 0 && isValidPosition(ex, ey + dy) && !isPositionOccupiedByEnemy(ex, ey + dy)) {
            if (ex == px && ey + dy == py) {
                player_.takeDamage(enemy.getDamage());
            } else {
                new_y = ey + dy;
            }
        }

        enemy.move(new_x - ex, new_y - ey);
    }
}

void Field::addEnemy(const Enemy& enemy) {
    Position pos = enemy.getPosition();
    if (!isValidPosition(pos.x, pos.y)) {
        throw std::invalid_argument("Invalid enemy position");
    }
    if (isPositionOccupiedByPlayer(pos.x, pos.y) || isPositionOccupiedByEnemy(pos.x, pos.y)) {
        throw std::invalid_argument("Cannot place enemy on this cell");
    }
    enemies_.push_back(enemy); 
}

void Field::removeDeadEnemies() {
    enemies_.erase(
        std::remove_if(enemies_.begin(), enemies_.end(),
                       [](const Enemy& e) { return !e.isAlive(); }),
        enemies_.end()
    );
}

bool Field::isGameOver() const {
    return !player_.isAlive();
}

//доп к 2 лр
Enemy* Field::getEnemyAt(int x, int y){
    for (auto& enemy : enemies_) {
        if (enemy.isAlive() && enemy.getX() == x && enemy.getY() == y) {
            return &enemy;
        }
    }
    return nullptr;
}

void Field::print() const {
    for (int y = 0; y < height_; ++y) {
        for (int x = 0; x < width_; ++x) {

            if (player_.getX() == x && player_.getY() == y) {
                std::cout << "P ";
                continue;
            }

            bool enemy_here = false;
            for (const auto& e : enemies_) {
                if (e.getX() == x && e.getY() == y) {
                    std::cout << "E ";
                    enemy_here = true;
                    break;
                }
            }
            if (enemy_here) continue;

            std::cout << ". ";
        }
        std::cout << "\n";
    }
}


Enemy* Field::getEnemyAt(int x, int y) const {
    for (auto& e : enemies_) {
        if (e.getX() == x && e.getY() == y && e.isAlive()) {
            return const_cast<Enemy*>(&e);
        }
    }
    return nullptr;
}

std::vector<Enemy*> Field::getEnemiesInArea(int x, int y, int width, int height) const {
    std::vector<Enemy*> result;
    for (auto& e : enemies_) {
        if (e.isAlive() &&
            e.getX() >= x && e.getX() < x + width &&
            e.getY() >= y && e.getY() < y + height) {
            result.push_back(const_cast<Enemy*>(&e));
        }
    }
    return result;
}