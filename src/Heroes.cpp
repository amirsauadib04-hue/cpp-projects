#include "Heroes.hpp"
#include <cmath>
using namespace std;

bool Hero::reverse = false;

int Hero::getId(){
    return id;
}

int Hero::getHp(){
    return hp;
}

int Hero::getSpecial(){
    return n_activate_special_power;
}

string Hero::getName(){
    return name;
}

int Hero::getRandom(int min, int max){
    return rng.uniform(min, max);
}

bool Hero::isInvisible(){
    for(auto effect : effects){
        if(effect.type == EffectType::invisible)
            return true;
    }
    return false;
}

int message(string m, vector<unique_ptr<Hero>>& heroes){
    int amount = 0;
    cout << m;
    try{
        cin >> amount;
        while((amount < 1 || amount > 3) || !heroes.at(amount-1).get()->isAlive() || 
        heroes.at(amount-1).get()->isInvisible()){
            cout << "404 Try Again : ";
            cin >> amount;
        }
    }
    catch(const std::exception& e){
        std::cerr << e.what() << "\ntry again : ";
        cin >> amount;
    }
    return amount;
}

void Hero::increaseHp(int amount, const bool& re){
    if(re){this->decreaseHp(amount, false);}
    else{
        if(hp+amount >= maxHp){hp = maxHp;}
        else{hp += amount;}
    }
}

void Hero::decreaseHp(int amount, const bool& re){
    if(re){this->increaseHp(amount, false);}
    else{
        pureDamage(amount);
        if(hp-amount <= 0){hp = 0;}
        else{hp -= amount;}
    }
}

bool Hero::isAlive(){
    return alive;
}

void Hero::revive(){
    alive = true;
}

void Hero::checkDead(){
    if(getHp() == 0){
        alive = false;
        effects.clear();
    }
}

void Hero::addEffect(const Effect& effect){
    for(auto& ef : effects){
        if(ef.type == effect.type){ef.stack++; 
            ef.remainingTurn = effect.remainingTurn; return;}
    }
    effects.push_back(effect);
}

void Hero::removeEffect(const EffectType& type){
    auto it = find_if(effects.begin(), effects.end(), 
        [&](const Effect& effect){return effect.type == type;});
    if(it != effects.end())
        effects.erase(it);
}

int Hero::enhanceDamage(const int& damage){
    int bonus = 0;
    for(const auto& a : effects)
        if(a.type == EffectType::doping){
            bonus += a.value;
        }
    return damage + (bonus*damage/100);
}

void Hero::setReverse(const bool& re){
    reverse = re;
}

bool Hero::getReverse(){
    return reverse;
}

void Hero::pureDamage(int& amount){
    for(const auto& a : effects)
        if(a.type == EffectType::defend){
            if(a.value > amount){a.value - amount; amount = 0;}
            else if(a.value == amount){removeEffect(EffectType::defend); amount = 0;}
            else{amount -= a.value; removeEffect(EffectType::defend);}
        }
}

vector<Effect>& Hero::getEffects(){
    return effects;
}

bool Hero::hasEffect(){
    for(auto& effect : effects)
        return true;
    return false;
}

Hero* getWeakest(vector<unique_ptr<Hero>>& heroes){
    Hero* weakest = nullptr;
    for(auto& hero : heroes){
        if(!hero.get()->isAlive())
            continue;
        if(weakest == nullptr || hero.get()->getHp() < weakest->getHp())
            weakest = hero.get();
    }
    return weakest;
}
// -------------------------------------------------------------------------------
void DrWhite::aspirin(vector<unique_ptr<Hero>>& heroes, 
    vector<unique_ptr<Hero>>& enemyheroes){
    int amount = message("which enemy are you attacking : ", enemyheroes);
    int random = getRandom(0, 2);
    while(!heroes.at(random).get()->isAlive())
        random = getRandom(0, 2);
    heroes.at(random).get()->increaseHp(40, reverse);
    enemyheroes.at(amount-1).get()->decreaseHp(enhanceDamage(40), reverse);
}

void DrWhite::doping(vector<unique_ptr<Hero>>& heroes){
    int amount = message("which one do you want to apply doping : ", heroes);
    heroes.at(amount-1).get()->addEffect({EffectType::doping, 20, 3, 1});
}

void DrWhite::specialPower(vector<unique_ptr<Hero>>& heroes){
    int amount = 0;
    cout << "who do you want to revive : ";
    cin >> amount;
    while(heroes.at(amount-1).get()->isAlive()){
        cout << "404 try again";
        cin >> amount;
    }
    if(!heroes.at(amount-1).get()->isAlive()){
        heroes.at(amount-1).get()->revive();
        heroes.at(amount-1).get()->increaseHp(200, reverse);
    }
    cout << "Bring it to the table.........\nsurvive if ge gets the chance\n";
}

void DrWhite::useAbility(int index, vector<unique_ptr<Hero>>& heroes, 
        vector<unique_ptr<Hero>>& enemyheroes, const int& turn){
    if(index == 1){aspirin(heroes, enemyheroes);}
    else if(index == 2){doping(heroes);}
    else{specialPower(heroes);}
}

string DrWhite::getA1Name(){
    return "Aspirin";
}

string DrWhite::getA2Name(){
    return "Doping";
}

string DrWhite::getSpName(){
    return "OR oprating !!!";
}

int DrWhite::getA1Energy(){
    return 3;
}

int DrWhite::getA2Energy(){
    return 4;
}

int DrWhite::getSpEnergy(){
    return 4;
}
// -------------------------------------------------------------------------------

void ShortTaha::sharpBlade(vector<unique_ptr<Hero>>& heroes, 
        vector<unique_ptr<Hero>>& enemyheroes){
    int amount = message("which enemy are you attacking : ", enemyheroes);
    getWeakest(heroes)->increaseHp(20, reverse);
    enemyheroes.at(amount-1).get()->decreaseHp(enhanceDamage(30), reverse);
}

void ShortTaha::bloodSerum(vector<unique_ptr<Hero>>& heroes){
    int amount = message("which one do you want to apply blood serum : ", heroes);
    heroes.at(amount-1).get()->addEffect({EffectType::Heal, 40, 2, 1});
}

void ShortTaha::specialPower(vector<unique_ptr<Hero>>& heroes){
    getWeakest(heroes)->increaseHp(200, reverse);
    cout << "All in its place!\nThis area is infected\n";
}

void ShortTaha::useAbility(int index, vector<unique_ptr<Hero>>& heroes, 
        vector<unique_ptr<Hero>>& enemyheroes, const int& turn){
    if(index == 1){sharpBlade(heroes, enemyheroes);}
    else if(index == 2){bloodSerum(heroes);}
    else{specialPower(heroes);}
}

string ShortTaha::getA1Name(){
    return "Sharp blade";
}

string ShortTaha::getA2Name(){
    return "Blood serum";
}

string ShortTaha::getSpName(){
    return "Complete Quarantine !!!";
}

int ShortTaha::getA1Energy(){
    return 2;
}

int ShortTaha::getA2Energy(){
    return 4;
}

int ShortTaha::getSpEnergy(){
    return 4;
}
// -------------------------------------------------------------------------------

void DannyGo::Locky(vector<unique_ptr<Hero>>& enemyheroes, const int& turn){
    int amount = message("which one do you want to apply attacking : ", enemyheroes);
    Hero* enemy = enemyheroes.at(amount-1).get();
    if(turn != lastTurn){lastTarget = nullptr;}
    if(lastTarget == enemy){
        int damage = 20 * pow(1.6, numberOfAttack);
        enemy->decreaseHp(enhanceDamage(damage), reverse);
        numberOfAttack++;
    }
    else{
        enemy->decreaseHp(enhanceDamage(20), reverse);
        lastTarget = enemy;
        numberOfAttack = 1;
    }
    lastTurn = turn;
}

void DannyGo::elephantKiller(vector<unique_ptr<Hero>>& enemyheroes){
    int amount = message("which enemy are you attacking : ", enemyheroes);
    auto strong = max_element(enemyheroes.begin(), enemyheroes.end(),
    [](const unique_ptr<Hero>& a, const unique_ptr<Hero>& b)
    {return a->getHp() < b->getHp();});
    strong->get()->decreaseHp(enhanceDamage(50), reverse);
    enemyheroes.at(amount-1).get()->decreaseHp(enhanceDamage(50), reverse);
}

void DannyGo::specialPower(vector<unique_ptr<Hero>>& heroes){
    getWeakest(heroes)->addEffect({EffectType::defend, 250, 3, 1});
    cout << "No one can cross this line\n";
}

void DannyGo::useAbility(int index, vector<unique_ptr<Hero>>& heroes, 
        vector<unique_ptr<Hero>>& enemyheroes, const int& turn){
    if(index == 1){Locky(enemyheroes, turn);}
    else if(index == 2){elephantKiller(enemyheroes);}
    else{specialPower(heroes);}
}

string DannyGo::getA1Name(){
    return "Lucky";
}

string DannyGo::getA2Name(){
    return "Elephant Killer";
}

string DannyGo::getSpName(){
    return "Family StrongHold !!!";
}

int DannyGo::getA1Energy(){
    return 2;
}

int DannyGo::getA2Energy(){
    return 4;
}

int DannyGo::getSpEnergy(){
    return 4;
}
// -------------------------------------------------------------------------------

void AminSafety::lastBullet(vector<unique_ptr<Hero>>& enemyheroes){
    int amount = message("which enemy are you attacking : ", enemyheroes);
    Hero* enemy = enemyheroes.at(amount-1).get();
    if(enemy->getHp() > 0 && enemy->getHp() <= 55){
        enemy->decreaseHp(enhanceDamage(55*enhance), reverse);
        enhance *= 2;
    }
    else{enemy->decreaseHp(enhanceDamage(55*enhance), reverse);}
}

void AminSafety::ownShot(vector<unique_ptr<Hero>>& heroes){
    int amount = message("whose blood do you take : ", heroes);
    while(heroes.at(amount-1).get()->getId() == 4){
        cout << "this is not possible . try again : ";
        cin >> amount;
    }
    heroes.at(amount-1).get()->decreaseHp(enhanceDamage(25), reverse);
    increaseHp(75, reverse);
}

void AminSafety::specialPower(vector<unique_ptr<Hero>>& heroes, 
        vector<unique_ptr<Hero>>& enemyheroes){
    int random = getRandom(0, 2);
    while(!enemyheroes.at(random).get()->isAlive())
        random = getRandom(0, 2);
    enemyheroes.at(random).get()->decreaseHp(enhanceDamage(250), reverse);
    for(auto& hero : heroes)
        if(hero.get()->getId() != 4)
            hero.get()->decreaseHp(enhanceDamage(30), reverse);
    cout << "One ... Two ... Three ... BOOOOMM!\nWho was left? Not important\n";
}

void AminSafety::useAbility(int index, vector<unique_ptr<Hero>>& heroes, 
        vector<unique_ptr<Hero>>& enemyheroes, const int& turn){
    if(index == 1){lastBullet(enemyheroes);}
    else if(index == 2){ownShot(heroes);}
    else{specialPower(heroes, enemyheroes);}
}

string AminSafety::getA1Name(){
    return "Last Bullet";
}

string AminSafety::getA2Name(){
    return "Own Shot";
}

string AminSafety::getSpName(){
    return "Cry of Insecurity !!!";
}

int AminSafety::getA1Energy(){
    return 3;
}

int AminSafety::getA2Energy(){
    return 3;
}

int AminSafety::getSpEnergy(){
    return 4;
}
// -------------------------------------------------------------------------------

void BigTaha::volley(vector<unique_ptr<Hero>>& enemyheroes){
    for(int i = 0; i < 3; i++)
        enemyheroes.at(i).get()->decreaseHp(enhanceDamage(30), reverse);
}

void BigTaha::xRay(vector<unique_ptr<Hero>>& enemyheroes){
    int amount = message("which enemy are you attacking : ", enemyheroes);
    enemyheroes.at(amount-1).get()->decreaseHp(enhanceDamage(90), reverse);
    addEffect({EffectType::invisible, 0, 2, 1});
}

void BigTaha::specialPower(vector<unique_ptr<Hero>>& enemyheroes){
    int amount = message("which one should be marked : ", enemyheroes);
    enemyheroes.at(amount-1).get()->addEffect({EffectType::specialTarget, 360, 2, 1});
    cout << "This one was foe my little brother ... \nNow its your turn!\n";
}

void BigTaha::useAbility(int index, vector<unique_ptr<Hero>>& heroes, 
        vector<unique_ptr<Hero>>& enemyheroes, const int& turn){
    if(index == 1){volley(enemyheroes);}
    else if(index == 2){xRay(enemyheroes);}
    else{specialPower(enemyheroes);}
}

string BigTaha::getA1Name(){
    return "volley";
}

string BigTaha::getA2Name(){
    return "xRay";
}

string BigTaha::getSpName(){
    return "Brother's Revenge !!!";
}

int BigTaha::getA1Energy(){
    return 3;
}

int BigTaha::getA2Energy(){
    return 4;
}

int BigTaha::getSpEnergy(){
    return 3;
}
// ---------------------------------
void PouyaScorpion::knife(vector<unique_ptr<Hero>>& enemyheroes){
    int amount = message("which enemy are you attacking : ", enemyheroes);
    Hero* enemy = enemyheroes.at(amount-1).get();
    for(auto& effect : enemy->getEffects())
        if(effect.type == EffectType::Scorpion){
            enemy->decreaseHp(enhanceDamage(effect.stack * 60), reverse);
            enemy->removeEffect(EffectType::Scorpion);
        }
    enemy->decreaseHp(enhanceDamage(40), reverse);
}

void PouyaScorpion::scorpion(vector<unique_ptr<Hero>>& enemyheroes){
    int amount = message("which enemy are you attacking : ", enemyheroes);
    Hero* enemy = enemyheroes.at(amount-1).get();
    for(auto& effect : enemy->getEffects())
        if(effect.type == EffectType::Scorpion){
            effect.stack++;
            return;
        }
    enemy->addEffect({EffectType::Scorpion, 20, -1, 1});
}

void PouyaScorpion::specialPower(vector<unique_ptr<Hero>>& heroes, 
        vector<unique_ptr<Hero>>& enemyheroes){
    if(!ready){
        addEffect({EffectType::invisible, 0, 4, 1});
        ready = true;
    }
    else{
        int random = getRandom(0, 2);
        while(!enemyheroes.at(random).get()->isAlive() 
        || enemyheroes.at(random).get()->isInvisible())
            random = getRandom(0, 2);
        enemyheroes.at(random).get()->decreaseHp(450, reverse);
        ready = false;
    }
    cout << "Did you see the bite?\nNo?\nOK you don't see anymore\n";
}

void PouyaScorpion::useAbility(int index, vector<unique_ptr<Hero>>& heroes, 
        vector<unique_ptr<Hero>>& enemyheroes, const int& turn){
    if(index == 1){knife(enemyheroes);}
    else if(index == 2){scorpion(enemyheroes);}
    else{specialPower(heroes, enemyheroes);}
}

string PouyaScorpion::getA1Name(){
    return "Dagger";
}

string PouyaScorpion::getA2Name(){
    return "Scorpion";
}

string PouyaScorpion::getSpName(){
    return "Scorpion's tail !!!";
}

int PouyaScorpion::getA1Energy(){
    return 2;
}

int PouyaScorpion::getA2Energy(){
    return 4;
}

int PouyaScorpion::getSpEnergy(){
    return 5;
}
// -------------------------------------------------------------------------------

void MrShahriar::joke(vector<unique_ptr<Hero>>& enemyheroes){
    int amount = message("which enemy are you attacking : ", enemyheroes);
    int random = getRandom(0, 4);
    if(random != 0)
        enemyheroes.at(amount-1).get()->decreaseHp(enhanceDamage(60), reverse);
}

void MrShahriar::stubborn(vector<unique_ptr<Hero>>& enemyheroes){
    int amount = message("which enemy are you attacking : ", enemyheroes);
    int random = getRandom(0, 2);
    while(random == amount-1){random = getRandom(0, 2);}
        enemyheroes.at(random).get()->decreaseHp(enhanceDamage(100), reverse);
}

void MrShahriar::specialPower(){
    setReverse(true);
    addEffect({EffectType::Reverse, 0, 3, 1});
    cout << "Good Becomes Bad ... Bad Becomes Good\n Who i am? Mr Shahriar\nRepeat Loudly, Learn it\n";
}

void MrShahriar::useAbility(int index, vector<unique_ptr<Hero>>& heroes, 
        vector<unique_ptr<Hero>>& enemyheroes, const int& turn){
    if(index == 1){joke(enemyheroes);}
    else if(index == 2){stubborn(enemyheroes);}
    else{specialPower();}
}

string MrShahriar::getA1Name(){
    return "Joke";
}

string MrShahriar::getA2Name(){
    return "stubborn";
}

string MrShahriar::getSpName(){
    return "Turning the world upside down !!!";
}

int MrShahriar::getA1Energy(){
    return 2;
}

int MrShahriar::getA2Energy(){
    return 4;
}

int MrShahriar::getSpEnergy(){
    return 8;
}
