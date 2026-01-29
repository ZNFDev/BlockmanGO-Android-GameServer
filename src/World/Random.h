#pragma once
#include <cstdint>

class Random
{
public:
    explicit Random(uint64_t seed);

    uint32_t next_u32(int32_t bound);
    int64_t  next_i64();
    float    next_f32();
    double   next_f64();

    void skip_u32(int32_t bound);
    void skip_i64();
    void skip_f32();
    void skip_f64();

private:
    uint64_t m_seed;

    int32_t next(int bits);
};