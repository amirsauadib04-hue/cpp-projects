#pragma once
#include <string>
#include <iostream>
#include <vector>
#include <algorithm>
#include <memory>
#include "random.hpp"
using namespace std;

class GameControler;

enum class EffectType {
    defend,
    Scorpion,
    Heal,
    doping,
    invisible,
    specialTarget,
    Reverse
};

struct Effect {
    EffectType type;
    double value;
    int remainingTurn;
    int stack;
};

class Hero {
protected:
    int id, hp;
    int n_activate_special_power;
    vector<Effect> effects;
    bool alive = true;
    static bool reverse;
    int maxHp;
    string name;

private:
    Random rng;

public:
    Hero(int h, int n, string nm) 
    : hp(h), n_activate_special_power(n), name(nm), maxHp(h) {}

    virtual void useAbility(int index, vector<unique_ptr<Hero>>& heroes, 
        vector<unique_ptr<Hero>>& enemyheroes, const int& turn){return;};
    virtual string getA1Name() = 0;
    virtual string getA2Name() = 0;
    virtual string getSpName() = 0;
    virtual int getA1Energy() = 0;
    virtual int getA2Energy() = 0;
    virtual int getSpEnergy() = 0;


    int getId();
    int getHp();
    int getSpecial();
    void increaseHp(int amount, const bool& re);
    void decreaseHp(int amount, const bool& re);
    void addEffect(const Effect& effect);
    void removeEffect(const EffectType& type);
    int enhanceDamage(const int& damage);
    void revive();
    bool isAlive();
    void checkDead();
    vector<Effect>& getEffects();
    string getName();
    bool isInvisible();
    void pureDamage(int& amount);
    void setReverse(const bool& re);
    bool getReverse();
    bool hasEffect();
    int getRandom(int min, int max);
};

class DrWhite : public Hero{
public:
    DrWhite() : Hero(550, 4, "DrWhite") {id = 1;}
    string getA1Name() override;
    string getA2Name() override;
    string getSpName() override;
    int getA1Energy() override;
    int getA2Energy() override;
    int getSpEnergy() override;

    void specialPower(vector<unique_ptr<Hero>>& heroes);
    void useAbility(int index, vector<unique_ptr<Hero>>& heroes, 
        vector<unique_ptr<Hero>>& enemyheroes, const int& turn) override;
    void aspirin(vector<unique_ptr<Hero>>& heroes, 
        vector<unique_ptr<Hero>>& enemyheroes);
    void doping(vector<unique_ptr<Hero>>& heroes); 
};

class ShortTaha : public Hero{
public:
    ShortTaha() : Hero(500, 3, "ShortTaha") {id = 2;}
    string getA1Name() override;
    string getA2Name() override;
    string getSpName() override;
    int getA1Energy() override;
    int getA2Energy() override;
    int getSpEnergy() override;

    void specialPower(vector<unique_ptr<Hero>>& heroes);
    void useAbility(int index, vector<unique_ptr<Hero>>& heroes, 
        vector<unique_ptr<Hero>>& enemyheroes, const int& turn) override;
    void sharpBlade(vector<unique_ptr<Hero>>& heroes, 
        vector<unique_ptr<Hero>>& enemyheroes);
    void bloodSerum(vector<unique_ptr<Hero>>& heroes);
};

class DannyGo : public Hero{
private:
    Hero* lastTarget = nullptr;
    int numberOfAttack = 0;
    int lastTurn = 0;
public:
    DannyGo() : Hero(600, 4, "DannyGo") {id = 3;}
    string getA1Name() override;
    string getA2Name() override;
    string getSpName() override;
    int getA1Energy() override;
    int getA2Energy() override;
    int getSpEnergy() override;

    void specialPower(vector<unique_ptr<Hero>>& heroes);
    void useAbility(int index, vector<unique_ptr<Hero>>& heroes, 
        vector<unique_ptr<Hero>>& enemyheroes, const int& turn) override;
    void Locky(vector<unique_ptr<Hero>>& enemyheroes, const int& turn);
    void elephantKiller(vector<unique_ptr<Hero>>& enemyheroes);
};

class AminSafety : public Hero{
private:
    int enhance = 1;
public:
    AminSafety() : Hero(500, 3, "AminSafety") {id = 4;}
    string getA1Name() override;
    string getA2Name() override;
    string getSpName() override;
    int getA1Energy() override;
    int getA2Energy() override;
    int getSpEnergy() override;

    void specialPower(vector<unique_ptr<Hero>>& heroes, 
        vector<unique_ptr<Hero>>& enemyheroes);
    void useAbility(int index, vector<unique_ptr<Hero>>& heroes, 
        vector<unique_ptr<Hero>>& enemyheroes, const int& turn) override;
    void lastBullet(vector<unique_ptr<Hero>>& enemyheroes);
    void ownShot(vector<unique_ptr<Hero>>& heroes);
};

class BigTaha : public Hero{
public:
    BigTaha() : Hero(500, 4, "BigTaha") {id = 5;}
    string getA1Name() override;
    string getA2Name() override;
    string getSpName() override;
    int getA1Energy() override;
    int getA2Energy() override;
    int getSpEnergy() override;

    void specialPower(vector<unique_ptr<Hero>>& enemyheroes);
    void useAbility(int index, vector<unique_ptr<Hero>>& heroes, 
        vector<unique_ptr<Hero>>& enemyheroes, const int& turn) override;
    void volley(vector<unique_ptr<Hero>>& enemyheroes);
    void xRay(vector<unique_ptr<Hero>>& enemyheroes);
};

class PouyaScorpion : public Hero{
private:
    bool ready = false;
public:
    PouyaScorpion() : Hero(550, 3, "PouyaScorpion") {id = 6;}
    string getA1Name() override;
    string getA2Name() override;
    string getSpName() override;
    int getA1Energy() override;
    int getA2Energy() override;
    int getSpEnergy() override;

    void specialPower(vector<unique_ptr<Hero>>& heroes, 
        vector<unique_ptr<Hero>>& enemyheroes);
    void useAbility(int index, vector<unique_ptr<Hero>>& heroes, 
        vector<unique_ptr<Hero>>& enemyheroes, const int& turn) override;
    void knife(vector<unique_ptr<Hero>>& enemyheroes);
    void scorpion(vector<unique_ptr<Hero>>& enemyheroes);
};

class MrShahriar : public Hero{
public:
    MrShahriar() : Hero(500, 4, "MrShahriar") {id = 7;}
    string getA1Name() override;
    string getA2Name() override;
    string getSpName() override;
    int getA1Energy() override;
    int getA2Energy() override;
    int getSpEnergy() override;
    
    void specialPower();
    void useAbility(int index, vector<unique_ptr<Hero>>& heroes, 
        vector<unique_ptr<Hero>>& enemyheroes, const int& turn) override;
    void joke(vector<unique_ptr<Hero>>& enemyheroes);
    void stubborn(vector<unique_ptr<Hero>>& enemyheroes);
};
