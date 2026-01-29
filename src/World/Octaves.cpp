#include "Octaves.h"
#include "Random.h"
#include "noise/Simplex.h"
#include "noise/Perlin.h"
#include "noise/Notch.h"

Octaves<Simplex>::Octaves(Random& random, size_t iterations) {
    octaves.reserve(iterations);
    for (size_t i = 0; i < iterations; i++) {
        octaves.emplace_back(std::make_shared<Simplex>(random));
    }
}

double Octaves<Simplex>::noise_2d(int32_t x, int32_t z, double frequency, double lacunarity) const {
    double total = 0.0;
    double freq = frequency;
    double amplitude = 1.0;
    
    for (const auto& noise : octaves) {
        total += amplitude * noise->generate_2d(freq * x, freq * z);
        freq *= lacunarity;
        amplitude *= 2.0;
    }
    
    return total;
}

Octaves<Perlin>::Octaves(Random& random, size_t iterations) {
    octaves.reserve(iterations);
    for (size_t i = 0; i < iterations; i++) {
        octaves.emplace_back(std::make_shared<Perlin>(random));
    }
}

double Octaves<Perlin>::noise_2d(int32_t x, int32_t z, double frequency) const {
    double total = 0.0;
    double freq = frequency;
    double amplitude = 1.0;
    
    for (const auto& noise : octaves) {
        total += amplitude * noise->generate_2d(freq * x, freq * z);
        freq *= 0.5;
        amplitude *= 2.0;
    }
    
    return total;
}

double Octaves<Perlin>::noise_3d(int32_t x, int32_t z) const {
    double total = 0.0;
    double freq = 0.5;
    double amplitude = 1.0;
    
    for (const auto& noise : octaves) {
        total += amplitude * noise->generate_3d(freq * x, freq * z);
        freq *= 0.5;
        amplitude *= 2.0;
    }
    
    return total;
}

Octaves<Notch>::Octaves(Random& random, size_t iterations) {
    octaves.reserve(iterations);
    for (size_t i = 0; i < iterations; i++) {
        octaves.emplace_back(std::make_shared<Notch>(random));
    }
}

void Octaves<Notch>::reset() {
    for (auto& octave : octaves) {
        octave->hasOption = false;
        octave->lerps = {0.0, 0.0, 0.0, 0.0};
    }
}

double Octaves<Notch>::noise_2d(int32_t x, int32_t z, double frequency) const {
    double total = 0.0;
    double freq = frequency;
    double amplitude = 1.0;
    
    for (const auto& noise : octaves) {
        total += amplitude * noise->generate_2d(freq * x, freq * z);
        freq *= 0.5;
        amplitude *= 2.0;
    }
    
    return total;
}

double Octaves<Notch>::noise_3d(int32_t x, int32_t y, int32_t z, double frequency, double height) {
    double total = 0.0;
    double freq = frequency;
    double amplitude = 1.0;
    
    for (auto& noise : octaves) {
        total += amplitude * noise->generate_3d(freq * x, freq * y * height, freq * z);
        freq *= 0.5;
        amplitude *= 2.0;
    }
    
    return total;
}