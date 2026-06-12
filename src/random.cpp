#include "random.hpp"

Random::Random() : gen(std::random_device{}()) {}

int Random::uniform(int min, int max){
    std::uniform_int_distribution<>dist(min, max);
    return dist(gen);
}