#pragma once

#include "Perlin.h"
#include <optional>
#include <array>

class Notch : public Noise {
public:
    Perlin perlin;
    bool hasOption = false;
    size_t option = 0;
    std::array<double, 4> lerps;
    
    explicit Notch(Random& rand);
    ~Notch() = default;
    
    double generate_2d(double u, double v) const;
    double generate_3d(double u, double v, double w);
};