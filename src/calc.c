#include "calc.h"

int calc_add(int a, int b)
{
    return a + b;
}

int calc_clamp(int value, int lo, int hi)
{
    if (value < lo)
    {
        return lo;
    }
    if (value > hi)
    {
        return hi;
    }
    return value;
}
