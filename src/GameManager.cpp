#include <string>
#include <iomanip>
#include "GameManager.hpp"
using namespace std;

GameControler::GameControler(){
    resetAllHeroes();
}

void printDash(){
    cout << string(140, '-') << endl;
}

void GameControler::resetAllHeroes(){
    if(!allHeroes.empty())
        allHeroes.clear();
    allHeroes.push_back(make_unique<DrWhite>());
    allHeroes.push_back(make_unique<ShortTaha>());
    allHeroes.push_back(make_unique<DannyGo>());
    allHeroes.push_back(make_unique<AminSafety>());
    allHeroes.push_back(make_unique<BigTaha>());
    allHeroes.push_back(make_unique<PouyaScorpion>());
    allHeroes.push_back(make_unique<MrShahriar>());
}

vector<unique_ptr<Hero>>& GameControler::getEnemyHeroes(){
    return getEnemy()->getHeroes();
}

Player* GameControler::getEnemy(){
    for(auto& player : players){
        if(player.get() != plynow)
            return player.get();
    }
    return plynow;
}

bool GameControler::endGame(vector<unique_ptr<Hero>>& heros){
    for(auto& hero : heros)
        if(hero.get()->isAlive())
            return false;
    return true;
}

void GameControler::upTurn(){
    turn++;
}

bool GameControler::checkHero(const int& choice){
    for(auto it = allHeroes.begin(); it != allHeroes.end(); it++)
        if((*it)->getId() == choice){
            plynow->addHero((*it)->getId());
            allHeroes.erase(it);
            return true;}
    cerr << "This hero has already been chosen" << endl;
    return false;
}

void GameControler::firstPlayer(){
    plynow = players.at(rng.uniform(0, 1)).get();
    plynow->setMaxEnergy(5);
    for(auto& player : players)
        if(player.get() != plynow){player.get()->setMaxEnergy(8);}
}

void GameControler::nextTurn(){
    if(plynow == players.at(0).get()){plynow = players.at(1).get();}
    else{plynow = players.at(0).get();}
}

void GameControler::takeHero(){
    int fill = 0;
    int ch = 0;
    while(fill < 3){
        cout << "choose a hero using his number : ";
        cin >> ch;
        if(checkHero(ch)){fill++;}
    }
    printDash();
}

void GameControler::updateHeroes(){
    for(auto& hero : getEnemyHeroes()){
        hero.get()->checkDead();
    }
}

int GameControler::minEnergy(){
    int m = 10;
    for(auto& hero : plynow->getHeroes()){
        if(hero.get()->getA1Energy() < m && !hero.get()->isInvisible())
            m = hero.get()->getA1Energy();
    }
    return m;
}

void GameControler::usingEffects(){
    for(auto& player : players)
        for(auto& hero : player->getHeroes())
            for(auto& effect : hero.get()->getEffects()){
                if(effect.type == EffectType::Heal){
                    hero.get()->increaseHp(effect.value, hero.get()->getReverse());
                }
                else if(effect.type == EffectType::Scorpion){
                    hero.get()->decreaseHp(effect.stack*effect.value, 
                        hero.get()->getReverse());
                }
                else if(effect.type == EffectType::specialTarget && effect.remainingTurn == 1){
                    if(hero.get()->getHp() > 360){hero.get()->decreaseHp(200, 
                        hero.get()->getReverse());}
                    else{hero.get()->decreaseHp(360, hero.get()->getReverse());}
                }
                else if(effect.type == EffectType::Reverse && effect.remainingTurn == 1){
                    hero.get()->setReverse(false);
                }
                if(effect.remainingTurn == 1){hero.get()->removeEffect(effect.type);}
                else if(effect.remainingTurn > 1){effect.remainingTurn--;}
            }
}

void GameControler::energyControl(){
    if(plynow->getMaxEnergy() == 5)
        plynow->setMaxEnergy(8);
    else if(plynow->getMaxEnergy() < 10)
        plynow->setMaxEnergy(plynow->getMaxEnergy()+1);
}

void GameControler::alone(Player* player){
    if(player->getLiveHeroes() == 1)
        for(auto& hero : player->getHeroes())
            if(hero.get()->isAlive())
                hero.get()->removeEffect(EffectType::invisible);
}

void GameControler::checkWinner(){
    Player* enemy = getEnemy();
    if(plynow->getLiveHeroes() > enemy->getLiveHeroes()){
        cout << plynow->getName() << " is winner!" << endl;
    }
    else if(plynow->getLiveHeroes() < enemy->getLiveHeroes()){
        cout << enemy->getName() <<" is winner!" << endl;
    }
    else{
        cout << plynow->getName() << " and " << enemy->getName();
        cout << " tied !!!" << endl;
    }
}

void GameControler::run(){
    players.push_back(make_unique<Player>());
    nextTurn(); takeHero(); resetAllHeroes();
    // ------------------------------------
    players.push_back(make_unique<Player>());
    nextTurn(); takeHero(); firstPlayer();
    Player* enemy = getEnemy();
    while(turn <= 15){
        if(turn == 15){checkWinner(); break;}
        plynow->setEnergy();
        usingEffects();
        while(minEnergy() <= plynow->getEnergy()){
            cout << endl;
            map();
            printEffects();
            plynow->getInf();
            Menu();
            updateHeroes();
            alone(enemy);
            alone(plynow);
            if(endGame(getEnemyHeroes())){
                cout << plynow->getName() << " is winner!\a" << endl;
                return;
            }
        }
        enemy->upActive();
        plynow->upActive();
        energyControl();
        nextTurn();
        upTurn();
    }
}

string etos(EffectType type){
    switch (type)
    {
        case EffectType::doping: return "Doping";
        case EffectType::Heal: return "Heal";
        case EffectType::Scorpion: return "Scorpion";
        case EffectType::defend: return "Defend";
        case EffectType::invisible: return "Invisible";
        case EffectType::specialTarget: return "Special-Target";
        case EffectType::Reverse: return "Reverse";
        default: return "Unknown";
    }
}

void GameControler::printEffects(){
    bool no1 = true, no2 = true, start = false;
    for(int i = 0; i < 6; i++){
        Hero* hero = players.at(i/3).get()->getHeroes().at(i%3).get();
        if(hero->hasEffect()){
            if(!start){cout << ' ' << string(139, '_') << endl; start = true;}
            if(no1 && i < 3){cout << ' ' << players.at(i/3).get()->getName() 
                << " : " << endl; no1 = false;}
            else if(no2 && i > 2){cout << ' ' << players.at(i/3).get()->getName() 
                << " : " << endl; no2 = false;}
            cout << '\t' << hero->getName() << " : ";
            for(auto& effect : hero->getEffects()){
                cout << etos(effect.type) << 
                (effect.type == EffectType::Scorpion ? ' '+to_string(effect.stack) : "") << 
                (effect.type == EffectType::defend ? ' '+to_string(effect.value) : "") << " | ";
            }
            cout << endl;
        } 
    }
    if(start){cout << ' ' << string(139, '_');}
    cout << endl;
}

void GameControler::map(){
    int f = 10;
    for(int i = 1; i <= 10; i++){
        for(int j = 0; j < 6; j++){
            if(players.at(j/3)->getHeroes().at(j%3).get()->getHp() == 0){
                cout << string(21, ' ') << (j == 2 ? string(15, ' ') : ""); continue;
            }
            cout << string(f, ' ') << 
            (i == 2 ? to_string(players.at(j/3)->getHeroes().at(j%3).get()->getHp()) 
            : string(2*i-1, '*')) << string(f, ' ') << (j == 2 ? string(15, ' ') : "");
        }
        cout << endl; f--;
    }
    cout << ' ';
    for(int i = 0; i < 6; i++){
        if(players.at(i/3)->getHeroes().at(i%3).get()->getHp() == 0){
            cout << string(21, ' ') << (i == 2 ? string(15, ' ') : ""); continue;
        }
        cout << i%3+1 << left << setw(18) << setfill('-') << '.'
        + players.at(i/3)->getHeroes().at(i%3).get()->getName() << "  ";
        cout << (i == 2 ? string(15, ' ') : "");
    }
    cout << endl;
    if(players.at(0).get() == plynow){cout << ' '+string(61, '=') << endl;}
    else{cout << string(79, ' ') << string(61, '=') << endl;}
}

void GameControler::Menu(){
    int ch = 0;
    Hero* hero = plynow->getHeroes().at(plynow->heroSelect()).get(); printDash();
    cout << (plynow->getEnergy() >= hero->getA1Energy() ? "1."+hero->getA1Name()+'\n' : "") <<
    (plynow->getEnergy() >= hero->getA2Energy() ? "2."+hero->getA2Name()+'\n' : "") << 
    (plynow->getActive() >= hero->getSpecial() && plynow->getEnergy() >= hero->getSpEnergy() 
    ? "3."+hero->getSpName()+'\n' : "") 
    << "select a ability (-1 for back) : ";

    cin >> ch;
    printDash();
    if(ch == -1){return Menu();}

    if((ch == 1 && plynow->getEnergy() < hero->getA1Energy()) || 
    (ch == 2 && (plynow->getEnergy() < hero->getA2Energy() || 
    (plynow->getLiveHeroes() == 1 && hero->getId() == 5))) || 
    (ch == 3 && (plynow->getEnergy() < hero->getSpEnergy() || 
    plynow->getActive() < hero->getSpecial() || 
    (plynow->getLiveHeroes() == 1 && hero->getId() == 6))) || (ch < 1 || ch > 3)){
        cout << "this ability is cannot be selected\n"; return Menu();
    }
    hero->useAbility(
        ch, plynow->getHeroes(), getEnemyHeroes(), turn
    );
    if(ch == 1){plynow->useEnergy(hero->getA1Energy());}
    else if(ch == 2){plynow->useEnergy(hero->getA2Energy());}
    else{plynow->useEnergy(hero->getSpEnergy()); plynow->resetActive(); printDash();}
}