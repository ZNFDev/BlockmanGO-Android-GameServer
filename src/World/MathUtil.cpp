#include "MathUtil.h"
#include <cmath>

static float  TRIG[65536];
static double SQRT[64];

void MathUtil::init()
{
    for (int i = 0; i < 65536; i++) {
        TRIG[i] = (float)std::sin((i * M_PI * 2.0) / 65536.0);
    }

    for (int i = 0; i < 64; i++) {
        SQRT[i] = std::sqrt((double)i + 1.0);
    }
}

float MathUtil::sin(float f)
{
    return TRIG[(int)(f * 10430.38f) & 0xFFFF];
}

float MathUtil::cos(float f)
{
    return TRIG[(int)(f * 10430.38f + 16384.0f) & 0xFFFF];
}

double MathUtil::sqrt(size_t i)
{
    return SQRT[i - 1];
}