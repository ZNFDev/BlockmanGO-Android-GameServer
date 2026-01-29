#pragma once
#include <vector>
#include <cstdint>

class PerlinNoise {
public:
    PerlinNoise(uint32_t seed, int octaves);

    double noise2D(double x, double z, double scale) const;
    double noise3D(double x, double y, double z, double scale) const;

private:
    int octaves;
    std::vector<int> perm;

    double fade(double t) const;
    double lerp(double a, double b, double t) const;
    double grad(int hash, double x, double y, double z) const;

    double perlin(double x, double y, double z) const;
};