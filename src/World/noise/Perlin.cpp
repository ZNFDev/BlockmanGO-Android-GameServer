#include "Perlin.h"
#include "World/Random.h"

int32_t fastFloor(double a) {
    if (a < static_cast<int32_t>(a)) {
        return static_cast<int32_t>(a - 1.0);
    }
    return static_cast<int32_t>(a);
}

double grad(size_t permutation, double x, double y, double z) {
    size_t hash = permutation & 0xf;
    double u = hash < 8 ? x : y;
    double v;
    
    if (hash < 4) {
        v = y;
    } else if (hash != 12 && hash != 14) {
        v = z;
    } else {
        v = x;
    }
    
    return ((hash & 0b1) == 0 ? u : -u) + ((hash & 0b10) == 0 ? v : -v);
}

double lerp(double w, double a, double b) {
    return (w * (w * 6.0 - 15.0) + 10.0) * (b - a) * w * w * w + a;
}

Perlin::Perlin(Random& rand)
    : vector(vector_xyz(rand))
    , permutations(::permutations(rand)) {
}

double Perlin::generate_2d(double u, double v) const {
    double vec_x = vector[0] + u;
    double vec_z = vector[2] + v;
    
    int32_t x = fastFloor(vec_x);
    int32_t z = fastFloor(vec_z);
    
    vec_x -= x;
    vec_z -= z;
    
    x &= 0xff;
    z &= 0xff;
    
    std::array<size_t, 2> index;
    index[0] = permutations[permutations[x]] + z;
    index[1] = permutations[permutations[x + 1]] + z;
    
    std::array<double, 4> grads;
    
    for (size_t i = 0; i < 2; i++) {
        for (size_t j = 0; j < 2; j++) {
            size_t idx = index[j] + i;
            grads[i * 2 + j] = grad(permutations[idx], vec_x - j, 0.0, vec_z - i);
        }
    }
    
    double lerp0 = lerp(vec_x, grads[0], grads[1]);
    double lerp1 = lerp(vec_x, grads[2], grads[3]);
    
    return lerp(vec_z, lerp0, lerp1);
}

double Perlin::generate_3d(double u, double v) const {
    double vec_x = vector[0] + u;
    double vec_y = vector[1] + v;
    double vec_z = vector[2];
    
    int32_t x = fastFloor(vec_x);
    int32_t y = fastFloor(vec_y);
    int32_t z = fastFloor(vec_z);
    
    vec_x -= x;
    vec_y -= y;
    vec_z -= z;
    
    x &= 0xff;
    y &= 0xff;
    z &= 0xff;
    
    std::array<size_t, 2> index;
    index[0] = permutations[x] + y;
    index[1] = permutations[x + 1] + y;
    
    std::array<double, 8> grads;
    
    for (size_t i = 0; i < 2; i++) {
        for (size_t j = 0; j < 2; j++) {
            size_t idx = index[j] + i;
            size_t k = permutations[idx] + z;
            
            grads[i * 2 + j] = grad(permutations[k], vec_x - j, vec_y - i, vec_z);
            grads[i * 2 + j + 4] = grad(permutations[k + 1], vec_x - j, vec_y - i, vec_z - 1.0);
        }
    }
    
    std::array<double, 4> lerps;
    for (size_t i = 0; i < 4; i++) {
        lerps[i] = lerp(vec_x, grads[i * 2], grads[i * 2 + 1]);
    }
    
    return lerp(vec_z, lerp(vec_y, lerps[0], lerps[1]), lerp(vec_y, lerps[2], lerps[3]));
}