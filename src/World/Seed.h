#pragma once
#include <cstdint>
#include "Random.h"

class Seed
{
public:
    explicit Seed(int64_t value);

    Random randomWithValue(int32_t x, int32_t z) const;
    Random randomWithConst(int32_t x, int32_t z) const;

    int64_t getValue() const { return m_value; }

private:
    int64_t m_value;
    int64_t m_u;
    int64_t m_v;

    static constexpr int64_t TUPLE_U = 0x4f9939f508LL;
    static constexpr int64_t TUPLE_V = 0x1ef1565bd5LL;
};