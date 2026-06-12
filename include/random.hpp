#pragma once
#include <random>

class Random {
private:
    std::mt19937 gen;

public:
    Random();
    int uniform(int min, int max);
};