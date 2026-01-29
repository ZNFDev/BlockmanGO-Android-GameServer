#pragma once

#include "Noise.h"
#include <array>

class Random;

inline int32_t fastFloor(double a);
double grad(size_t permutation, double x, double y, double z);
double lerp(double w, double a, double b);

class Perlin : public Noise {
public:
    std::array<double, 3> vector;
    std::array<size_t, 512> permutations;
    
    explicit Perlin(Random& rand);
    
    double generate_2d(double u, double v) const;
    double generate_3d(double u, double v) const;
};