#pragma once
#include <random>

class MT {
public:
    MT(const MT&) = delete;
    void operator=(const MT&) = delete;

    static double rand_unif();
    static double rand_norm();

private:
    MT();

    std::mt19937 rng;

    static MT& getInstance();
};