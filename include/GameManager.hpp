#pragma once
#include "Heroes.hpp"
#include "player.hpp"
#include "random.hpp"


using namespace std;

class GameControler{
private:
    vector<unique_ptr<Hero>> allHeroes;
    vector<unique_ptr<Player>> players;
    Player* plynow = nullptr;
    int turn = 0;
    Random rng;

public:
    GameControler();
    void takeHero();
    bool checkHero(const int &choice);
    void resetAllHeroes();
    void firstPlayer();
    void updateHeroes();
    vector<unique_ptr<Hero>>& getEnemyHeroes();
    Player* getEnemy();
    bool endGame(vector<unique_ptr<Hero>>& heros);
    void nextTurn();
    void map();
    void run();
    void upTurn();
    void Menu();
    int minEnergy();
    void usingEffects();
    void energyControl();
    void checkWinner();
    void printEffects();
    void alone(Player* player);
};