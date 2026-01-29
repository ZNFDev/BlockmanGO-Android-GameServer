#include "PerlinNoise.h"
#include <cmath>
#include <random>

PerlinNoise::PerlinNoise(uint32_t seed, int octaves)
    : octaves(octaves) {

    perm.resize(512);

    std::vector<int> p(256);
    for (int i = 0; i < 256; i++) p[i] = i;

    std::mt19937 rng(seed);
    std::shuffle(p.begin(), p.end(), rng);

    for (int i = 0; i < 512; i++)
        perm[i] = p[i & 255];
}

double PerlinNoise::fade(double t) const {
    return t * t * t * (t * (t * 6 - 15) + 10);
}

double PerlinNoise::lerp(double a, double b, double t) const {
    return a + t * (b - a);
}

double PerlinNoise::grad(int hash, double x, double y, double z) const {
    int h = hash & 15;
    double u = h < 8 ? x : y;
    double v = h < 4 ? y : (h == 12 || h == 14 ? x : z);
    return ((h & 1) ? -u : u) + ((h & 2) ? -v : v);
}

double PerlinNoise::perlin(double x, double y, double z) const {
    int X = (int)floor(x) & 255;
    int Y = (int)floor(y) & 255;
    int Z = (int)floor(z) & 255;

    x -= floor(x);
    y -= floor(y);
    z -= floor(z);

    double u = fade(x);
    double v = fade(y);
    double w = fade(z);

    int A = perm[X] + Y;
    int AA = perm[A] + Z;
    int AB = perm[A + 1] + Z;
    int B = perm[X + 1] + Y;
    int BA = perm[B] + Z;
    int BB = perm[B + 1] + Z;

    return lerp(
        lerp(
            lerp(grad(perm[AA], x, y, z),
                 grad(perm[BA], x - 1, y, z), u),
            lerp(grad(perm[AB], x, y - 1, z),
                 grad(perm[BB], x - 1, y - 1, z), u),
            v),
        lerp(
            lerp(grad(perm[AA + 1], x, y, z - 1),
                 grad(perm[BA + 1], x - 1, y, z - 1), u),
            lerp(grad(perm[AB + 1], x, y - 1, z - 1),
                 grad(perm[BB + 1], x - 1, y - 1, z - 1), u),
            v),
        w);
}

double PerlinNoise::noise2D(double x, double z, double scale) const {
    double value = 0.0;
    double amp = 1.0;
    double freq = scale;

    for (int i = 0; i < octaves; i++) {
        value += perlin(x * freq, 0.0, z * freq) * amp;
        amp *= 0.5;
        freq *= 2.0;
    }
    return value;
}

double PerlinNoise::noise3D(double x, double y, double z, double scale) const {
    double value = 0.0;
    double amp = 1.0;
    double freq = scale;

    for (int i = 0; i < octaves; i++) {
        value += perlin(x * freq, y * freq, z * freq) * amp;
        amp *= 0.5;
        freq *= 2.0;
    }
    return value;
}