#pragma once
#include <vector>
#include <memory>
#include <string>
using namespace std;

class Hero;

class Player{
private:
    string name;
    int max_energy, energy;
    vector<unique_ptr<Hero>> heroes;
    int active = 0;
    
public:
    Player();
    void getInf();
    void addHero(const int& id);
    vector<unique_ptr<Hero>>& getHeroes();
    void heroTable();
    int getEnergy();
    void setEnergy();
    void useEnergy(const int& use);
    int getMaxEnergy();
    void setMaxEnergy(const int& en);
    int heroSelect();
    int getActive();
    void upActive();
    void resetActive();
    string getName();
    int getLiveHeroes();
};