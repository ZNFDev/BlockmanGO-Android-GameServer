#include "Seed.h"

Seed::Seed(int64_t value)
    : m_value(value)
{
    Random rand((uint64_t)value);
    m_u = rand.next_i64() | 1LL;
    m_v = rand.next_i64() | 1LL;
}

Random Seed::randomWithValue(int32_t x, int32_t z) const
{
    int64_t seed =
        (int64_t)x * m_u +
        (int64_t)z * m_v ^
        m_value;

    return Random((uint64_t)seed);
}

Random Seed::randomWithConst(int32_t x, int32_t z) const
{
    int64_t seed =
        (int64_t)x * TUPLE_U +
        (int64_t)z * TUPLE_V;

    return Random((uint64_t)seed);
}