
#include "game.h"
#include "GameSaveException.h"
#include "GameLoadException.h"
#include "direct_damage_spell.h"
#include "aoe_spell.h"
#include <iostream>
#include <random>
#include <string>
#include <fstream>
#include <stdexcept>

Game::Game() :
     field_(12, 12, 0, 0),
      spell_hand_(3),
      is_running_(true),
      is_game_over_(false)
{
    auto generatePos = [&]() -> std::pair<int,int> {
        std::random_device rd;
        std::mt19937 gen(rd());
        std::uniform_int_distribution<> dx(0,11);
        std::uniform_int_distribution<> dy(0,11);
        for (int i = 0; i < 100; ++i) {
            int x = dx(gen);
            int y = dy(gen);
            if (!field_.isPositionOccupiedByPlayer(x,y) &&
                !field_.isPositionOccupiedByEnemy(x,y)) 
            {
                return {x,y};
            }
        }
        throw std::runtime_error("No free position");
    };

    auto [px,py] = generatePos(); 
    field_ = Field(12,12,px,py);

    for (int i = 0; i < 2; ++i) {
        auto [ex,ey] = generatePos();
        Enemy e(ex,ey,30,5);
        field_.addEnemy(e);
    }

    giveRandomSpell();
}

void Game::run() {
    std::cout << "=== GAME START ===\n";

    std::cout << "Load saved game? (y/n): ";
    char c; std::cin >> c;
    if (c == 'y' || c == 'Y') {
        std::cout << "Enter filename: ";
        std::string f; std::cin >> f;
        if (!load(f)) {
            std::cout << "Starting a new game instead.\n";
        }
    }

    while (is_running_ && !field_.isGameOver() && !field_.getEnemies().empty()) {
    displayState();
    playerTurn();
    if (!is_running_) break; 
    if (field_.isGameOver() || field_.getEnemies().empty()) break;
    enemyTurn();
}

    bool game_over_announced = false;

    while (is_running_) {

        if (is_game_over_ && !game_over_announced) {
            if (field_.getEnemies().empty() && field_.getPlayer().isAlive()) {
                std::cout << "Game over — victory! No more enemies.\n";
            } else {
                std::cout << "Game over — you died.\n";
            }
            game_over_announced = true;
        }

        if (is_game_over_) {
            if (askRestart()) {
                *this = Game(); 
                is_game_over_ = false;
                game_over_announced = false;
            } else {
                is_running_ = false;
                continue;
            }
        }

        while (!field_.isGameOver() && !field_.getEnemies().empty()) {
            displayState();
            playerTurn();    
            if (field_.isGameOver() || field_.getEnemies().empty()) break;
            enemyTurn();   
        }

        checkGameOver();
    }

    std::cout << "Game ended.\n";
}

void Game::playerTurn() {
    static int player_turns = 0;
    ++player_turns;

    std::cout << "\nYour turn. Commands:\n";
    std::cout << "  w   - move up\n";
    std::cout << "  s   - move down\n";
    std::cout << "  a   - move left\n";
    std::cout << "  d   - move right\n";
    std::cout << "  c   - cast a spell\n";
    std::cout << "  save- save game to file\n";
    std::cout << "  load- load game from file\n";
    std::cout << "  q   - quit game\n";
    std::cout << "Command: ";

    std::string cmd;
    if (!(std::cin >> cmd)) {
        std::cin.clear();
        std::string dummy;
        std::getline(std::cin, dummy);
        std::cout << "Input error.\n";
        return;
    }

    if (cmd == "w") field_.movePlayer(0,-1);
    else if (cmd == "s") field_.movePlayer(0,1);
    else if (cmd == "a") field_.movePlayer(-1,0);
    else if (cmd == "d") field_.movePlayer(1,0);

    else if (cmd == "c") {
        if (spell_hand_.size() == 0) {
            std::cout << "No spells available.\n";
        } else {
            std::cout << "Spell index (1-" << spell_hand_.size() << "): ";
            int idx; std::cin >> idx; idx -= 1;

            if (idx >= 0 && idx < (int)spell_hand_.size()) {
                std::cout << "Target x y: ";
                int x,y; std::cin >> x >> y;
                if (!spell_hand_.useSpell(idx, field_, x, y)) {
                    std::cout << "Spell failed or invalid target.\n";
                }
            } else {
                std::cout << "Invalid index.\n";
            }
        }
    }

    else if (cmd == "save") {
        std::string f;
        std::cout << "Enter filename to save: ";
        if (std::cin >> f) save(f);
        else {
            std::cin.clear(); std::string dummy; std::getline(std::cin, dummy);
            std::cout << "Invalid filename.\n";
        }
    }

    else if (cmd == "load") {
        std::string f;
        std::cout << "Enter filename to load: ";
        if (std::cin >> f) load(f);
        else {
            std::cin.clear(); std::string dummy; std::getline(std::cin, dummy);
            std::cout << "Invalid filename.\n";
        }
    }

    else if (cmd == "q") {
        is_running_ = false;
        return;
    }

    else {
        std::cout << "Unknown command.\n";
        return;
    }

    if (player_turns % 3 == 0) {
        std::cout << "New spell added to your hand.\n";
        giveRandomSpell();
    }

    checkGameOver();
}

void Game::enemyTurn() {
    field_.updateEnemies();
    field_.removeDeadEnemies();
    checkGameOver();
}

void Game::checkGameOver() {
    if (!field_.getEnemies().empty()) {
        if (field_.isGameOver()) {
            std::cout << "Game over — you died.\n";
            is_game_over_ = true;
        } else {
            is_game_over_ = false;
        }
        return;
    }

    if (field_.getEnemies().empty() && !field_.isGameOver()) {
        std::cout << "Game over — victory! No more enemies.\n";
        is_game_over_ = true;
        return;
    }

    if (field_.isGameOver()) {
        std::cout << "Game over — you died.\n";
        is_game_over_ = true;
    } else {
        is_game_over_ = false;
    }
}


void Game::displayState() const {
    field_.print();

    const auto& p = field_.getPlayer();
    std::cout << "Player HP=" << p.getHealth() << " at (" << p.getX() << "," << p.getY() << ")\n";

    const auto& enemies = field_.getEnemies();
    std::cout << "Enemies: " << enemies.size() << "\n";
    for (const auto& e : enemies) {
        std::cout << "  Enemy at (" << e.getX() << "," << e.getY() << ") HP=" << e.getHealth() << "\n";
    }

    std::cout << "Spells: ";
    spell_hand_.display();
}

bool Game::askRestart() {
    std::cout << "Restart? (y/n): ";
    char c; if (!(std::cin >> c)) return false;
    return (c=='y' || c=='Y');
}

void Game::saveToFile(const std::string& filename) const {
    std::ofstream out(filename);
    if (!out.is_open()) throw GameSaveException("cannot open file '" + filename + "'");

    const auto& p = field_.getPlayer();
    out << p.getX() << " " << p.getY() << " " << p.getHealth() << " " << p.getScore() << "\n";

    const auto& enemies = field_.getEnemies();
    out << enemies.size() << "\n";
    for (const auto& e : enemies) {
        out << e.getX() << " " << e.getY() << " " << e.getHealth() << "\n";
    }
}

void Game::loadFromFile(const std::string& filename) {
    std::ifstream in(filename);
    if (!in.is_open()) throw GameLoadException("file '" + filename + "' not found");

    int px,py,hp,sc,n;
    in >> px >> py >> hp >> sc >> n;
    if (!in) throw GameLoadException("corrupted save file");

    field_ = Field(12,12,px,py);

    for (int i = 0; i < n; ++i) {
        int x,y,eh;
        in >> x >> y >> eh;
        if (!in) throw GameLoadException("corrupted save file");
        field_.addEnemy( Enemy(x,y,eh,5) );
    }
}

bool Game::save(const std::string& filename) const noexcept {
    try { saveToFile(filename); 
    std::cout << "Saved to '" << filename << "'.\n"; 
    return true; 
    }

    catch (const GameSaveException& e){
        std::cerr << e.what() <<"\n"; 
        return false; }
}

bool Game::load(const std::string& filename) noexcept {
    try { loadFromFile(filename); 
    std::cout << "Loaded from '" << filename << "'.\n"; 
    return true; 
    }
    catch (const GameLoadException& e){ 
        std::cerr << e.what() <<"\n"; 
        return false; }
}

void Game::giveRandomSpell() {
    std::random_device rd;
    std::mt19937 gen(rd());
    std::uniform_int_distribution<> d(0,1);
    if (d(gen) == 0)
        spell_hand_.addSpell(std::make_unique<DirectDamageSpell>(15));
    else
        spell_hand_.addSpell(std::make_unique<AoESpell>(10));
}
