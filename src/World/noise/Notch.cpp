#include "Notch.h"
#include "World/Random.h"

Notch::Notch(Random& rand)
    : perlin(rand)
    , hasOption(false)
    , option(0)
    , lerps{0.0, 0.0, 0.0, 0.0} {
}

double Notch::generate_2d(double u, double v) const {
    return perlin.generate_2d(u, v);
}

double Notch::generate_3d(double u, double v, double w) {
    double vec_x = perlin.vector[0] + u;
    double vec_y = perlin.vector[1] + v;
    double vec_z = perlin.vector[2] + w;
    
    int32_t x = floor(vec_x);
    int32_t y = floor(vec_y);
    int32_t z = floor(vec_z);
    
    vec_x -= x;
    vec_y -= y;
    vec_z -= z;
    
    x &= 0xff;
    y &= 0xff;
    z &= 0xff;
    
    size_t iy = static_cast<size_t>(y);

    if (!hasOption || option != iy) {
        option = iy;
        hasOption = true;
        
        std::array<size_t, 2> index;
        index[0] = perlin.permutations[x] + y;
        index[1] = perlin.permutations[x + 1] + y;
        
        std::array<double, 8> grads;
        
        for (size_t i = 0; i < 2; i++) {
            for (size_t j = 0; j < 2; j++) {
                size_t idx = index[j] + i;
                size_t k = perlin.permutations[idx] + z;
                
                grads[i * 2 + j] = grad(perlin.permutations[k], vec_x - j, vec_y - i, vec_z);
                grads[i * 2 + j + 4] = grad(perlin.permutations[k + 1], vec_x - j, vec_y - i, vec_z - 1.0);
            }
        }
        
        for (size_t i = 0; i < 4; i++) {
            lerps[i] = lerp(vec_x, grads[i * 2], grads[i * 2 + 1]);
        }
    }
    
    return lerp(vec_z, lerp(vec_y, lerps[0], lerps[1]), lerp(vec_y, lerps[2], lerps[3]));
}