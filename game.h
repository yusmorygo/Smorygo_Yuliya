#ifndef GAME_H
#define GAME_H


#include "field.h"
#include "spell_hand.h"
#include <string>
#include <stdexcept>


class Game {
private:
    Field field_;
    SpellHand spell_hand_;
    bool is_running_;
    bool is_game_over_;

    void playerTurn();
    void enemyTurn();
    void checkGameOver();
    void displayState() const;
    bool askRestart();

    void giveRandomSpell(); 

    void saveToFile(const std::string& filename) const;
    void loadFromFile(const std::string& filename);

public:
    Game();
    void run();
    bool save(const std::string& filename) const noexcept;
    bool load(const std::string& filename) noexcept;
};

#endif 