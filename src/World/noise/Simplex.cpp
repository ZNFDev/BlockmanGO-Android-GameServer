#include "Simplex.h"
#include "World/Random.h"

namespace {
    constexpr double F2D = 0.3660254037844386;
    constexpr double G2D = 0.21132486540518713;
    constexpr std::array<std::array<double, 3>, 12> GRADIENTS = {{
        {1.0, 1.0, 0.0},
        {-1.0, 1.0, 0.0},
        {1.0, -1.0, 0.0},
        {-1.0, -1.0, 0.0},
        {1.0, 0.0, 1.0},
        {-1.0, 0.0, 1.0},
        {1.0, 0.0, -1.0},
        {-1.0, 0.0, -1.0},
        {0.0, 1.0, 1.0},
        {0.0, -1.0, 1.0},
        {0.0, 1.0, -1.0},
        {0.0, -1.0, -1.0}
    }};
    
    int32_t fastFloor(double a) {
        if (a > 0.0) {
            return static_cast<int32_t>(a);
        }
        return static_cast<int32_t>(a - 1.0);
    }
    
    double dot(double x, double y, const std::array<double, 3>& grad) {
        return x * grad[0] + y * grad[1];
    }
    
    double corner(double x, double y, size_t grad) {
        double temp = 0.5 - x * x - y * y;
        
        if (temp >= 0.0) {
            temp *= temp;
            return temp * temp * dot(x, y, GRADIENTS[grad]);
        }
        return 0.0;
    }
}

Simplex::Simplex(Random& rand)
    : vector(vector_xy(rand))
    , permutations(::permutations(rand)) {
}

double Simplex::generate_2d(double u, double v) const {
    double vec_x = vector[0] + u;
    double vec_y = vector[1] + v;
    
    double temp = (vec_x + vec_y) * F2D;
    
    int32_t x = fastFloor(vec_x + temp);
    int32_t y = fastFloor(vec_y + temp);
    
    temp = (x + y) * G2D;
    
    double vec1_x = vec_x + (temp - x);
    double vec1_y = vec_y + (temp - y);
    
    x &= 0xff;
    y &= 0xff;
    
    size_t i = 0;
    size_t j = 1;
    
    if (vec1_x > vec1_y) {
        i = 1;
        j = 0;
    }
    
    double vec2_x = vec1_x + G2D - i;
    double vec2_y = vec1_y + G2D - j;
    double vec3_x = vec1_x + G2D * 2.0 - 1.0;
    double vec3_y = vec1_y + G2D * 2.0 - 1.0;
    
    size_t h1 = permutations[x + permutations[y]] % 12;
    size_t h2 = permutations[x + i + permutations[y + j]] % 12;
    size_t h3 = permutations[x + 1 + permutations[y + 1]] % 12;
    
    double c1 = corner(vec1_x, vec1_y, h1);
    double c2 = corner(vec2_x, vec2_y, h2);
    double c3 = corner(vec3_x, vec3_y, h3);
    
    return 38.5 * (c1 + c2 + c3);
}