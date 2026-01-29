#include "Random.h"
#include <stdexcept>

static constexpr uint64_t ADD = 0xb;
static constexpr uint64_t MUL = 0x5deece66dULL;
static constexpr uint64_t SHL = ((1ULL << 48) - 1);
static constexpr float    F32 = (float)(1u << 24);
static constexpr double   F64 = (double)(1ULL << 53);

Random::Random(uint64_t seed)
{
    m_seed = (seed ^ MUL) & SHL;
}

int32_t Random::next(int bits)
{
    m_seed = (m_seed * MUL + ADD) & SHL;
    return (int32_t)(m_seed >> (48 - bits));
}

uint32_t Random::next_u32(int32_t bound)
{
    if (bound <= 0)
        throw std::runtime_error("bound must be positive");

    uint64_t n = (uint64_t)bound;

    if ((n & (n - 1)) == 0) {
        return (uint32_t)((n * (uint64_t)next(31)) >> 31);
    }

    int32_t bits, val;
    do {
        bits = next(31);
        val = bits % bound;
    } while (bits - val + (bound - 1) < 0);

    return (uint32_t)val;
}

int64_t Random::next_i64()
{
    return ((int64_t)next(32) << 32) + next(32);
}

float Random::next_f32()
{
    return next(24) / F32;
}

double Random::next_f64()
{
    return (((int64_t)next(26) << 27) + next(27)) / F64;
}

void Random::skip_u32(int32_t bound)
{
    if ((bound & (bound - 1)) == 0) {
        next(31);
        return;
    }

    int32_t bits, val;
    do {
        bits = next(31);
        val = bits % bound;
    } while (bits - val + (bound - 1) < 0);
}

void Random::skip_i64()
{
    next(32);
    next(32);
}

void Random::skip_f32()
{
    next(24);
}

void Random::skip_f64()
{
    next(26);
    next(27);
}