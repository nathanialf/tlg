#include "tlg_sndx_math.h"

/* derived name: e to the power `x` by its series, to the fourteenth power */
static inline float sndxExpSeries(float x) /* derived name */
{
    return 1.0f + x + x * x * 0.5f + x * x * x * 0.16666667f + x * x * x * x * 0.041666668f +
           x * x * x * x * x * 0.0083333338f + x * x * x * x * x * x * 0.0013888889f +
           x * x * x * x * x * x * x * 0.0001984127f +
           x * x * x * x * x * x * x * x * 2.4801588e-05f +
           x * x * x * x * x * x * x * x * x * 2.7557319e-06f +
           x * x * x * x * x * x * x * x * x * x * 2.755732e-07f +
           x * x * x * x * x * x * x * x * x * x * x * 2.5052108e-08f +
           x * x * x * x * x * x * x * x * x * x * x * x * 2.0876756e-09f +
           x * x * x * x * x * x * x * x * x * x * x * x * x * 1.6059044e-10f +
           x * x * x * x * x * x * x * x * x * x * x * x * x * x * 1.1470746e-11f;
}

/* derived name: e to the power `x`. The place is derived: the base has no copy
 * of its own, only FUN_00ed3a00 calls it, and there its body is in line in the
 * form it has where `x` is an argument (0xed3b86, 0xed3c79 and 0xed3d78) */
float sndxExp(float x) /* derived name */
{
    if (x < 0.0f)
        return 1.0f / sndxExpSeries(-x);
    if (x < 1.0f)
        return sndxExpSeries(x);
    const int whole = static_cast<int>(x);
    float power = 1.0f;
    for (int i = 0; i < whole; i++)
        power *= 2.7182817f;
    return sndxExpSeries(x - static_cast<float>(whole)) * power;
}
