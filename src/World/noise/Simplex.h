#pragma once

#include "Noise.h"
#include <array>

class Random;

class Simplex : public Noise {
public:
    std::array<double, 2> vector;
    std::array<size_t, 512> permutations;
    
    explicit Simplex(Random& rand);
    
    double generate_2d(double u, double v) const;
};