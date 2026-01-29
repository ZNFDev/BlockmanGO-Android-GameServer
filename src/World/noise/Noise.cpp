#include "Noise.h"
#include "World/Random.h"

std::array<double, 2> vector_xy(Random& rand) {
    double x = rand.next_f64() * 256.0;
    double y = rand.next_f64() * 256.0;
    rand.skip_f64();
    
    return {x, y};
}

std::array<double, 3> vector_xyz(Random& rand) {
    double x = rand.next_f64() * 256.0;
    double y = rand.next_f64() * 256.0;
    double z = rand.next_f64() * 256.0;
    
    return {x, y, z};
}

std::array<size_t, 512> permutations(Random& rand) {
    std::array<size_t, 256> array;
    for (size_t i = 0; i < 256; i++) {
        array[i] = i;
    }
    
    std::array<size_t, 512> perms;
    
    for (size_t i = 0; i < 256; i++) {
        size_t temp = rand.next_u32(256 - i) + i;
        
        perms[i] = array[temp];
        array[temp] = array[i];
        
        perms[i + 256] = perms[i];
    }
    
    return perms;
}