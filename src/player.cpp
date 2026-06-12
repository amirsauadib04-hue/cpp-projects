#include "player.hpp"
#include "Heroes.hpp"
#include <iomanip>
using namespace std;

Player::Player() {
    cout << "Enter Your Username : ";
    cin >> name;
    heroTable();
}

void Player::getInf(){
    cout << endl << setw(119) << left << "Player Name : " + name + ' '
    << right << " Remaining Energy : " << energy << setfill('-') << endl; 
}

void Player::heroTable(){
    cout << "--------------------------------------------------\n";
    cout << "1. Dr White\t" << "2. Short Taha\t" << "3. Danny Go\t" << "\n"
    << "4. Amin Safety\t" << "5. Big Taha\t" << "6. Pouya Scorpion" << "\n"
    << "7. Mr Shahriar" << endl;
    cout << "--------------------------------------------------\n";
}

void Player::addHero(const int& id){
    switch (id)
    {
    case 1:
        heroes.push_back(make_unique<DrWhite>());
        break;
    case 2:
        heroes.push_back(make_unique<ShortTaha>());
        break;
    case 3:
        heroes.push_back(make_unique<DannyGo>());
        break;
    case 4:
        heroes.push_back(make_unique<AminSafety>());
        break;
    case 5:
        heroes.push_back(make_unique<BigTaha>());
        break;
    case 6:
        heroes.push_back(make_unique<PouyaScorpion>());
        break;
    case 7:
        heroes.push_back(make_unique<MrShahriar>());
        break;
    default:
        break;
    }
}

int Player::getLiveHeroes(){
    int live = 0;
    for(auto& hero : heroes){
        if(hero.get()->isAlive()){live++;}
    }
    return live;
}

vector<unique_ptr<Hero>>& Player::getHeroes(){
    return heroes;
}

void Player::setMaxEnergy(const int& en){
    max_energy = en;
}

int Player::getMaxEnergy(){
    return max_energy;
}

void Player::setEnergy(){
    energy = max_energy;
}

void Player::useEnergy(const int& use){
    energy -= use;
}

int Player::getEnergy(){
    return energy;
}

int Player::getActive(){
    return active;
}

void Player::upActive(){
    active++;
}

void Player::resetActive(){
    active = 0;
}

string Player::getName(){
    return name;
}

int Player::heroSelect(){
    int heroNum;
    cout << "select the character by its number : ";
    cin >> heroNum;
    while((heroNum > 3 || heroNum < 1) || !getHeroes().at(heroNum-1).get()->isAlive()
    || getHeroes().at(heroNum-1).get()->isInvisible()){
        cout << "you cannot select this character, try again : ";
        cin >> heroNum;
    }
    return heroNum-1;
}