#pragma once

#include <vector>
#include <cstdint>
#include <memory>

class Random;
class Simplex;
class Perlin;
class Notch;

template<typename T>
class Octaves {
public:
    std::vector<T> octaves;
    
    Octaves(Random& random, size_t iterations);
};

template<>
class Octaves<Simplex> {
public:
    std::vector<std::shared_ptr<Simplex>> octaves;
    
    Octaves(Random& random, size_t iterations);
    double noise_2d(int32_t x, int32_t z, double frequency, double lacunarity) const;
};

template<>
class Octaves<Perlin> {
public:
    std::vector<std::shared_ptr<Perlin>> octaves;
    
    Octaves(Random& random, size_t iterations);
    double noise_2d(int32_t x, int32_t z, double frequency) const;
    double noise_3d(int32_t x, int32_t z) const;
};

template<>
class Octaves<Notch> {
public:
    std::vector<std::shared_ptr<Notch>> octaves;
    
    Octaves(Random& random, size_t iterations);
    void reset();
    double noise_2d(int32_t x, int32_t z, double frequency) const;
    double noise_3d(int32_t x, int32_t y, int32_t z, double frequency, double height);
};